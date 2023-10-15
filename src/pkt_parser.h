#ifndef PKT_PARSER_H
#define PKT_PARSER_H

#include "common.h"
#include "eth_parser.h"
#include "ipv4_parser.h"
#include "ipv6_parser.h"
#include "udp_parser.h"
#include "tcp_parser.h"
#include "arp_parser.h"

struct PktParser
{
    uint32_t pktLenB;
    EthParser ethHdr;
    IPV4Parser ipHdr;
    IPV6Parser ipv6Hdr;
    UDPParser udpHdr;
    TCPParser tcpHdr;
    ARPParser arpHdr;

    uint8_t lastPacket[ETH_MAX_PKT_LEN_B];
    const uint8_t * pPayload;
    uint32_t payloadLen;

    PktParser()
    {
        Clear();
    }

    void Clear(void)
    {
        ethHdr.Clear();
        ipHdr.Clear();
        ipv6Hdr.Clear();
        udpHdr.Clear();
        tcpHdr.Clear();
        payloadLen = 0;
        pktLenB = 0;
        pPayload = NULL;
    }


    Status_t Parse(uint8_t * pPkt, uint32_t pktLen);


    bool IsEqual(const PktParser &other)
    {
        if(ethHdr.IsEqual(other.ethHdr))
        {
            if(!ipHdr.isValid || !other.ipHdr.isValid || ipHdr.IsEqual(other.ipHdr) ||
             !ipv6Hdr.isValid || !other.ipv6Hdr.isValid || ipv6Hdr.IsEqual(other.ipv6Hdr))
            {
                if(!udpHdr.isValid || !other.udpHdr.isValid || udpHdr.IsEqual(other.udpHdr))
                {
                    return true;
                }
            }
        }
        return false;
    }
};


#endif