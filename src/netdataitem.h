#ifndef NET_DATA_ITEM_H
#define NET_DATA_ITEM_H

#include "common.h"
#include "pkt_parser.h"
#include <mutex>
#include "pktstats.h"

class NetDataItem : public PktStats
{
    std::mutex m_mutex;
    bool m_isInUse;
    PktParser m_parsedPkt;
    
    public:

    NetDataItem()
    {
        m_isInUse = false;
    }

    void Clear()
    {
        m_parsedPkt.Clear();
        m_isInUse = false;
    }

    bool IsInUse()
    {
        return m_isInUse;
    }
    void SetInUse(bool inUse)
    {
        m_isInUse = inUse;
    }

    void SetParsedPkt(const PktParser & parsedPkt);

    PktParser ParsedPkt()
    {
        return m_parsedPkt;
    }

    

    
};



#endif