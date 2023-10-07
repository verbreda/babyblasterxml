#ifndef NET_DATA_ITEM_H
#define NET_DATA_ITEM_H

#include "common.h"
#include "pkt_parser.h"
#include <mutex>

#define BIN_CNT 10000 // one sum per ms for 5 s

struct NetDataItem
{
    bool isInUse;
    uint64_t sumsB[BIN_CNT];
    uint32_t lastBinIdx;
    uint32_t lastUpdateTimeMS;
    uint64_t lastRxTimeUS;

    uint64_t bps;
    uint32_t windowMS;

    PktParser parsedPkt;
    
    uint64_t totalPktCount;
    uint64_t totalByteCount;
};


void BPSToStr(uint64_t bps, char * bpsStr);

#endif