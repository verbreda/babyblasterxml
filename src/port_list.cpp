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

#include "port_list.h"
#include "port.h"
#include <cstring>
#include <net/if.h>
#include <pcap.h>
#include <stdio.h>
#include <stdlib.h>

PortList::PortList()
{
    m_selectedIdx = 0;
}

void PortList::CloseAll()
{
    for (auto it = begin(); it != end(); it++)
    {
        (*it)->PortClose();
    }
}

void PortList::QueryInterfaces()
{
    for (auto it = begin(); it != end(); it++)
    {
        (*it)->PortClose();
        delete *it;
    }
    clear();

    m_selectedIdx = 0;

    char pcap_errbuf[PCAP_ERRBUF_SIZE];
    pcap_errbuf[0] = '\0';

    pcap_if_t *alldevsp; /* list of interfaces */

    if (pcap_findalldevs(&alldevsp, pcap_errbuf) < 0)
    {
        fprintf(stderr, "%s", pcap_errbuf);
        exit(1);
    }

    uint32_t id = 0;
    for (pcap_if_t *pDev = alldevsp; pDev != NULL; pDev = pDev->next)
    {
        struct pcap_addr *pcapaddr = pDev->addresses;

        MACAddress mac;
        IPv4Address ip;

        if (STATUS_OK != GetMacAddress(pDev->name, mac))
        {
            // printf("MAC address for device %s not found\r\n",
            // pEntry->ifName); continue;
        }

        while (pcapaddr != NULL)
        {
            if (pcapaddr->addr->sa_family == AF_PACKET)
            {
                // TODO? sockaddr *ifsaddr = (sockaddr*) pcapaddr->addr;
            }
            if (pcapaddr->addr->sa_family == AF_INET)
            {
                sockaddr_in *ipsaddr = (sockaddr_in *)pcapaddr->addr;
                ip.FromUint32(htonl(ipsaddr->sin_addr.s_addr));
                break;
            }
            else if (pcapaddr->addr->sa_family == AF_INET6)
            {
                // TODO sockaddr_in6 *ip6saddr = (sockaddr_in6 *)pcapaddr->addr;
            }
            pcapaddr = pcapaddr->next;
        }

        PortPCAP *pEntry = new PortPCAP(id, pDev->name, mac, ip);

        push_back(pEntry);
        id++;
    }

    pcap_freealldevs(alldevsp);
}

PortList::~PortList()
{
    for (auto it = begin(); it != end(); it++)
    {
        (*it)->PortClose();
        delete *it;
    }
    clear();
}

void PortList::SetRxCallback(fPCAPRecvCallback rxCallback, void *pRef)
{
    for (auto it = begin(); it != end(); it++)
    {
        (*it)->SetRxCallback(rxCallback, pRef);
    }
}

void PortList::SetTxCallback(fPCAPTransmitCallback txCallback, void *pRef)
{
    for (auto it = begin(); it != end(); it++)
    {
        (*it)->SetTxCallback(txCallback, pRef);
    }
}


uint32_t PortList::SelectedIdx()
{
    return m_selectedIdx;
}

void PortList::SetSelectedIdx(uint32_t selectedIdx)
{
    if (selectedIdx < size())
    {
        m_selectedIdx = selectedIdx;
    }
}

void PortList::LockPortList()
{
    m_mutex.lock();
}

void PortList::UnlockPortList()
{
    m_mutex.unlock();
}

void PortList::Home()
{
    m_selectedIdx = 0;
}

void PortList::End()
{
    m_selectedIdx = size() - 1;
}

void PortList::LineUp()
{
    m_selectedIdx = (m_selectedIdx > 0) ? m_selectedIdx - 1 : 0;
}

void PortList::LineDown()
{
    m_selectedIdx =
        (m_selectedIdx + 1 < size()) ? m_selectedIdx + 1 : size() - 1;
}

bool PortList::IsMACMe(const MACAddress &mac) const
{
    for (auto it = begin(); it != end(); it++)
    {
        if ((*it)->macAddress == mac)
        {
            return true;
        }
    }
    return false;
}

bool PortList::IsIPv4Me(const IPv4Address &ip) const
{
    for (auto it = begin(); it != end(); it++)
    {
        if ((*it)->ipAddress == ip)
        {
            return true;
        }
    }
    return false;
}

uint32_t PortList::CapturingCount()
{
    uint32_t cnt = 0;
    for (auto it = begin(); it != end(); it++)
    {
        if ((*it)->isActive)
        {
            cnt++;
        }
    }
    return cnt;
}

uint32_t PortList::TransmittingCount()
{
    uint32_t cnt = 0;
    for (auto it = begin(); it != end(); it++)
    {
        if ((*it)->isTxActive)
        {
            cnt++;
        }
    }
    return cnt;
}