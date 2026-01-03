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

#ifndef STREAM_ITEM_H
#define STREAM_ITEM_H

#include "common.h"
#include "pkt_data.h"
#include <mutex>
#include "pktstats.h"

enum StreamSort
{
    SORT_BANDWIDTH,
    SORT_DST_PORT,
    SORT_DST_IP,
    SORT_DST_MAC
};


class StreamItem : public PktStats
{
    PktData *m_pLastPktData;
    bool m_isInUse;
    bool m_isLocked;
    std::mutex m_mutex;    
    
    public:

    StreamItem()
    {
        m_pLastPktData = NULL;
        m_isLocked = false;
        Clear();
    }
    ~StreamItem()
    {
        Clear();
    }

    void Clear()
    {
        while(m_isLocked)
        {

        }
        
        if(m_pLastPktData)
        {
            delete m_pLastPktData;
            m_pLastPktData = NULL;
        }
        m_isInUse = false;
    }

    bool IsInUse()
    {
        return m_isInUse;
    }
    bool IsLocked()
    {
        return m_isLocked;
    }
    void SetInUse(bool inUse)
    {
        if(!m_isLocked)
        {
            m_isInUse = inUse;
        }
    }
    void SetLocked(bool locked)
    {
        if(m_isInUse)
        {
            m_isLocked = locked;
        }
    }

    void SetLastParsedPkt(PktData *pPktData);

    PktData * LastPktData() const
    {
        return m_pLastPktData;
    }

    //int Compare(StreamSort sortType, StreamItem &other);

    StreamItem(const StreamItem& other): m_pLastPktData(other.LastPktData()), m_isInUse(other.m_isInUse), m_isLocked(other.m_isLocked)
    {
        
    }
};



#endif