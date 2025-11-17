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

#include "pkt_parser.h"
#include <cstdio>

Status_t PktParser::ParseIPv4(const uint8_t * const pIPPkt, uint32_t ipPktLen)

{
    if(STATUS_OK == ipHdr.Parse(pIPPkt, ipPktLen, 
        &this->pPayload, &this->payloadLen))
    {
        if(this->ipHdr.protocol == IP_PROTOCOL_UDP)
        {
            if(STATUS_OK == udpHdr.Parse(pPayload, payloadLen, 
                &this->pPayload, &this->payloadLen))
            {
                if((udpHdr.dstPort == 319)||(udpHdr.dstPort == 320))
                {
                    return ptpHdr.Parse(pPayload, payloadLen);
                }
                else
                {
                    return STATUS_OK;
                }
            }
            else
            {
                return STATUS_ERROR;
            }
        }
        else if(this->ipHdr.protocol == IP_PROTOCOL_TCP)
        {
            return tcpHdr.Parse(pPayload, payloadLen, 
                &this->pPayload, &this->payloadLen);
        }
        else if(this->ipHdr.protocol == IP_PROTOCOL_IGMP)
        {
            return igmpHdr.Parse(pPayload, payloadLen);
        }
        else
        {
            return STATUS_OK;
        }
    }
    else
    {
        return STATUS_ERROR;
    }
}


Status_t PktParser::Parse(uint8_t * pPkt, uint32_t pktLen)
{
    Clear();
    
    this->pktLenB = pktLen;

    int copyLen = MIN(pktLen, ETH_MAX_PKT_LEN_B);

    memcpy(this->lastPacket, pPkt, copyLen);

    if(ethHdr.Parse(pPkt, pktLen, &this->pPayload, &this->payloadLen) == STATUS_OK)
    {
        if(this->ethHdr.ethType == ETH_TYPE_IPV4)
        {
            return ParseIPv4(this->pPayload, this->payloadLen);
        }
        else if(this->ethHdr.ethType == ETH_TYPE_IPV6)
        {
            if(STATUS_OK == ipv6Hdr.Parse(this->pPayload, this->payloadLen, 
                &this->pPayload, &this->payloadLen))
            {            
                if(this->ipHdr.protocol == IP_PROTOCOL_UDP) 
                {
                    return udpHdr.Parse(this->pPayload, this->payloadLen, 
                        &this->pPayload, &this->payloadLen);
                }
                else if(this->ipHdr.protocol == IP_PROTOCOL_TCP)
                {
                    return tcpHdr.Parse(this->pPayload, this->payloadLen, 
                        &this->pPayload, &this->payloadLen);
                }
                else
                {
                    return STATUS_OK;
                }
            }
            else
            {
                return STATUS_ERROR;
            }
        }
        else if(this->ethHdr.ethType == ETH_TYPE_ARP)
        {
            return arpHdr.Parse(this->pPayload, this->payloadLen);
        }
        else if(this->ethHdr.ethType == ETH_TYPE_PTP)
        {
            return ptpHdr.Parse(this->pPayload, this->payloadLen);
        }
        else if((this->ethHdr.ethType == ETH_TYPE_MPLS_UCAST) ||
            (this->ethHdr.ethType == ETH_TYPE_MPLS_UCAST))
        {
            if(STATUS_OK == mplsHdr.Parse(this->pPayload, this->payloadLen, 
                &this->pPayload, &this->payloadLen))
            {
                return ParseIPv4(this->pPayload, this->payloadLen);
            }
            else
            {
                return STATUS_ERROR;
            }
        }

        return STATUS_OK;
    }
    else
    {
        return STATUS_ERROR;
    }
}

uint32_t PktParser::Build(uint8_t *pPktBuffer, uint8_t * pPayload)
{
    if((udpHdr.isValid) && (ipHdr.isValid) && ethHdr.isValid)
    {
        uint8_t ethPayload[ETH_MAX_PKT_LEN_B];
        uint8_t ipPayload[ETH_MAX_PKT_LEN_B];
        
        uint32_t ipPayloadLen = udpHdr.Build(pPayload, payloadLen, ipPayload);
        uint32_t ethPayloadLen = ipHdr.Build(ethPayload, ETH_MAX_PKT_LEN_B, ipPayload, ipPayloadLen);
        uint32_t ethPktLen = ethHdr.Build(pPktBuffer, ETH_MAX_PKT_LEN_B, ethPayload, ethPayloadLen);
        return ethPktLen;
    }
    else if(ethHdr.isValid)
    {
        uint32_t ethPktLen = ethHdr.Build(pPktBuffer, ETH_MAX_PKT_LEN_B, pPayload, payloadLen);
        this->pktLenB = ethPktLen;
        this->payloadLen = payloadLen;
        return ethPktLen;
    }
    else
    {
        return 0;
    }
}

std::string PktParser::ToString(void)
{
    std::string str = "";
    if(ethHdr.isValid)
    {
        str += ethHdr.ToString();
    }
    if(ipHdr.isValid)
    {
        str += ipHdr.ToString();
    }
    if(ipv6Hdr.isValid)
    {
        str += ipv6Hdr.ToString();
    }
    if(tcpHdr.isValid)
    {
        str += tcpHdr.ToString();
    }
    if(udpHdr.isValid)
    {
        str += udpHdr.ToString();
    }
    if(arpHdr.isValid)
    {
        str += arpHdr.ToString();
    }
    if(igmpHdr.isValid)
    {
        str += igmpHdr.ToString();
    }
    if(ptpHdr.isValid)
    {
        str += ptpHdr.ToString();
    }


    return str;
}



uint32_t StrNewlineCount(std::string str)
{
    std::string::difference_type n = std::count(str.begin(), str.end(), '\n');
    return (uint32_t)n;
}