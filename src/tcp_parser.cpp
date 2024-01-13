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

#include "tcp_parser.h"
#include <stdio.h>
#include <string.h>
#include <sstream>
#include "checksum16.h"

#define TCP_HDR_CHECKSUM_OFFSET 16


TCPParser::TCPParser()
{
    Clear();
}

void TCPParser::Clear(void)
{
    dataOffset = 0;
    NS = false;
    checksum = 0;
    memset(options, 0, sizeof(TCPHdrOption_t) * TCP_MAX_OPTION_COUNT);
    srcPort = 0;
    dstPort = 0;
    isValid = false;
    urgentPtr = 0;
    optionCount = 0;
}


bool TCPParser::IsEqual(const TCPParser &pOther)
{
    if( (isValid == pOther.isValid) &&
        ((srcPort >= 49152) || (pOther.srcPort >= 49152) || (srcPort == pOther.srcPort)) &&
        ((dstPort >= 49152) ||(pOther.dstPort >= 49152) || (dstPort == pOther.dstPort)) )
    {
        return true;
    }
    else
    {
        return false;
    }
}

Status_t TCPParser::Parse(const uint8_t * const pIPPayload, uint32_t ipPayloadLenBytes, 
    const uint8_t **pSegPayload, uint32_t *pSegPayloadLen)
{
    Clear();

    if((pIPPayload != NULL) && (ipPayloadLenBytes >= TCP_HDR_MIN_LEN_B))
    {
        srcPort = PACK_U16(pIPPayload[0], pIPPayload[1]);
        dstPort = PACK_U16(pIPPayload[2], pIPPayload[3]);
        seg.seq = PACK_U32(pIPPayload[4], pIPPayload[5], pIPPayload[6], pIPPayload[7]);
        seg.ack = PACK_U32(pIPPayload[8], pIPPayload[9], pIPPayload[10], pIPPayload[11]);
        dataOffset = pIPPayload[12]>>4;
        NS = UNPACK_U8(pIPPayload[12], 0);
        seg.ctl = pIPPayload[13];
        
        seg.wnd = PACK_U16(pIPPayload[14], pIPPayload[15]);
        checksum = PACK_U16(pIPPayload[16], pIPPayload[17]);
        urgentPtr = PACK_U16(pIPPayload[18], pIPPayload[19]);

        optionCount = 0;
        const uint8_t *pOption = &pIPPayload[20];
        const uint8_t *pOptionLast = pOption + ((dataOffset - 5)*4);

        seg.len = ipPayloadLenBytes - dataOffset*4;

        *pSegPayload = &pIPPayload[dataOffset*4];
        *pSegPayloadLen = seg.len;

        while(pOption != pOptionLast)
        {
            TCPHdrOptionKind_t kind = (TCPHdrOptionKind_t)*pOption;
            //uint8_t len = 0;
            
            switch(kind)
            {
                case TCP_HDR_OPTION_KIND_END_LIST:
                    return STATUS_OK;
                break;
                case TCP_HDR_OPTION_KIND_NOP:
                    //ignore
                    pOption++;
                break;
                case TCP_HDR_OPTION_KIND_MAX_SEG_SIZE:
                    options[optionCount].kind = kind;
                    pOption++;
                    options[optionCount].length = 2; //must be 4
                    pOption++;
                    options[optionCount].data[0] = *pOption;
                    pOption++;
                    options[optionCount].data[1] = *pOption;
                    pOption++;
                    optionCount++;
                break;
                case TCP_HDR_OPTION_KIND_WINDOW_SCALE:
                    options[optionCount].kind = kind;
                    pOption++;
                    options[optionCount].length = 1; //must be 3
                    options[optionCount].data[0] = *pOption;
                    pOption++;
                    optionCount++;
                break;
                case TCP_HDR_OPTION_KIND_SACK_PERMIT:
                    options[optionCount].kind = kind;
                    pOption++;
                    options[optionCount].length = *pOption; //must be 2
                    pOption++;
                    optionCount++;
                break;
                case TCP_HDR_OPTION_KIND_SACK:
                    options[optionCount].kind = kind;
                    pOption++;
                    options[optionCount].length = (*pOption); //must be 10, 18, 26, or 34 bits
                    pOption++;
                    memcpy(
                        options[optionCount].data, 
                        pOption, 
                        8);
                    pOption+=8;
                    optionCount++;
                break;
                case TCP_HDR_OPTION_KIND_TIMESTAMP:
                    options[optionCount].kind = kind;
                    pOption++;
                    options[optionCount].length = 8;
                    pOption++;
                    memcpy(
                        options[optionCount].data, 
                        pOption, 
                        8);
                    pOption+=8;
                    optionCount++;
                break;
                default: 
                    isValid = true;
                    return STATUS_OK;
                break;
            };
        }

        isValid = true;

        return STATUS_OK;
    }

    return STATUS_ERROR;
}



void TCPPortToStr(uint16_t portNo, char * portName)
{
    switch(portNo)
    {
        case 20:
        case 21:
        strcpy(portName, "FTP");
        break;
        case 22:
        strcpy(portName, "SSH");
        break;
        case 23:
        case 992:
        strcpy(portName, "TELNET");
        break;
        case 25:
        case 587:
        strcpy(portName, "SMTP");
        break;
        case 53:
        case 853:
        strcpy(portName, "DNS");
        break;
        case 69:
        strcpy(portName, "TFTP");
        break;
        case 80:
        strcpy(portName, "HTTP");
        break;
        case 115:
        strcpy(portName, "SFTP");
        break;
        case 123:
        strcpy(portName, "NTP");
        break;
        case 137:
        strcpy(portName, "NETBIOS");
        break;
        case 143:
        case 220:
        case 993:
        strcpy(portName, "IMAP");
        break;
        case 161:
        case 162:
        strcpy(portName, "IMAP");
        break;
        case 389:
        strcpy(portName, "LDAP");
        break;
        case 443:
        strcpy(portName, "HTTPS");
        break;
        case 530:
        strcpy(portName, "RPC");
        break;
        case 546:
        case 547:
        case 847:
        strcpy(portName, "DHCP");
        break;
        case 554:
        strcpy(portName, "RTSP");
        break;
        case 830:
        case 831:
        case 832:
        case 833:
        strcpy(portName, "NETCONF");
        break;
        case 1900:
        strcpy(portName, "SSDP");
        break;
        case 5353:
        strcpy(portName, "mDNS");
        break;
        case 8009:
        strcpy(portName, "AJP13");
        break;

        default:
        sprintf(portName, "%u", portNo);
        break;
    };
}

std::string TCPParser::ToString(void)
{
    std::stringstream ss;
    
    ss << "TCP Header:" << std::endl;
    ss << "\tSrc port: " << std::dec << srcPort << std::endl;
    ss << "\tDst port: " << std::dec << dstPort << std::endl;
    ss << "\tSeq no.:  " << std::dec << seg.seq << std::endl;
    ss << "\tAck no.:  " << std::dec << seg.ack << std::endl;
    ss << "\tData off: " << std::dec << unsigned(dataOffset) << std::endl;
    ss << "\tFlags:    0x" << std::hex << unsigned(seg.ctl) << std::endl;
    ss << "\tWin sz:   " << std::dec << seg.wnd << std::endl;
    ss << "\tChecksum: 0x" << std::hex << checksum << std::endl;
    ss << "\tUrg ptr:  " << std::dec << urgentPtr << std::endl;

    for(uint32_t o = 0; o < optionCount; o++)
    {
        ss << "\tOption kind: " << std::dec << options[o].kind << std::endl;
        ss << "\tOption length: " << std::dec << unsigned(options[o].length) << std::endl;
        ss << "\tOption data: ";
        for(uint32_t ol = 0; ol < options[o].length; ol++)
        {
            ss << "0x" << std::hex << unsigned(options[o].data[ol]) << " ";
        }
        ss << std::endl;
    }

    return ss.str();
}