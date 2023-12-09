/*
The MIT License (MIT)

Copyright (c) 2023 David Verbree

Permission is hereby granted, free of charge, to any person obtaining a copy of 
this software and associated documentation files (the "Software"), to deal in 
the Software without restriction, including without limitation the rights to 
use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies of
the Software, and to permit persons to whom the Software is furnished to do so, 
subject to the following conditions:

The above copyright notice and this permission notice shall be included in all 
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR 
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, 
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE 
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER 
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, 
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE 
SOFTWARE.
*/


#ifndef PKT_PARSER_H
#define PKT_PARSER_H

#include "common.h"
#include "eth_parser.h"
#include "ipv4_parser.h"
#include "ipv6_parser.h"
#include "udp_parser.h"
#include "tcp_parser.h"
#include "arp_parser.h"
#include "igmp_parser.h"

struct PktParser
{
    uint32_t pktLenB;
    EthParser ethHdr;
    IPV4Parser ipHdr;
    IPV6Parser ipv6Hdr;
    UDPParser udpHdr;
    TCPParser tcpHdr;
    ARPParser arpHdr;
    IGMPParser igmpHdr;

    uint8_t lastPacket[ETH_MAX_PKT_LEN_B];
    const uint8_t * pPayload;
    uint32_t payloadLen;

    PktParser()
    {
        Clear();
    }

    void Clear(void)
    {
        memset(lastPacket, 0, ETH_MAX_PKT_LEN_B);
        ethHdr.Clear();
        ipHdr.Clear();
        ipv6Hdr.Clear();
        udpHdr.Clear();
        tcpHdr.Clear();
        igmpHdr.Clear();
        payloadLen = 0;
        pktLenB = 0;
        pPayload = NULL;
    }


    Status_t Parse(uint8_t * pPkt, uint32_t pktLen);

    uint32_t Build(uint8_t *pPktBuffer, uint8_t * pPayload, uint32_t payloadLen);


    bool IsEqual(const PktParser &other)
    {
        if(ethHdr.IsEqual(other.ethHdr))
        {
            if( (ipHdr.isValid && (ipHdr.IsEqual(other.ipHdr))) ||
                (ipv6Hdr.isValid && (ipv6Hdr.IsEqual(other.ipv6Hdr)))
              )
            {
                if(udpHdr.isValid && udpHdr.IsEqual(other.udpHdr))
                {
                    return true;
                }
                //both invalid
                else if(!udpHdr.isValid && !other.udpHdr.isValid)
                {
                    return true;
                }
            }
            //Else if both are invalid
            else if((!ipHdr.isValid && !other.ipHdr.isValid) &&
                (!ipv6Hdr.isValid && !other.ipv6Hdr.isValid))
            {

                return true;
            }
        }
        
        return false;
    }
};


#endif