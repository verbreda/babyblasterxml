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

#include "ether.h"
#include "string.h"
#include <stdio.h>
#include "port.h"

//#define ETH_DEBUG_PRINT



Status_t EthParseHeader(const uint8_t * const pRawPacket, 
    uint32_t packetLenBytes, EthHdr_t *pParsedHdr, const uint8_t **pPayload, uint32_t *pPayloadLen)
{
    if((pRawPacket != NULL)&&(packetLenBytes>=14))
    {
        memset(pParsedHdr, 0, sizeof(EthHdr_t));
        memcpy(pParsedHdr->dstMac, pRawPacket, ETH_ADDR_LEN_B);
        memcpy(pParsedHdr->srcMac, pRawPacket+ETH_ADDR_LEN_B, ETH_ADDR_LEN_B);

        pParsedHdr->ethType = PACK_U16(pRawPacket[12], pRawPacket[13]);
            
        if(pParsedHdr->ethType == ETH_TYPE_VLAN)
        {
            if(packetLenBytes>=18)
            {
                pParsedHdr->isTagged = true;
                pParsedHdr->pcp = pRawPacket[14]>>5;
                pParsedHdr->dei = (pRawPacket[14]>>4)&0x1;
                pParsedHdr->vid = 
                    ((uint16_t)(pRawPacket[14]&0xF)<<8) | 
                    (uint16_t)(pRawPacket[15]);
                pParsedHdr->ethType = PACK_U16(pRawPacket[16], pRawPacket[17]);

                if(pPayload != NULL)
                {
                    *pPayload = &pRawPacket[18];
                }
                if(pPayloadLen != NULL)
                {
                    *pPayloadLen = packetLenBytes-18;
                }
            }
            else
            {
                return STATUS_ERROR;
            }
        }
        else
        {
            pParsedHdr->isTagged = false;
            if(pPayload != NULL)
            {
                *pPayload = &pRawPacket[14];
            }
            if(pPayloadLen != NULL)
            {
                *pPayloadLen = packetLenBytes-14;
            }
        }

        return STATUS_OK;
    }

    return STATUS_ERROR;
}


uint32_t EthBuildPacket(EthHdr_t *pParsedHdr, 
    uint8_t *pPacket, uint32_t packetMaxLen, uint8_t *pPayload, uint32_t payloadLenBytes)
{
    uint32_t pktLen = 0;
    
    memcpy(&pPacket[pktLen], pParsedHdr->dstMac, ETH_ADDR_LEN_B);
    pktLen += ETH_ADDR_LEN_B;
    memcpy(&pPacket[pktLen], pParsedHdr->srcMac, ETH_ADDR_LEN_B);
    pktLen += ETH_ADDR_LEN_B;

    if(pParsedHdr->isTagged)
    {
        uint32_t vlanTag = ETH_PACK_VLAN_TAG(pParsedHdr->pcp, pParsedHdr->dei, 
            pParsedHdr->vid);

        UNPACK_U32_ARR(pPacket, pktLen, vlanTag);

        pktLen += 4;
    }
    
    pPacket[pktLen++] = UNPACK_U16(pParsedHdr->ethType, 0);
    pPacket[pktLen++] = UNPACK_U16(pParsedHdr->ethType, 1);
    memcpy(&pPacket[pktLen], pPayload, payloadLenBytes);
    pktLen += payloadLenBytes;
    
    return pktLen;    
}

