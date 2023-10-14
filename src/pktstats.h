#ifndef PKT_STATS_H
#define PKT_STATS_H

#include "common.h"
#include <mutex>

#define BIN_CNT 10000 // one sum per ms for 5 s

class PktStats
{
    std::mutex m_mutex;

    uint64_t m_sumsB[BIN_CNT];
    uint32_t m_lastBinIdx;
    uint64_t m_lastUpdateTimeMS;
    uint64_t m_lastRxTimeUS;
    uint64_t m_ageMS;
    uint64_t m_totalBytes;
    uint64_t m_totalPkts;

    void updateTime(uint64_t currentTimeUS);

    public:

    PktStats();

    void AddToStats(uint32_t pktLenB);
    void ClearStats();
    uint64_t Bandwidth(uint32_t windowMS);

    uint64_t TotalBytes()
    {
        return m_totalBytes;
    }
    uint64_t TotalPkts()
    {
        return m_totalPkts;
    }
    uint64_t AgeMS()
    {
        return m_ageMS;
    }
};


#endif
