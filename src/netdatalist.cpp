#include "common.h"
#include "netdatalist.h"
#include <list>
#include "netdataitem.h"
#include <cstring>

NetDataList::NetDataList()
{
    FOREACHNETDATAITEM(i)
    {
        m_list[i].isInUse = false;
    }
}

void NetDataList::updateEntry(struct NetDataItem *pItem, const PktParser &pktParser)
{
    memcpy(&pItem->parsedPkt, &pktParser, sizeof(PktParser));
    pItem->AddToStats(pktParser.pktLenB);
}

void NetDataList::addEntry(const PktParser &pktParser)
{
    FOREACHNETDATAITEM(i)
    {
        if(!m_list[i].isInUse)
        {
            m_list[i].ClearStats();
            m_list[i].isInUse = true;
            
            updateEntry(&m_list[i], pktParser);
            return;
        }
    }
}


void NetDataList::AddOrUpdate(const PktParser &pktParser)
{
    m_mutex.lock();
    FOREACHNETDATAITEM(i)
    {
        if( (m_list[i].isInUse) && m_list[i].parsedPkt.IsEqual(pktParser))
        {
            updateEntry(&m_list[i], pktParser);
            m_mutex.unlock();
            return;
        }
    }

    addEntry(pktParser);
    m_mutex.unlock();
}


void NetDataList::RemoveOld(uint64_t ageMS)
{
    m_mutex.lock();
    FOREACHNETDATAITEM(i)
    {
        if( (m_list[i].isInUse) && (m_list[i].AgeMS() >= ageMS))
        {
            m_list[i].isInUse = false;
        }
    }

    m_mutex.unlock();
}