/*
The MIT License (MIT)

Copyright (c) 2023 David Verbree

Permission is hereby granted, free of charge, to any person obtaining a copy of
this software and associated documentation files (the "Software"), to deal in
the Software without restriction, including without limitation the rights to
use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies of
the Software, and to permit persons to whom the Software is furnished to do so,
subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
*/

#include "streamlist.h"
#include "common.h"
#include "streamitem.h"
#include <cstring>
#include <list>

StreamList::StreamList()
{
    m_selectedIdx = 0;
    for (uint32_t i = 0; i < STREAM_MAX_COUNT; i++)
    {
        m_list[i] = new StreamItem();
    }
}

StreamList::~StreamList()
{
    LockList();
    for (uint32_t i = 0; i < STREAM_MAX_COUNT; i++)
    {
        delete m_list[i];
    }
    UnlockList();
}

void StreamList::Clear()
{
    for (uint32_t i = 0; i < STREAM_MAX_COUNT; i++)
    {
        m_list[i]->Clear();
    }
}

void StreamList::updateEntry(struct StreamItem *pItem, PktData *pPktData)
{
    pItem->SetLastParsedPkt(pPktData);
    pItem->AddToStats(pPktData->RawPktLengthB());
}

void StreamList::addEntry(PktData *pPktData)
{
    for (uint32_t i = 0; i < STREAM_MAX_COUNT; i++)
    {
        if (!m_list[i]->IsInUse())
        {
            m_list[i]->ClearStats();
            m_list[i]->SetInUse(true);

            updateEntry(m_list[i], pPktData);
            return;
        }
    }
}

void StreamList::AddOrUpdate(PktData *pPktData)
{
    LockList();
    for (uint32_t i = 0; i < STREAM_MAX_COUNT; i++)
    {
        if ((m_list[i]->IsInUse()) &&
            (m_list[i]->LastPktData()->hash() == pPktData->hash()))
        {
            updateEntry(m_list[i], pPktData);
            UnlockList();
            return;
        }
    }

    addEntry(pPktData);
    UnlockList();
}

void StreamList::RemoveOld(uint64_t ageMS)
{
    LockList();
    for (uint32_t i = 0; i < STREAM_MAX_COUNT; i++)
    {
        if ((m_list[i]->IsInUse()) && (m_list[i]->AgeMS() >= ageMS))
        {
            m_list[i]->SetInUse(false);
        }
    }

    UnlockList();
}

struct StreamItem *StreamList::GetItem(uint32_t idx)
{
    return m_list[idx];
}

struct StreamItem *StreamList::GetSelectedItem(void)
{
    return m_list[SelectedIdx()];
}

void StreamList::Sort(const std::string &fieldName, bool desc)
{
    LockList();
    bool swap = false;
    do
    {
        swap = false;

        for (uint32_t i = 0; i < STREAM_MAX_COUNT - 1; i++)
        {
            if ((!m_list[i]->IsInUse()) && (m_list[i + 1]->IsInUse()))
            {
                StreamItem *pTmp = m_list[i];
                m_list[i] = m_list[i + 1];
                m_list[i + 1] = pTmp;
                swap = true;
            }
            else if ((m_list[i]->IsInUse()) && (m_list[i + 1]->IsInUse()))
            {
                if (desc)
                {
                    if (m_list[i]->Compare(fieldName, *(m_list[i + 1])) < 0)
                    {
                        StreamItem *pTmp = m_list[i];
                        m_list[i] = m_list[i + 1];
                        m_list[i + 1] = pTmp;
                        swap = true;
                    }
                }
                else
                {
                    if (m_list[i]->Compare(fieldName, *(m_list[i + 1])) > 0)
                    {
                        StreamItem *pTmp = m_list[i];
                        m_list[i] = m_list[i + 1];
                        m_list[i + 1] = pTmp;
                        swap = true;
                    }
                }
            }
        }
    }
    while (swap == true);
    UnlockList();
}

void StreamList::ClearStats()
{
    for (uint32_t i = 0; i < STREAM_MAX_COUNT; i++)
    {
        m_list[i]->ClearStats();
    }
}

void StreamList::UpdateStats()
{
    for (uint32_t i = 0; i < STREAM_MAX_COUNT; i++)
    {
        if (m_list[i]->IsInUse())
        {
            m_list[i]->UpdateBandwidth(3000);
        }
    }
}

int StreamItem::Compare(const std::string &fieldName, StreamItem &other)
{
    if (fieldName == "stats.data-bw-bps")
    {
        if (DataBandwidth() > other.DataBandwidth())
        {
            return 1;
        }
        else if (DataBandwidth() < other.DataBandwidth())
        {
            return -1;
        }
        else
        {
            return 0;
        }
    }

    PktDataValue val1;
    PktDataValue val2;

    PktData *pData1 = LastPktData();
    if (pData1 != nullptr)
    {
        if (pData1->count(fieldName) > 0)
        {
            val1 = pData1->at(fieldName);
        }
    }
    PktData *pData2 = other.LastPktData();
    if (pData2 != nullptr)
    {
        if (pData2->count(fieldName) > 0)
        {
            val2 = pData2->at(fieldName);
        }
    }

    if ((val1.IsValid()) && (!val2.IsValid()))
    {
        return 1;
    }
    else if ((!val1.IsValid()) && (val2.IsValid()))
    {
        return -1;
    }
    else if (val1 > val2)
    {
        return 1;
    }
    else if (val1 < val2)
    {
        return -1;
    }
    else
    {
        return 0;
    }
}