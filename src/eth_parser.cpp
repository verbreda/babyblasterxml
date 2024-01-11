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

#include "eth_parser.h"
#include <cstring>
#include <cstdlib>
#include <cstdio>

Status_t EthParser::Parse(const uint8_t * const pRawPacket, 
    uint32_t packetLenBytes, const uint8_t **pPayload, uint32_t *pPayloadLen)
{
    Clear();

    if((pRawPacket != NULL)&&(packetLenBytes>=14))
    {  
        dstMac.FromByteArray(&pRawPacket[0]);
        srcMac.FromByteArray(pRawPacket+ETH_ADDR_LEN_B);

        ethType = PACK_U16(pRawPacket[12], pRawPacket[13]);
            
        if(ethType == ETH_TYPE_VLAN)
        {
            if(packetLenBytes>=18)
            {
                isTagged = true;
                pcp = pRawPacket[14]>>5;
                dei = (pRawPacket[14]>>4)&0x1;
                vid = 
                    ((uint16_t)(pRawPacket[14]&0xF)<<8) | 
                    (uint16_t)(pRawPacket[15]);
                ethType = PACK_U16(pRawPacket[16], pRawPacket[17]);

                if(pPayload != NULL)
                {
                    *pPayload = &pRawPacket[18];
                }
                if(pPayloadLen != NULL)
                {
                    *pPayloadLen = packetLenBytes-18;
                }
                isValid = true;
                return STATUS_OK;
            }
            else
            {
                return STATUS_ERROR;
            }
        }
        else
        {
            isTagged = false;
            if(pPayload != NULL)
            {
                *pPayload = &pRawPacket[14];
            }
            if(pPayloadLen != NULL)
            {
                *pPayloadLen = packetLenBytes-14;
            }
            isValid = true;
            return STATUS_OK;
        }
    }

    return STATUS_ERROR;
}


uint32_t EthParser::Build(
    uint8_t *pPacket, uint32_t packetMaxLen, uint8_t *pPayload, uint32_t payloadLenBytes)
{
    uint32_t pktLen = 0;
    
    dstMac.ToByteArray(&pPacket[pktLen]);
    pktLen += ETH_ADDR_LEN_B;
    srcMac.ToByteArray(&pPacket[pktLen]);
    pktLen += ETH_ADDR_LEN_B;

    if(isTagged)
    {
        uint32_t vlanTag = ETH_PACK_VLAN_TAG(pcp, dei, 
            vid);
        pPacket[pktLen++] = UNPACK_U32(vlanTag, 0);
        pPacket[pktLen++] = UNPACK_U32(vlanTag, 1);
        pPacket[pktLen++] = UNPACK_U32(vlanTag, 2);
        pPacket[pktLen++] = UNPACK_U32(vlanTag, 3);
    }
    
    pPacket[pktLen++] = UNPACK_U16(ethType, 0);
    pPacket[pktLen++] = UNPACK_U16(ethType, 1);
    memcpy(&pPacket[pktLen], pPayload, payloadLenBytes);
    pktLen += payloadLenBytes;
    
    return pktLen;    
}

void EthTypeToStr(uint16_t ethType, char * ethTypeStr)
{
    switch(ethType)
    {
        case ETH_TYPE_ARP:
        strcpy(ethTypeStr, "ARP");
        return;
        case ETH_TYPE_IPV4:
        strcpy(ethTypeStr, "IPv4");
        return;
        case ETH_TYPE_VLAN:
        strcpy(ethTypeStr, "VLAN");
        return;
        case ETH_TYPE_IPV6:
        strcpy(ethTypeStr, "IPv6");
        return;
        case ETH_TYPE_PTP:
        strcpy(ethTypeStr, "PTP");
        return;

        default:
        if(ethType <= 1500)
        {
            strcpy(ethTypeStr, "EII");
        }
        else
        {
            sprintf(ethTypeStr, "0x%04X", ethType);
        }
        break;
    }
}