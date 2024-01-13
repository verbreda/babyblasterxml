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

#include "ipv4_parser.h"
#include <string.h>
#include "checksum16.h"
#include <cstdio>
#include <sstream>

#define IPV4_HDR_CHECKSUM_OFFSET 10

Status_t IPV4Parser::Parse(const uint8_t *const pIPPayload, uint32_t ipPayloadLen,
    const uint8_t **pPayload, uint32_t *pPayloadLen)
{
    Clear();
    if((pIPPayload != NULL)&&(ipPayloadLen>=IPV4_MIN_HDR_LEN_B))
    {
        version = pIPPayload[0]>>4;
        if(version == 4)
        {
            IHL = pIPPayload[0] & 0x0F;
            DSCP = pIPPayload[1] >> 2;
            ECN = pIPPayload[1] & 0x03;
            totalLength = PACK_U16(pIPPayload[2], pIPPayload[3]);
            
            identification = PACK_U16(pIPPayload[4], pIPPayload[5]);

            flags = pIPPayload[6] >> 5;
            fragmentOffset = 
                (((uint16_t)pIPPayload[6]&0x1F)<<8) |
                (uint16_t)pIPPayload[7];
            timeToLive = pIPPayload[8];
            protocol = pIPPayload[9];
            headerChecksum = PACK_U16(pIPPayload[10], pIPPayload[11]);

            srcAddress.FromByteArray(&pIPPayload[12]);
            dstAddress.FromByteArray(&pIPPayload[16]);
            
            if(pPayload != NULL)
            {
                *pPayload = &pIPPayload[IHL*4];
            }
            if(pPayloadLen != NULL)
            {
                *pPayloadLen = ipPayloadLen - IHL*4;
            }
            isValid = true;
            return STATUS_OK;
        }
    }
    return STATUS_ERROR;
}


uint32_t IPV4Parser::Build(uint8_t * const pPacket, uint32_t packetMaxLen, 
    uint8_t * const pPayload, uint32_t payloadLenBytes)
{
    uint32_t pktLen = 0;

    totalLength = 20 + payloadLenBytes;

    pPacket[pktLen++] = (version << 4) | (IHL & 0x0F);
    pPacket[pktLen++] = (DSCP << 2) | (ECN & 0x03);
    pPacket[pktLen++] = UNPACK_U16(totalLength, 0);
    pPacket[pktLen++] = UNPACK_U16(totalLength, 1);
    pPacket[pktLen++] = UNPACK_U16(identification, 0);
    pPacket[pktLen++] = UNPACK_U16(identification, 1);
    uint32_t tmp = (((uint16_t)flags)<<13) | fragmentOffset;
    pPacket[pktLen++] = UNPACK_U16(tmp, 0);
    pPacket[pktLen++] = UNPACK_U16(tmp, 1);
    pPacket[pktLen++] = timeToLive;
    pPacket[pktLen++] = protocol;
    pPacket[pktLen++] = 0;
    pPacket[pktLen++] = 0;

    srcAddress.ToByteArray(&pPacket[pktLen]);
    pktLen += 4;

    dstAddress.ToByteArray(&pPacket[pktLen]);
    pktLen += 4;

    //No options currently supported
    memcpy(&pPacket[pktLen], pPayload, payloadLenBytes);
    pktLen += payloadLenBytes;

    uint16_t ipChecksum = checksum16(0, pPacket, IPV4_MIN_HDR_LEN_B);
    pPacket[IPV4_HDR_CHECKSUM_OFFSET] = UNPACK_U16(ipChecksum, 0);
    pPacket[IPV4_HDR_CHECKSUM_OFFSET+1] = UNPACK_U16(ipChecksum, 1);
    
    return pktLen;
}


void IPProtoToStr(uint8_t proto, char * protoStr)
{
    switch(proto)
    {
        case 0x1:
        strcpy(protoStr, "ICMP");
        break;
        case 0x2:
        strcpy(protoStr, "IGMP");
        break;
        case 0x6:
        strcpy(protoStr, "TCP");
        break;
        case 0x11:
        strcpy(protoStr, "UDP");
        break;

        default:
        sprintf(protoStr, "%u", proto);
        break;
    };
}

std::string IPV4Parser::ToString(void)
{
    std::stringstream ss;

    ss << "IPv4 Header:" << std::endl;
    ss << "\tVer: " << std::dec << unsigned(version) << 
        " IHL: " << std::dec << unsigned(IHL) << 
        " DSCP: " << std::dec << unsigned(DSCP) << 
        " ECN: " << std::dec << unsigned(ECN) << std::endl;
    ss << "\tTotal length:   " << std::dec << totalLength << std::endl;
    ss << "\tIdentification: " << std::dec << identification << std::endl;
    ss << "\tFlags:          0x" << std::hex << unsigned(flags) << std::endl;
    ss << "\tFrag offset:    " << std::dec << fragmentOffset << std::endl;
    ss << "\tTTL:            " << std::dec << unsigned(timeToLive) << std::endl;
    ss << "\tProtocol:       " << std::dec << unsigned(protocol) << std::endl;
    ss << "\tHdr checksum:   0x" << std::hex << headerChecksum << std::endl;
    ss << "\tSrc IP:         " << srcAddress.ToString() << std::endl;
    ss << "\tDst IP:         " << dstAddress.ToString() << std::endl;
    ss << "\t(options not yet supported)" << std::endl;
        
    return ss.str();
}