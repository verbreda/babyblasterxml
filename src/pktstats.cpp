#include "pktstats.h"

#include <cstring>

PktStats::PktStats()
{
    ClearStats();
}

void PktStats::ClearStats()
{
    m_mutex.lock();
    memset(m_sumsB, 0, BIN_CNT*sizeof(uint64_t));
    memset(m_sumsWireB, 0, BIN_CNT*sizeof(uint64_t));
    m_lastBinIdx = 0;
    m_totalBytes = 0;
    m_totalWireBytes = 0;
    m_totalPkts = 0;
    m_ageUS = 0;
    m_bpsLast = 0;
    m_bpsPeak = 0;
    m_bpsWireLast = 0;
    m_bpsWirePeak = 0;

    uint64_t nowUS = getTimeUS();
    m_lastRxTimeUS = nowUS;
    m_lastUpdateTimeUS = nowUS;
    m_mutex.unlock();
}

void PktStats::updateTime(uint64_t currentTimeUS)
{
    uint32_t elapseUS = currentTimeUS - m_lastUpdateTimeUS;

    for(uint32_t i = 0; i < elapseUS/1000; i++)
    {
        m_lastBinIdx = (m_lastBinIdx + 1) % BIN_CNT;
        m_sumsB[m_lastBinIdx] = 0;
        m_sumsWireB[m_lastBinIdx] = 0;
    }
    m_lastUpdateTimeUS = currentTimeUS;
    m_ageUS = currentTimeUS - m_lastRxTimeUS;
}

void PktStats::AddToStats(uint32_t pktLenB)
{
    m_mutex.lock();

    uint64_t nowUS = getTimeUS();
    updateTime(nowUS);

    m_sumsB[m_lastBinIdx] += pktLenB;
    m_totalBytes += pktLenB;

    pktLenB += (8 + 4 + 12);
    m_sumsWireB[m_lastBinIdx] += pktLenB;
    m_totalWireBytes += pktLenB;
    m_totalPkts++;
    m_lastRxTimeUS = nowUS;

    m_mutex.unlock();
}

void PktStats::UpdateBandwidth(uint32_t windowMS)
{
    m_mutex.lock();

    uint64_t nowUS = getTimeUS();
    updateTime(nowUS);
    
    //Get one bin before the current one
    uint32_t binIdx = (m_lastBinIdx == 0) ?  BIN_CNT-1 : m_lastBinIdx -1;
    uint64_t sum = 0;
    uint64_t sumWire = 0;

    //Add the sums working from most recent to oldest
    for (uint32_t i = 0; i < windowMS; i++)
    {
        sum += m_sumsB[binIdx];
        sumWire += m_sumsWireB[binIdx];

        if(binIdx == 0)
        {
            binIdx = BIN_CNT-1;
        }
        else
        {
            binIdx --;
        }
    }

    m_bpsLast = (uint64_t)(1000ull * sum * 8ull / windowMS);

    if(m_bpsLast > m_bpsPeak)
    {
        m_bpsPeak = m_bpsLast;
    }

    m_bpsWireLast = (uint64_t)(1000ull * sumWire * 8ull / windowMS);

    if(m_bpsWireLast > m_bpsWirePeak)
    {
        m_bpsWirePeak = m_bpsWireLast;
    }
    m_mutex.unlock();
}


void Base10ToSIStr(uint64_t cnt, char * siStr)
{
    if(cnt >= 1000000000ull)
    {
        sprintf(siStr, "%3.2f G", (double)cnt/1000000000.0);
    }
    else if(cnt >= 1000000ull)
    {
        sprintf(siStr, "%3.2f M", (double)cnt/1000000.0);
    }
    /*else if(cnt >= 1000ull)
    {
        sprintf(siStr, "%3.2f k", (double)cnt/1000.0);
    }*/
    else
    {
        sprintf(siStr, "%u", cnt);
    }
}
