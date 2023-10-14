#include "pktstats.h"

#include <cstring>

PktStats::PktStats()
{
    ClearStats();
}

void PktStats::ClearStats()
{
    memset(m_sumsB, 0, BIN_CNT*sizeof(uint64_t));    
    m_lastBinIdx = 0;
    m_totalBytes = 0;
    m_totalPkts = 0;
    m_ageMS = 0;

    uint64_t nowUS = getTimeUS();
    uint64_t nowMS = nowUS/1000;

    m_lastRxTimeUS = nowUS;
    m_lastUpdateTimeMS = nowMS;
}

void PktStats::updateTime(uint64_t currentTimeUS)
{
    uint32_t currentTimeMS = currentTimeUS / 1000;
    uint32_t elapseMS = currentTimeMS - m_lastUpdateTimeMS;

    for(uint32_t i = 0; i < elapseMS; i++)
    {
        m_lastBinIdx = (m_lastBinIdx + 1) % BIN_CNT;
        m_sumsB[m_lastBinIdx] = 0;
    }
    m_lastUpdateTimeMS = currentTimeMS;
    m_ageMS = currentTimeMS - m_lastRxTimeUS/1000;
}

void PktStats::AddToStats(uint32_t pktLenB)
{
    m_mutex.lock();

    uint64_t nowUS = getTimeUS();
    updateTime(nowUS);
    //Add pkt overhead: 8 preamble, 12 IPG, 4 FCS
    pktLenB += (8+12+4);

    m_sumsB[m_lastBinIdx] += pktLenB;
    m_totalBytes += pktLenB;
    m_totalPkts ++;
    m_lastRxTimeUS = nowUS;

    m_mutex.unlock();
}


uint64_t PktStats::Bandwidth(uint32_t windowMS)
{
    m_mutex.lock();

    uint64_t nowUS = getTimeUS();
    updateTime(nowUS);
    
    //Get one bin before the current one
    uint32_t binIdx = (m_lastBinIdx == 0) ?  BIN_CNT-1 : m_lastBinIdx -1;
    uint64_t sum = 0;

    //Add the sums working from most recent to oldest
    for (uint32_t i = 0; i < windowMS; i++)
    {
        sum += m_sumsB[binIdx];

        if(binIdx == 0)
        {
            binIdx = BIN_CNT-1;
        }
        else
        {
            binIdx --;
        }
    }
    m_mutex.unlock();

    uint64_t bps = (uint64_t)(1000ull * sum * 8ull / windowMS);
    return bps;    
}
