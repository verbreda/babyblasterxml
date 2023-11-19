#ifndef PKT_DEFS_H
#define PKT_DEFS_H

#include "common.h"
#include <vector>
#include <string>
#include "pkt_parser.h"
#include "tinyxml2.h"
using namespace tinyxml2;


struct PktDef
{
    std::string name;
    PktParser def;
    uint32_t periodUS;

    PktDef()
    {
        name = "undefined";
        
        def.Clear();
        def.ethHdr.dstMac.FromString(DEFAULT_DST_MAC);
        def.ethHdr.srcMac.FromString(DEFAULT_SRC_MAC);
        def.ethHdr.ethType = ETH_TYPE_IPV4;
        def.ethHdr.vid = 1;
        def.ethHdr.pcp = 7;
        def.ethHdr.isTagged = true;
        def.ethHdr.isValid = true;
        def.ipHdr.srcAddress.FromString("192.168.1.1");
        def.ipHdr.dstAddress.FromString("239.0.0.1");
        def.ipHdr.isValid = true;
        def.udpHdr.srcPort = 1234;
        def.udpHdr.dstPort = 1234;
        def.udpHdr.isValid = true;
        def.pktLenB = 128;
        def.payloadLen = DEFAULT_PAYLOAD_LEN;

        periodUS = 1000000;
    }
};

class PktDefs : public std::vector<PktDef>
{
    uint32_t m_selectedIdx;

    public:
    PktDefs();
    ~PktDefs();
    uint32_t SelectedIdx();
    Status_t LoadFromXml();
    Status_t SaveToXml();

    void LineUp() 
    { 
        m_selectedIdx = 
            (m_selectedIdx > 0) ?
            m_selectedIdx - 1 :
            0;
    }
    void LineDown() 
    { 
        m_selectedIdx = 
            (m_selectedIdx + 1 < size()) ?
            m_selectedIdx + 1 :
            size() - 1;
    }
};

#endif