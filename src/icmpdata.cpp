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

#include "icmpdata.h"
#include "ipv4_address.h"
#include <vector>
#include <mutex>
#include "icmp_parser.h"


ICMPData::ICMPData()
{
    m_selectedIdx = 0;
}

void ICMPData::Lock()
{
    m_mutex.lock();
}

void ICMPData::Unlock()
{
    m_mutex.unlock();
}

void ICMPData::AddMessage(ICMPParser icmpData)
{
    m_mutex.lock();
    if(icmpData.type == ICMP_TYPE_ECHO_REQ)
    {
        for(auto it = begin(); it != end(); it++) 
        {
            //TODO
            m_mutex.unlock();
            return;
            
        }

        //Not found -- add new entry
        ICMPEntry entry;
        
        entry.responseValid = false;
        entry.responseCount = 0;
        entry.requestCount = 1;
        push_back(entry);
    }
    else if(icmpData.type == ICMP_TYPE_ECHO_REPLY)
    {
        for(auto it = begin(); it != end(); it++) 
        {
            //TODO
            m_mutex.unlock();
            return;
        }

        //Not found -- add new entry
        ICMPEntry entry;
        
        //TODO
        entry.responseValid = true;
        entry.requestCount = 0;
        entry.responseCount = 1;
        push_back(entry);
    }
    m_mutex.unlock();
}
