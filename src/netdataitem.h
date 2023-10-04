#ifndef NET_DATA_ITEM_H
#define NET_DATA_ITEM_H

#include "common.h"
#include "ethhdr.h"
#include "iphdr.h"

#include <mutex>

#define BIN_CNT 5000 // one sum per ms for 5 s

struct NetDataItem
{
    bool isInUse;
    uint32_t sumsB[BIN_CNT];
    uint32_t lastBinIdx;
    uint32_t lastUpdateTimeMS;
    uint64_t lastRxTimeUS;
    bool isChanged;
    bool isNew;
    bool isDeleted;

    uint32_t bps;

    EthHdr_t ethHdr;
    uint8_t srcIP[4];
    uint8_t dstIP[4];
    uint8_t protocol;
    uint32_t srcPort;
    uint32_t dstPort;

    uint64_t totalPktCount;
    uint64_t totalByteCount;
};



#endif