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
#include "eth_parser.h"

Status_t GetMyMacAddress(const char * ifName, uint8_t *pMyMacAddress)
{
    struct ifreq ifr;
    size_t if_name_len=strlen(ifName);
    if (if_name_len<sizeof(ifr.ifr_name)) 
    {
        memcpy(ifr.ifr_name,ifName,if_name_len);
        ifr.ifr_name[if_name_len]=0;

        int fd=socket(AF_UNIX,SOCK_DGRAM,0);
        if (fd==-1) 
        {
            return STATUS_ERROR;
        }
        else if (ioctl(fd,SIOCGIFHWADDR,&ifr)==-1) 
        {
            close(fd);
            return STATUS_ERROR;
        }
        else if (ifr.ifr_hwaddr.sa_family!=ARPHRD_ETHER) 
        {
            close(fd);
            return STATUS_ERROR;
        }
        else
        {
            const unsigned char* mac=(unsigned char*)ifr.ifr_hwaddr.sa_data;
            memcpy(pMyMacAddress, mac, 6);
            return STATUS_OK;
        }
    }
    else 
    {
        return STATUS_ERROR;
    }
}


Status_t PortClose(PortHandle_t *pHandle)
{
    pcap_close(pHandle->pcap);
    return STATUS_OK;
}

Status_t PortInit(PortHandle_t *pHandle, const char *ifName)
{
    uint8_t tmp[6];
    if(STATUS_OK != GetMyMacAddress(ifName, tmp))
    {
        return STATUS_ERROR;
    }

    pHandle->myMac.FromByteArray(tmp);

    printf("My MAC is " MAC_FORMAT "\r\n", MAC_VARS(tmp));

    // int packetSize;
    strncpy(pHandle->ifName, ifName, IFNAMSIZ);

    pHandle->pcap_errbuf[0] = '\0';

    //Try to get my ip and netmask if set
    pcap_lookupnet(ifName, &pHandle->myIp,
        &pHandle->myNetMask, pHandle->pcap_errbuf);

    pHandle->pcap = pcap_open_live(pHandle->ifName, 66000, 1, 1, pHandle->pcap_errbuf);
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

    //pcap_set_immediate_mode(pHandle->pcap, 1);
    pcap_setnonblock(pHandle->pcap, 1, pHandle->pcap_errbuf);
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
        int maxToCopy = MIN(header.len, ETH_MAX_PKT_LEN_B);
        memcpy(pBuffer, pBuf, maxToCopy);
        return (uint32_t)header.len;
    }
    return 0;
}
