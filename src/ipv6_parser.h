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

#ifndef IPV6_PARSER_H
#define IPV6_PARSER_H

#include "common.h"
#include "ipv4_parser.h"
#include <cstring>


#define IPV6_MAX_PKT_LEN_B (ETH_MAX_PKT_LEN_B-ETH_MAX_HDR_LEN_B)
#define IPV6_HDR_LEN_B 40
#define IPV6_DEF_MTU_B 1280

#define IPV6_ADDRESS_LEN_B 16
#define IPV6_MAX_STR_LEN 20 //includes null

struct IPV6Parser
{
    uint8_t version; //Must be 6
    uint8_t trafficClass;
    uint32_t flowLabel; //20 bits
    uint16_t payloadLengthB;
    uint8_t protocol;
    uint8_t hopLimit;
    uint8_t srcAddress[IPV6_ADDRESS_LEN_B];
    uint8_t dstAddress[IPV6_ADDRESS_LEN_B];
    
    bool isValid;

    IPV6Parser()
    {
        Clear();
    }

    void Clear(void)
    {
        version = 6;
        trafficClass = 0;
        flowLabel = 0;
        payloadLengthB = 0;
        protocol = 0;
        hopLimit = 0;
        memset(srcAddress, 0, IPV6_ADDRESS_LEN_B);
        memset(dstAddress, 0, IPV6_ADDRESS_LEN_B);
        isValid = false;
    }

    bool IsEqual(const IPV6Parser &pOther)
    {
        if( (isValid && pOther.isValid) &&
            (memcmp(srcAddress, pOther.srcAddress, IPV6_ADDRESS_LEN_B)==0) &&
            (memcmp(dstAddress, pOther.dstAddress, IPV6_ADDRESS_LEN_B)==0) &&
            (protocol == pOther.protocol)
            )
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