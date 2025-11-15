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

#include "icmp_parser.h"
#include <cstdio>
#include <cstring>
#include <sstream>

Status_t ICMPParser::Parse(const uint8_t *const pIPPayload, uint32_t ipPayloadLen,
    const uint8_t **pICMPPayload, uint32_t *pICMPPayloadLen)
{
    Clear();
    if(ipPayloadLen >= 32)
    {
        uint32_t offset = 0;
        type = pIPPayload[offset++];
        code = pIPPayload[offset++];
        checksum = PACK_U16_ARR(pIPPayload, offset);
        offset += 2;
        variable = PACK_U32_ARR(pIPPayload, offset);
        offset += 4;

        uint32_t dataLen = ipPayloadLen - offset;

        memcpy(data, &pIPPayload[offset], dataLen);

        if(pICMPPayload != NULL)
        {
            *pICMPPayload = &pIPPayload[offset];
        }
        if(pICMPPayloadLen != NULL)
        {
            *pICMPPayloadLen = dataLen;
        }
        isValid = true;
        return STATUS_OK;
    }
    else
    {
        return STATUS_ERROR;
    }
}

uint32_t ICMPParser::Build(const uint8_t *const pICMPPayload, uint32_t icmpPayloadLen, uint8_t * pIPPayload)
{
    uint32_t offset = 0;
    pIPPayload[offset++] = type;
    pIPPayload[offset++] = code;
    
    //TODO: calculate checksum

    UNPACK_U16_ARR(pIPPayload, offset, checksum);
    offset += 2;
    UNPACK_U32_ARR(pIPPayload, offset, variable);
    offset += 4;

    //Ignores the data variable that may have already been parsed in this object

    memcpy(&pIPPayload[offset], pICMPPayload, icmpPayloadLen);
    offset += icmpPayloadLen;

    return offset;
}


std::string ICMPParser::ToString(void)
{
    std::stringstream ss;

    ss << "ICMP Header:" << std::endl;
    ss << "\tType: " << std::dec << ICMPTypeToStr(type) << "(" << type << ")" << std::endl;
    ss << "\tCode: " << std::dec << ICMPCodeToStr(type, code) << "(" << code << ")" << std::endl;
    ss << "\tChecksum: 0x" << std::hex << checksum << std::endl;
    ss << "\tOther header data: 0x" << std::hex << variable << std::endl;

    //TODO: show data in hex
  

    return ss.str();
}


std::string ICMPTypeToStr(uint8_t type)
{
    switch(type)
    {
        case ICMP_TYPE_ECHO_REPLY      :
            return "Echo Reply";
        break;
        case ICMP_TYPE_DST_UNREACH     :
            return "Dst Unreachable";
        break;
        case ICMP_TYPE_SRC_QUENCH      :
            return "Src Quench";
        break;
        case ICMP_TYPE_REDIRECT        :
            return "Redirect";
        break;
        case ICMP_TYPE_ECHO_REQ        :
            return "Echo Request";
        break;
        case ICMP_TYPE_ROUTER_ADVERT   :
            return "Router Advertise";
        break;
        case ICMP_TYPE_ROUTER_SOLICIT  :
            return "Router Solicit";
        break;
        case ICMP_TYPE_TIME_EXCEEDED   :
            return "Time Exceeded";
        break;
        case ICMP_TYPE_BAD_IP_HDR      :
            return "Bad IP Header";
        break;
        case ICMP_TYPE_TIMESTAMP       :
            return "Timestamp";
        break;
        case ICMP_TYPE_TIMESTAMP_REPLY :
            return "Timestamp Reply";
        break;
        case ICMP_TYPE_EXT_ECHO_REQUEST:
            return "Extended Echo Request";
        break;
        case ICMP_TYPE_EXT_ECHO_REPLY  :
            return "Extended Echo Reply";
        break;

        default:
            return "UNKNOWN";
        break;
    };
    return "UNKNOWN";
}

std::string ICMPCodeToStr(uint8_t type, uint8_t code)
{
    return "NOT YET IMPLEMENTED";
}