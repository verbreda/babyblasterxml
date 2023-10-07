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

#ifndef PORT_H
#define PORT_H

#include "common.h"
#include <net/if.h>
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>

typedef Status_t (*PortRecvCallback_t)(const uint8_t*const pPacket, uint32_t packetLen);

typedef struct PortHandle_s
{
    char ifName[IFNAMSIZ];
    pcap_t* pcap;
    char pcap_errbuf[PCAP_ERRBUF_SIZE];
    uint8_t *pRxBuffer;
    uint32_t myIp;
    uint32_t myNetMask;
    uint8_t myMac[6];
} PortHandle_t;


Status_t PortInit(PortHandle_t *pHandle, const char *ifName);
Status_t PortClose(PortHandle_t *pHandle);
uint32_t PortRecvRawPacket(PortHandle_t *pHandle, uint8_t *pBuffer);

Status_t GetMyMacAddress(const char * ifName, uint8_t *pMyMacAddress);


#endif