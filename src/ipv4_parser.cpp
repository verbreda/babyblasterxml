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

            memcpy(srcAddress, &pIPPayload[12], IPV4_ADDRESS_LEN_B);
            memcpy(dstAddress, &pIPPayload[16], IPV4_ADDRESS_LEN_B);
            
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