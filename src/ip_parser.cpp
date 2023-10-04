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

#include "ip_parser.h"
#include <string.h>
#include "checksum16.h"

#define IPV4_HDR_CHECKSUM_OFFSET 10

Status_t IPParsePacket(const uint8_t *const pPayload, uint32_t payloadLen, IPHdr_t * const pParsedHeader)
{
    if((pPayload != NULL)&&(payloadLen>=IPV4_MIN_HDR_LEN_B))
    {
        pParsedHeader->version = pPayload[0]>>4;
        if(pParsedHeader->version == 4)
        {
            pParsedHeader->IHL = pPayload[0] & 0x0F;
            pParsedHeader->DSCP = pPayload[1] >> 2;
            pParsedHeader->ECN = pPayload[1] & 0x03;
            pParsedHeader->totalLength = PACK_U16(pPayload[2], pPayload[3]);
            
            pParsedHeader->identification = PACK_U16(pPayload[4], pPayload[5]);

            pParsedHeader->flags = pPayload[6] >> 5;
            pParsedHeader->fragmentOffset = 
                (((uint16_t)pPayload[6]&0x1F)<<8) |
                (uint16_t)pPayload[7];
            pParsedHeader->timeToLive = pPayload[8];
            pParsedHeader->protocol = pPayload[9];
            pParsedHeader->headerChecksum = PACK_U16(pPayload[10], pPayload[11]);

            pParsedHeader->srcIpAddress = PACK_U32(pPayload[12], pPayload[13], pPayload[14], pPayload[15]);
            pParsedHeader->dstIpAddress = PACK_U32(pPayload[16], pPayload[17], pPayload[18], pPayload[19]);
                
            pParsedHeader->pPayload = &pPayload[pParsedHeader->IHL*4];
            pParsedHeader->payloadLenBytes = payloadLen - pParsedHeader->IHL*4;
            return STATUS_OK;
        }
    }
    return STATUS_ERROR;
}


uint32_t IPBuildPacket(const IPHdr_t * const pParsedHeader, uint8_t * const pPacket, uint32_t packetMaxLen)
{
    uint32_t pktLen = 0;

    pPacket[pktLen++] = (pParsedHeader->version << 4) | (pParsedHeader->IHL & 0x0F);
    pPacket[pktLen++] = (pParsedHeader->DSCP << 2) | (pParsedHeader->ECN & 0x03);
    pPacket[pktLen++] = UNPACK_U16(pParsedHeader->totalLength, 0);
    pPacket[pktLen++] = UNPACK_U16(pParsedHeader->totalLength, 1);
    pPacket[pktLen++] = UNPACK_U16(pParsedHeader->identification, 0);
    pPacket[pktLen++] = UNPACK_U16(pParsedHeader->identification, 1);
    uint32_t tmp = (((uint16_t)pParsedHeader->flags)<<13) | pParsedHeader->fragmentOffset;
    pPacket[pktLen++] = UNPACK_U16(tmp, 0);
    pPacket[pktLen++] = UNPACK_U16(tmp, 1);
    pPacket[pktLen++] = pParsedHeader->timeToLive;
    pPacket[pktLen++] = pParsedHeader->protocol;
    pPacket[pktLen++] = 0;
    pPacket[pktLen++] = 0;
    UNPACK_U32_ARR(pPacket, pktLen, pParsedHeader->srcIpAddress);
    pktLen += 4;
    UNPACK_U32_ARR(pPacket, pktLen, pParsedHeader->dstIpAddress);
    pktLen += 4;

    //No options currently supported
    memcpy(&pPacket[pktLen], pParsedHeader->pPayload, pParsedHeader->payloadLenBytes);
    pktLen += pParsedHeader->payloadLenBytes;

    uint16_t ipChecksum = checksum16(0, pPacket, IPV4_MIN_HDR_LEN_B);
    pPacket[IPV4_HDR_CHECKSUM_OFFSET] = UNPACK_U16(ipChecksum, 0);
    pPacket[IPV4_HDR_CHECKSUM_OFFSET+1] = UNPACK_U16(ipChecksum, 1);
    
    return pktLen;
}