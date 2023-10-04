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

#ifndef ETH_HDR_H
#define ETH_HDR_H

#include "common.h"

#define ETH_ADDR_LEN_B 6
#define ETH_MAX_PKT_LEN_B 1522
#define ETH_MAX_HDR_LEN_B 18

#define ETH_PACK_VLAN_TAG(pcp, dei, vid) (\
    (((uint32_t)ETH_TYPE_VLAN)<<16) | \
    (((uint32_t)(pcp)&0x00000003)<<13) | \
    (((uint32_t)(dei)&0x00000001)<<12) | \
    ((uint32_t)(vid)&0x00000FFF))


typedef enum EthType_e
{
    ETH_TYPE_IPV4     = 0x0800,
    ETH_TYPE_ARP      = 0x0806,
    ETH_TYPE_RARP     = 0x8035,
    ETH_TYPE_VLAN     = 0x8100,
    ETH_TYPE_IPV6     = 0x86DD,
    ETH_TYPE_PTP      = 0x88F7,
    ETH_TYPE_VLAN_DBL = 0x9100

} EthType_t;


typedef struct EthHdr_s
{
    uint8_t dstMac[ETH_ADDR_LEN_B];
    uint8_t srcMac[ETH_ADDR_LEN_B];
    bool isTagged;
    uint8_t pcp;
    bool dei;
    uint16_t vid;
    uint16_t ethType;
} EthHdr_t;


#endif