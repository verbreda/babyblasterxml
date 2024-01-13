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

#include "udp_parser.h"
#include <cstdio>
#include <cstring>
#include <sstream>

Status_t UDPParser::Parse(const uint8_t *const pIPPayload, uint32_t ipPayloadLen,
    const uint8_t **pUDPPayload, uint32_t *pUDPPayloadLen)
{
    Clear();
    if(ipPayloadLen >= 8)
    {
        srcPort = PACK_U16_ARR(pIPPayload, 0);
        dstPort = PACK_U16_ARR(pIPPayload, 2);
        length = PACK_U16_ARR(pIPPayload, 4);
        checksum = PACK_U16_ARR(pIPPayload, 6);
        if(pUDPPayload != NULL)
        {
            *pUDPPayload = &pIPPayload[8];
        }
        if(pUDPPayloadLen != NULL)
        {
            *pUDPPayloadLen = ipPayloadLen - 8;
        }
        isValid = true;
        return STATUS_OK;
    }
    else
    {
        return STATUS_ERROR;
    }
}

uint32_t UDPParser::Build(const uint8_t *const pUDPPayload, uint32_t udpPayloadLen, uint8_t * pIPPayload)
{
    length = (uint16_t)udpPayloadLen + 8;

    pIPPayload[0] = UNPACK_U16(srcPort, 0);
    pIPPayload[1] = UNPACK_U16(srcPort, 1);
    pIPPayload[2] = UNPACK_U16(dstPort, 0);
    pIPPayload[3] = UNPACK_U16(dstPort, 1);
    pIPPayload[4] = UNPACK_U16(length, 0);
    pIPPayload[5] = UNPACK_U16(length, 1);
    pIPPayload[6] = 0;
    pIPPayload[7] = 0;
    memcpy(&pIPPayload[8], pUDPPayload, udpPayloadLen);
    return length;
}

void UDPPortToStr(uint16_t portNo, char * portName)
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
        case 465:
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
        case 319:
        case 320:
        strcpy(portName, "PTP");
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
        case 1534:
        strcpy(portName, "Eclipse");
        break;
        case 1900:
        strcpy(portName, "SSDP");
        break;
        case 5353:
        strcpy(portName, "mDNS");
        break;

        default:
        sprintf(portName, "%u", portNo);
        break;
    };
}


std::string UDPParser::ToString(void)
{
    std::stringstream ss;

    ss << "UDP Header:" << std::endl;
    ss << "\tSrc port: " << std::dec << srcPort << std::endl;
    ss << "\tDst port: " << std::dec << dstPort << std::endl;
    ss << "\tLength:   " << std::dec << length << std::endl;
    ss << "\tChecksum: 0x" << std::hex << checksum << std::endl;

    return ss.str();
}