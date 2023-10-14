#include "common.h"
#include "netdatalist.h"
#include <list>
#include "netdataitem.h"
#include <cstring>

NetDataList::NetDataList()
{
    LockList();
    FOREACHNETDATAITEM(i)
    {
        m_list[i].Clear();
    }
    UnlockList();
}

void NetDataList::updateEntry(struct NetDataItem *pItem, const PktParser &pktParser)
{
    pItem->SetParsedPkt(pktParser);
    pItem->AddToStats(pktParser.pktLenB);
}

void NetDataList::addEntry(const PktParser &pktParser)
{
    FOREACHNETDATAITEM(i)
    {
        if(!m_list[i].IsInUse())
        {
            m_list[i].ClearStats();
            m_list[i].SetInUse(true);
            
            updateEntry(&m_list[i], pktParser);
            return;
        }
    }
}


void NetDataList::AddOrUpdate(const PktParser &pktParser)
{
    LockList();
    FOREACHNETDATAITEM(i)
    {
        if( (m_list[i].IsInUse()) && m_list[i].ParsedPkt().IsEqual(pktParser))
        {
            updateEntry(&m_list[i], pktParser);
            UnlockList();
            return;
        }
    }

    addEntry(pktParser);
    UnlockList();
}


void NetDataList::RemoveOld(uint64_t ageMS)
{
    LockList();
    FOREACHNETDATAITEM(i)
    {
        if( (m_list[i].IsInUse()) && (m_list[i].AgeMS() >= ageMS))
        {
            m_list[i].SetInUse(false);
        }
    }

    UnlockList();
}

struct NetDataItem * NetDataList::GetItem(uint32_t idx)
{
    return &m_list[idx];
}
