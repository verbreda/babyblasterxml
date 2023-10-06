#include "common.h"
#include "netdatalist.h"
#include <list>
#include "netdataitem.h"
#include <cstring>

NetDataList::NetDataList()
{
    m_windowMS = 5000;
    FOREACHNETDATAITEM(i)
    {
        m_list[i].isInUse = false;
    }
}



void NetDataList::updateTime(struct NetDataItem *pItem)
{
    uint64_t timeUS = getTimeUS();
    uint32_t timeMS = timeUS / 1000;
    uint32_t elapseMS = timeMS - pItem->lastUpdateTimeMS;
    
    for(uint32_t i = 0; i < elapseMS; i++)
    {
        pItem->lastBinIdx = (pItem->lastBinIdx + 1) % BIN_CNT;
        pItem->sumsB[pItem->lastBinIdx] = 0;
    }
    pItem->lastUpdateTimeMS = timeMS;
}

void NetDataList::Update(struct NetDataItem *pItem)
{
    //Update time, bin index, bw
    updateTime(pItem);

    uint64_t timeUS = getTimeUS();
    uint32_t timeMS = timeUS / 1000;
    uint32_t elapseMS = timeMS - pItem->lastUpdateTimeMS;

    //Remove old entries
    if((timeUS - pItem->lastRxTimeUS >= ENTRY_EXPIRE_US))
    {
        pItem->isInUse = false;
    }

    for(uint32_t i = 0; i < elapseMS; i++)
    {
        pItem->lastBinIdx = (pItem->lastBinIdx + 1) % BIN_CNT;
        pItem->sumsB[pItem->lastBinIdx] = 0;
    }
    pItem->lastUpdateTimeMS = timeMS;

    //Update bandwidth
    uint32_t binIdx = pItem->lastBinIdx;

    double sum = 0;

    for (uint32_t i = 0; i < m_windowMS; i++)
    {
        sum += pItem->sumsB[binIdx];

        if(binIdx == 0)
        {
            binIdx = BIN_CNT-1;
        }
        else
        {
            binIdx --;
        }
    }

    pItem->bps = (uint32_t)(1000.0 * sum * 8 / m_windowMS);
}

void NetDataList::updateEntry(struct NetDataItem *pItem, uint32_t pktLenB)
{
    updateTime(pItem);
  
    pItem->sumsB[pItem->lastBinIdx] += pktLenB;
    pItem->totalByteCount += pktLenB;
    pItem->totalPktCount ++;
    pItem->lastRxTimeUS = getTimeUS();
}

void NetDataList::addEntry(const PktParser &pktParser, uint32_t pktLenB)
{
    FOREACHNETDATAITEM(i)
    {
        if(!m_list[i].isInUse)
        {
            memcpy(&m_list[i].parsedPkt, &pktParser, sizeof(PktParser));
            m_list[i].lastUpdateTimeMS = getTimeUS()/1000;
            m_list[i].isInUse = true;
            
            updateEntry(&m_list[i], pktLenB);
            return;
        }
    }
}


void NetDataList::AddOrUpdate(const PktParser &pktParser, uint32_t pktLenB)
{
    //Add pkt len to sum
    pktLenB += (8+12+4);

    m_mutex.lock();
    FOREACHNETDATAITEM(i)
    {
        if( (m_list[i].isInUse) && m_list[i].parsedPkt.IsEqual(pktParser))
        {
            updateEntry(&m_list[i], pktLenB);
            m_mutex.unlock();
            return;
        }
    }

    addEntry(pktParser, pktLenB);
    m_mutex.unlock();
}

