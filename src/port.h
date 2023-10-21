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
#include "mac_address.h"

class PortPCAP
{
    char m_ifName[IFNAMSIZ];
    pcap_t* m_pcap;
    char m_pcap_errbuf[PCAP_ERRBUF_SIZE];
    IPv4Address m_myIp;
    MACAddress m_myMac;

    public:
    PortPCAP();
    Status_t PortInit(const char *ifName);
    Status_t PortClose();
    uint32_t PortRecvRawPacket(uint8_t *pBuffer);
    MACAddress GetMACAddress()
    {
        return m_myMac;
    }
    IPv4Address GetIPv4Address()
    {
        return m_myIp;
    }

};

Status_t GetMacAddress(const char * ifName, MACAddress &mac);


#endif