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

#include "igmpdata.h"
#include "mac_address.h"
#include "ipv4_address.h"
#include <vector>
#include <mutex>
#include "arp_parser.h"


IGMPData::IGMPData()
{
    m_selectedIdx = 0;
}

void IGMPData::Lock()
{
    m_mutex.lock();
}

void IGMPData::Unlock()
{
    m_mutex.unlock();
}

void IGMPData::AddMessage(IPv4Address srcIP, IPv4Address dstIP, IGMPParser igmpData)
{
    m_mutex.lock();

    IGMPEntry newEntry;
    newEntry.srcIP = srcIP;
    newEntry.dstIP = dstIP;
    newEntry.type = igmpData.type;
    newEntry.count = 1;
    if(newEntry.type == IGMP_TYPE_V3_REPORT)
    {
        newEntry.groupIP = igmpData.v3Report.groupRecords[0].mcastAddr;
    }
    else
    {
        newEntry.groupIP = igmpData.groupAddress;
    }

    for(auto it = begin(); it != end(); it++) 
    {
        if(it->IsEqual(newEntry))
        {
            //found entry

            it->count++;
            it->lastTimeUS = newEntry.lastTimeUS;
            m_mutex.unlock();
            return;
        }
    }

    //Not found -- add new entry
    
    push_back(newEntry);
    m_mutex.unlock();
}
