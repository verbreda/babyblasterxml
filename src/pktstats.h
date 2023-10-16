#ifndef PKT_STATS_H
#define PKT_STATS_H

#include "common.h"
#include <mutex>

#define BIN_CNT 10000 // one sum per ms for 5 s

class PktStats
{
    std::mutex m_mutex;

    uint64_t m_sumsB[BIN_CNT];
    uint64_t m_sumsWireB[BIN_CNT];
    uint32_t m_lastBinIdx;
    uint64_t m_lastUpdateTimeUS;
    uint64_t m_lastRxTimeUS;
    uint64_t m_ageUS;
    uint64_t m_totalBytes;
    uint64_t m_totalWireBytes;
    uint64_t m_totalPkts;
    uint64_t m_bpsLast;
    uint64_t m_bpsPeak;
    uint64_t m_bpsWireLast;
    uint64_t m_bpsWirePeak;

    void updateTime(uint64_t currentTimeUS);

    public:

    PktStats();

    void AddToStats(uint32_t pktLenB);
    void ClearStats();
    void UpdateBandwidth(uint32_t windowMS);

    uint64_t TotalBytes()
    {
        return m_totalBytes;
    }

    uint64_t TotalWireBytes()
    {
        return m_totalWireBytes;
    }

    uint64_t TotalPkts()
    {
        return m_totalPkts;
    }
    uint64_t AgeMS()
    {
        return m_ageUS/1000;
    }
    uint64_t PeakBandwidth(void)
    {
        return m_bpsPeak;
    }
    uint64_t Bandwidth(void)
    {
        return m_bpsLast;
    }
    uint64_t PeakWireBandwidth(void)
    {
        return m_bpsWirePeak;
    }
    uint64_t WireBandwidth(void)
    {
        return m_bpsWireLast;
    }
};


void Base10ToSIStr(uint64_t cnt, char * siStr);

#endif
