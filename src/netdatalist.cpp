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



void NetDataList::RemoveOldEntries(void)
{
    uint64_t nowS = getTimeS();
    uint64_t expireS = nowS - 10;

    m_mutex.lock();
    FOREACHNETDATAITEM(i)
    {
        if((m_list[i].isInUse) &&
         (m_list[i].lastRxTimeUS/1000000 < expireS))
        {
            m_list[i].isInUse = false;
        }
    }
    m_mutex.unlock();
}


bool NetDataList::EthHdrMatch(EthHdr_t *pEthHdr1, EthHdr_t *pEthHdr2)
{
    if(memcmp(pEthHdr1, pEthHdr2, sizeof(EthHdr_t)) == 0)
    {
        return true;
    }
    else
    {
        return false;
    }
}

void NetDataList::UpdateTime(struct NetDataItem *pItem)
{
    //Update time and therefore bps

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

void NetDataList::UpdateEntry(struct NetDataItem *pItem, uint32_t pktLenB)
{
    UpdateTime(pItem);
  
    pItem->sumsB[pItem->lastBinIdx] += pktLenB;
    pItem->totalByteCount += pktLenB;
    pItem->totalPktCount ++;
    pItem->lastRxTimeUS = getTimeUS();
}

void NetDataList::AddEntry(EthHdr_t *pEthHdr, IPHdr_t *pIpHdr, uint32_t pktLenB)
{
    FOREACHNETDATAITEM(i)
    {
        if(!m_list[i].isInUse)
        {
            memset(&m_list[i], 0, sizeof(NetDataItem));
            memcpy(&m_list[i].ethHdr, pEthHdr, sizeof(EthHdr_t));
            if(pIpHdr != NULL)
            {
                memcpy(&m_list[i].ipHdr, pIpHdr, sizeof(IPHdr_t));
            }
            m_list[i].lastUpdateTimeMS = getTimeUS()/1000;
            m_list[i].isInUse = true;
            UpdateEntry(&m_list[i], pktLenB);
            return;
        }
    }
}

void NetDataList::AddOrUpdate(EthHdr_t *pEthHdr, IPHdr_t *pIpHdr, uint32_t pktLenB)
{
    //Add pkt len to sum
    pktLenB += (8+12+4);

    m_mutex.lock();
    FOREACHNETDATAITEM(i)
    {
        if( (m_list[i].isInUse) && 
        (EthHdrMatch(pEthHdr, &m_list[i].ethHdr)))
        {
            if(pEthHdr->ethType == ETH_TYPE_IPV4)
            {
                if(
                (m_list[i].ipHdr.srcIpAddress == pIpHdr->srcIpAddress) &&
                (m_list[i].ipHdr.dstIpAddress == pIpHdr->dstIpAddress))
                {
                    UpdateEntry(&m_list[i], pktLenB);
                    m_mutex.unlock();
                    return;
                }
            }
            else
            {   
                UpdateEntry(&m_list[i], pktLenB);
                m_mutex.unlock();
                return;
            }
        }
    }

    AddEntry(pEthHdr, pIpHdr, pktLenB);
    
    m_mutex.unlock();
}


uint32_t NetDataList::GetBandwidth(struct NetDataItem *pItem,
    uint32_t windowMS)
{  
    UpdateTime(pItem);
  

    uint32_t binIdx = pItem->lastBinIdx;

    double sum = 0;

    for (uint32_t i = 0; i < windowMS; i++)
    {
        sum += pItem->sumsB[binIdx];

        if(binIdx == 0)
        {
            binIdx = BIN_CNT -1;
        }
        else
        {
            binIdx --;
        }
    }

    uint32_t bitsPerS = (uint32_t)(1000.0 * sum * 8 / windowMS);
    return bitsPerS;
}