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

#include "arpdata.h"
#include "mac_address.h"
#include "ipv4_address.h"
#include <vector>
#include <mutex>
#include "arp_parser.h"


ARPData::ARPData()
{
    m_selectedIdx = 0;
}

void ARPData::Lock()
{
    m_mutex.lock();
}

void ARPData::Unlock()
{
    m_mutex.unlock();
}

void ARPData::AddMessage(ARPParser arpData)
{
    m_mutex.lock();
    if(arpData.oper == ARP_OPER_REQUEST)
    {
        for(auto it = begin(); it != end(); it++) 
        {
            if(it->requestedIP == arpData.tpa)
            {
                it->lastRequestTimeUS = getTimeUS();
                it->requestCount++;
                m_mutex.unlock();
                return;
            }
        }

        //Not found -- add new entry
        ARPEntry entry;
        
        entry.requestedIP = arpData.tpa;
        entry.responseValid = false;
        entry.responseCount = 0;
        entry.requesterMAC = arpData.sha;
        entry.requesterIP = arpData.spa;
        entry.requestCount = 1;
        entry.lastRequestTimeUS = getTimeUS();
        entry.lastResponseTimeUS = 0;
        push_back(entry);
    }
    else if(arpData.oper == ARP_OPER_REPLY)
    {
        for(auto it = begin(); it != end(); it++) 
        {
            if(it->requestedIP == arpData.spa)
            {
                it->responseMAC = arpData.sha;
                it->lastResponseTimeUS = getTimeUS();

                if(!it->responseValid)
                {
                    it->responseCount = 1;
                    it->responseValid = true;
                }
                else
                {
                    it->responseCount++;
                }
                m_mutex.unlock();
                return;
            }
        }

        //Not found -- add new entry
        ARPEntry entry;
        entry.requestedIP = arpData.spa;
        entry.responseMAC = arpData.sha;

        entry.requesterMAC = arpData.tha;
        entry.requesterIP = arpData.tpa;
        
        entry.responseValid = true;
        entry.requestCount = 0;
        entry.responseCount = 1;
        entry.lastRequestTimeUS = 0;
        entry.lastResponseTimeUS = getTimeUS();
        push_back(entry);
    }
    m_mutex.unlock();
}
