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

#include "ipv6_parser.h"
#include <string.h>
#include "checksum16.h"

#define IPV4_HDR_CHECKSUM_OFFSET 10

Status_t IPV6Parser::Parse(const uint8_t *const pIPPayload, uint32_t ipPayloadLen,
    const uint8_t **pPayload, uint32_t *pPayloadLen)
{
    Clear();
    if((pIPPayload != NULL)&&(ipPayloadLen>=IPV6_HDR_LEN_B))
    {
        version = pIPPayload[0]>>4;
        if(version == 6)
        {
            trafficClass = ((pIPPayload[0] & 0x0F) << 4) | (pIPPayload[1] >> 4);
            flowLabel = 
                ((uint32_t)(pIPPayload[1] & 0x0F) << 16) |
                ((uint32_t)pIPPayload[2] << 8) |
                (uint32_t)pIPPayload[3];
            
            payloadLengthB = PACK_U16_ARR(pIPPayload, 4);
            protocol = pIPPayload[6];
            hopLimit = pIPPayload[7];
            memcpy(srcAddress, &pIPPayload[8], IPV6_ADDRESS_LEN_B);
            memcpy(dstAddress, &pIPPayload[8], IPV6_ADDRESS_LEN_B);
            
            if(pPayload != NULL)
            {
                *pPayload = &pIPPayload[IPV6_HDR_LEN_B];
            }
            if(pPayloadLen != NULL)
            {
                *pPayloadLen = (uint32_t)payloadLengthB;
            }
            isValid = true;
            return STATUS_OK;
        }
    }
    return STATUS_ERROR;
}
