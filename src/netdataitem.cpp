#include "netdataitem.h"
#include <cstdlib>
#include <cstring>

void BPSToStr(uint64_t bps, char * bpsStr)
{
    if(bps >= 1000000000ull)
    {
        double gbps = (double)bps/1000000000.0;
        sprintf(bpsStr, "%3.2f G", gbps);
    }
    else if(bps >= 1000000ull)
    {
        double mbps = (double)bps/1000000.0;
        sprintf(bpsStr, "%3.2f M", mbps);
    }
    else if(bps >= 1000ull)
    {
        double kbps = (double)bps/1000.0;
        sprintf(bpsStr, "%3.2f k", kbps);
    }
    else
    {
        sprintf(bpsStr, "%u", bps);
    }
}