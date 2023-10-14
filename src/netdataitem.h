#ifndef NET_DATA_ITEM_H
#define NET_DATA_ITEM_H

#include "common.h"
#include "pkt_parser.h"
#include <mutex>
#include "pktstats.h"

class NetDataItem : public PktStats
{

    public:
    bool isInUse;
    PktParser parsedPkt;
    
};


void BPSToStr(uint64_t bps, char * bpsStr);

#endif