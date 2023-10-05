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

#include "port.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netinet/ip.h>
#include <linux/if_ether.h>
#include <arpa/inet.h>
#include <linux/if_packet.h>
#include <sys/ioctl.h>
#include <sys/socket.h>
#include <net/if.h>
#include <netinet/ether.h>
#include <linux/if.h>
#include <fcntl.h>
#include <unistd.h>
#include <pcap.h>

Status_t PortInit(PortHandle_t *pHandle, const char *ifName)
{
    // int packetSize;
    strncpy(pHandle->ifName, ifName, IFNAMSIZ);

    pHandle->pcap_errbuf[0] = '\0';
    pHandle->pcap = pcap_open_live(pHandle->ifName, 66000, 1, 10, pHandle->pcap_errbuf);
    if (pHandle->pcap_errbuf[0] != '\0')
    {
        fprintf(stderr, "%s", pHandle->pcap_errbuf);
        return STATUS_ERROR;
    }
    if (!pHandle->pcap)
    {
        printf("Failed to init pcap device %s\r\n", pHandle->ifName);
        return STATUS_ERROR;
    }

    //pcap_setnonblock(pHandle->pcap, 1, pHandle->pcap_errbuf);
    pcap_set_promisc(pHandle->pcap, 1);

    return STATUS_OK;
}

uint32_t PortRecvRawPacket(PortHandle_t *pHandle, uint8_t *pBuffer)
{
    struct pcap_pkthdr header; /* The header that pcap gives us */
    const uint8_t *pBuf;       /* The actual packet */

    /* Grab a packet */
    pBuf = pcap_next(pHandle->pcap, &header);

    if ((header.len > 0) && (header.len <= 66000) && (pBuf != NULL))
    {
        memcpy(pBuffer, pBuf, header.len);
        return (uint32_t)header.len;
    }
    return 0;
}
