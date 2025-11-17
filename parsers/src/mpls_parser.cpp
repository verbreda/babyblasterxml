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

#include "mpls_parser.h"
#include <string.h>
#include <cstdio>
#include <sstream>


Status_t MPLSParser::Parse(const uint8_t *const pEthPayload, uint32_t ethPayloadLen,
    const uint8_t **pIPPacket, uint32_t *pIPPacketLen)
{
    Clear();
    if(pEthPayload != NULL)
    {
        uint32_t offset = 0;

        while(offset + 4 >= ethPayloadLen)
        {
            uint32_t rawLabel = PACK_U32_ARR(pEthPayload, offset);
            offset += 4;
            labels[labelCount].label = rawLabel >> 12;
            labels[labelCount].tc = (rawLabel >> 9) & 0x7;
            labels[labelCount].isLast = (((rawLabel >> 8) & 0x1) == 0x1);
            labels[labelCount].ttl = (rawLabel & 0xFF);
            labelCount++;

            if(labels[labelCount].isLast)
            {
                if(pIPPacket != NULL)
                {
                    *pIPPacket = &pEthPayload[offset];
                }
                if(pIPPacketLen != NULL)
                {
                    *pIPPacketLen = ethPayloadLen - offset;
                }
                return STATUS_OK;
            }
            else if(labelCount >= MPLS_STACK_MAX_LABELS)
            {
                break;
            }
        }
    }
    return STATUS_ERROR;
}


uint32_t MPLSParser::Build(uint8_t * const pEthPayload, uint32_t ethPacketMaxLen, 
        uint8_t * const pIPPacket, uint32_t ipPacketLen)
{
    uint32_t offset = 0;

    for(int i = 0; i < labelCount; i++)
    {
        uint32_t rawLabel = 
            (labels[i].label << 12) |
            (labels[i].tc << 9) |
            (labels[i].isLast << 8) |
            labels[i].ttl;
        
        UNPACK_U32_ARR(pEthPayload, offset, rawLabel);
        offset += 4;
    }

    memcpy(&pEthPayload[offset], pIPPacket, ipPacketLen);
    offset += ipPacketLen;

    return offset;
}



std::string MPLSParser::ToString(void)
{
    std::stringstream ss;

    ss << "MPLS Header:" << std::endl;

    for(int i = 0; i < labelCount; i++)
    {
        ss << std::hex << 
        "Label: " << labels[i].label << 
        " TC: " << labels[i].tc <<
        " S: " << labels[i].isLast <<
        " TTL: " << std::dec << labels[i].ttl << 
        std::endl;
    }    

    return ss.str();
}