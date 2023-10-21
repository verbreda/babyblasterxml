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

PortPCAP::PortPCAP()
{
    m_ifName[0] = 0;
    m_pcap = NULL;
}

Status_t GetMacAddress(const char * ifName, MACAddress &mac)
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
        else if((ifr.ifr_hwaddr.sa_family!=ARPHRD_ETHER) && (ifr.ifr_hwaddr.sa_family!=ARPHRD_LOOPBACK))
        {
            close(fd);
            return STATUS_ERROR;
        }
        else
        {
            const unsigned char* macStr=(unsigned char*)ifr.ifr_hwaddr.sa_data;

            mac.FromByteArray(macStr);
            return STATUS_OK;
        }
    }
    else 
    {
        return STATUS_ERROR;
    }
}


Status_t PortPCAP::PortClose()
{
    pcap_close(m_pcap);
    return STATUS_OK;
}

Status_t PortPCAP::PortInit(const char *ifName)
{
    char tmpStr[32];

    m_pcap_errbuf[0] = '\0';


    pcap_if_t *alldevsp;       /* list of interfaces */

    if (pcap_findalldevs (&alldevsp, m_pcap_errbuf) < 0)   
    {
        fprintf (stderr, "%s", m_pcap_errbuf);
        exit (1);
    }

    bool deviceFound = false;
    bool ipAddressFound = false;

    while((alldevsp != NULL) && (deviceFound == false))
    {
        if(strcmp(alldevsp->name, ifName) == 0)
        {
            deviceFound = true;
            struct pcap_addr * pcapaddr = alldevsp->addresses;
            while((pcapaddr != NULL)&&(ipAddressFound == false))
            {
                if(pcapaddr->addr->sa_family  == AF_PACKET)
                {
                    sockaddr *ifsaddr = (sockaddr*) pcapaddr->addr;
                }
                if(pcapaddr->addr->sa_family  == AF_INET)
                {
                    sockaddr_in *ipsaddr = (sockaddr_in *)pcapaddr->addr;
                    m_myIp.FromUint32(htonl(ipsaddr->sin_addr.s_addr));
                    m_myIp.ToString(tmpStr);
                    ipAddressFound = true;
                }
                else if(pcapaddr->addr->sa_family  == AF_INET6)
                {
                    sockaddr_in6 *ip6saddr = (sockaddr_in6 *)pcapaddr->addr;
                }
                pcapaddr = pcapaddr->next;
            }
        }

        alldevsp = alldevsp->next;
    }

    if(deviceFound == false)
    {
        printf("Device %s not found\r\n", ifName);
        return STATUS_ERROR;
    }
    strncpy(m_ifName, ifName, IFNAMSIZ);

    printf("My interface: %s\r\n", m_ifName);

    if(STATUS_OK != GetMacAddress(m_ifName, m_myMac))
    {
        printf("MAC address for device %s not found\r\n", m_ifName);
        return STATUS_ERROR;
    }

    m_myMac.ToString(tmpStr);
    printf("My MAC: %s\r\n", tmpStr);

    if(!ipAddressFound)
    {
        printf("WARNING: IPv4 address for device %s not found\r\n", m_ifName);
        //return STATUS_ERROR;
    }
    else
    {
        m_myIp.ToString(tmpStr);
        printf("My IPv4 address: %s\r\n", tmpStr);
    }

    m_pcap = pcap_open_live(m_ifName, 66000, 1, 1, m_pcap_errbuf);
    if (m_pcap_errbuf[0] != '\0')
    {
        fprintf(stderr, "%s", m_pcap_errbuf);
        return STATUS_ERROR;
    }
    if (!m_pcap)
    {
        printf("Failed to init pcap device %s\r\n", m_ifName);
        return STATUS_ERROR;
    }

    //pcap_set_immediate_mode(pcap, 1);
    pcap_setnonblock(m_pcap, 1, m_pcap_errbuf);
    pcap_set_promisc(m_pcap, 1);

    return STATUS_OK;
}

uint32_t PortPCAP::PortRecvRawPacket(uint8_t *pBuffer)
{
    struct pcap_pkthdr header; /* The header that pcap gives us */
    const uint8_t *pBuf;       /* The actual packet */

    /* Grab a packet */
    pBuf = pcap_next(m_pcap, &header);

    if ((header.len > 0) && (header.len <= 66000) && (pBuf != NULL))
    {
        int maxToCopy = MIN(header.len, ETH_MAX_PKT_LEN_B);
        memcpy(pBuffer, pBuf, maxToCopy);
        return (uint32_t)header.len;
    }
    return 0;
}
