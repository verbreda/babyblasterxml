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
#include <thread>

#define DEFAULT_DST_MAC "0a:0b:0c:0d:0e:01"
#define DEFAULT_PAYLOAD_LEN 108

PortPCAP::PortPCAP(const char * _name, MACAddress _mac, IPv4Address _ip, fPCAPRecvCallback rxCallback) :
    macAddress(_mac), ipAddress(_ip), m_rxCallback(rxCallback)
{
    strcpy(ifName, _name);
    m_pcap = NULL;


    m_txPacket.Clear();
    m_txPacket.ethHdr.dstMac.FromString(DEFAULT_DST_MAC);
    m_txPacket.ethHdr.srcMac = macAddress;
    m_txPacket.ethHdr.ethType = ETH_TYPE_IPV4;
    m_txPacket.ethHdr.vid = 1;
    m_txPacket.ethHdr.pcp = 7;
    m_txPacket.ethHdr.isTagged = true;
    m_txPacket.ethHdr.isValid = true;
    m_txPacket.ipHdr.srcAddress = ipAddress;
    m_txPacket.ipHdr.dstAddress.FromString("239.0.0.1");
    m_txPacket.ipHdr.isValid = true;
    m_txPacket.udpHdr.srcPort = 1234;
    m_txPacket.udpHdr.dstPort = 1234;
    m_txPacket.udpHdr.isValid = true;
    m_txPacket.pktLenB = 128;
    txPeriodUS = 1000000;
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
    StopCapture();
    StopTransmit();
    m_mutex.lock();
    if(m_pcap != NULL)
    {
        pcap_close(m_pcap);
        m_pcap = NULL;
    }
    isActive = false;
    m_mutex.unlock();
    return STATUS_OK;
}

Status_t PortPCAP::PortOpen()
{
    m_mutex.lock();
    m_pcap_errbuf[0] = 0;
    m_pcap = pcap_open_live(ifName, 66000, 1, 1, m_pcap_errbuf);
    if (m_pcap_errbuf[0] != '\0')
    {
        fprintf(stderr, "%s", m_pcap_errbuf);
        m_mutex.unlock();
        return STATUS_ERROR;
    }
    if (!m_pcap)
    {
        printf("Failed to init pcap device %s\r\n", ifName);
        m_mutex.unlock();
        return STATUS_ERROR;
    }

    //pcap_set_immediate_mode(pcap, 1);
    pcap_setnonblock(m_pcap, 1, m_pcap_errbuf);
    pcap_set_promisc(m_pcap, 1);

    m_mutex.unlock();

    StartCapture();

    return STATUS_OK;
}

void PortPCAP::captureThread()
{
    uint8_t pPacket[ETH_MAX_PKT_LEN_B];
    while(isActive)
    {
        uint32_t packetLen = PortRecvRawPacket(pPacket);
                
        if(packetLen > 0)
        {
            if(m_rxCallback != NULL)
            {
                m_rxCallback(this, pPacket, packetLen);
            }
        }
        else
        {
            usleep(12);
        }
        
    }
}

void PortPCAP::transmitThread()
{
    static uint32_t seqNo = 0;
    
    uint8_t pPacket[ETH_MAX_PKT_LEN_B];
   
    while(isTxActive)
    {
        UNPACK_U32_ARR(m_payload, 0, seqNo);
        for(uint32_t i=4; i< ETH_MAX_PKT_LEN_B; i++)
        {
            m_payload[i] = (uint8_t)(seqNo+i)%255;
        }

        uint32_t pktLen = m_txPacket.Build(pPacket, m_payload, m_txPacket.pktLenB);

        pcap_inject(m_pcap, pPacket, pktLen);
        usleep(txPeriodUS);
        seqNo ++;
    }
}

void PortPCAP::StartCapture()
{
    isActive = true;
    m_captureThreadRef = std::thread (&PortPCAP::captureThread, this);
}

void PortPCAP::StopCapture()
{
    isActive = false;
    if (m_captureThreadRef.joinable())
    {
        m_captureThreadRef.join();
    }
}

uint32_t PortPCAP::PortRecvRawPacket(uint8_t *pBuffer)
{
    struct pcap_pkthdr header; /* The header that pcap gives us */
    const uint8_t *pBuf;       /* The actual packet */

    uint32_t ret = 0;

    m_mutex.lock();

    if(m_pcap != NULL)
    {
        /* Grab a packet */
        pBuf = pcap_next(m_pcap, &header);

        if ((header.len > 0) && (header.len <= 66000) && (pBuf != NULL))
        {
            int maxToCopy = MIN(header.len, ETH_MAX_PKT_LEN_B);
            memcpy(pBuffer, pBuf, maxToCopy);
            ret = (uint32_t)header.len;
        }
    }
    m_mutex.unlock();

    return ret;
}


void PortPCAP::StartTransmit()
{
    isTxActive = true;
    m_transmitThreadRef = std::thread (&PortPCAP::transmitThread, this);
}

void PortPCAP::StopTransmit()
{
    isTxActive = false;
    if (m_transmitThreadRef.joinable())
    {
        m_transmitThreadRef.join();
    }
}