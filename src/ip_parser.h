/*
The MIT License (MIT)

Copyright (c) 2019 David Verbree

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

#ifndef IP_PARSER_H
#define IP_PARSER_H

#include "common.h"


#define IP_MAX_PKT_LEN_B (ETH_MAX_PKT_LEN_B-ETH_MAX_HDR_LEN_B)
#define IPV4_MIN_HDR_LEN_B 20 //without options

#define IPV4_FLAG_NONE (1<<0)
#define IPV4_FLAG_DONT_FRAGMENT (1<<1)
#define IPV4_FLAG_MORE_FRAGMENTS (1<<2)


typedef enum IPProtocol_e
{
    IPV4_PROTOCOL_ICMP      = 0x01,
    IPV4_PROTOCOL_IGMP      = 0x02,
    IPV4_PROTOCOL_TCP       = 0x06,
    IPV4_PROTOCOL_UDP       = 0x11,
    IPV4_PROTOCOL_UDPLITE   = 0x88
} IPProtocol_t;

struct IPParser
{
    uint8_t version; //Must be 4
    uint8_t IHL;
    uint8_t DSCP;
    uint8_t ECN;
    uint16_t totalLength;
    uint16_t identification;
    uint8_t flags;
    uint16_t fragmentOffset;
    uint8_t timeToLive;
    uint8_t protocol;
    uint16_t headerChecksum;
    uint32_t srcIpAddress;
    uint32_t dstIpAddress;
    bool isValid;

    IPParser()
    {
        Clear();
    }

    void Clear(void)
    {
        srcIpAddress = 0;
        dstIpAddress = 0;
        isValid = false;
    }

    bool IsEqual(const IPParser &pOther)
    {
        if( (isValid == pOther.isValid) &&
            (srcIpAddress == pOther.srcIpAddress) &&
            (dstIpAddress == pOther.dstIpAddress))
        {
            return true;
        }
        else
        {
            return false;
        }
    }



    Status_t Parse(const uint8_t *const pIPPayload, uint32_t ipPayloadLen,
    const uint8_t **pPayload, uint32_t *pPayloadLen);

};





#endif