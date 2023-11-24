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

#include "common.h"
#include "loglist.h"
#include <list>
#include "streamitem.h"
#include <cstring>

LogList::LogList()
{
    m_nextIdx = 0;

    for(uint32_t i = 0; i < LOG_MAX_COUNT; i++)
    {
       // m_list[i] = NULL;
    }
}


LogList::~LogList()
{
    for(uint32_t i = 0; i < LOG_MAX_COUNT; i++)
    {
        // if(m_list[i] != NULL)
        // {
        //     delete m_list[i];
        // }
    }
}

void LogList::Clear()
{
    m_count = 0;
    m_nextIdx = 0;
}

void LogList::Add(const PktParser &pktParser, struct timeval ts)
{
    m_list[m_nextIdx].pkt = pktParser;
    m_list[m_nextIdx].pktNo = m_count;
    m_list[m_nextIdx].ts = ts;
    m_nextIdx = (m_nextIdx + 1) % LOG_MAX_COUNT;
    
    m_count++;
}

// struct LogEntry * LogList::GetByPktNo(uint32_t pktNo)
// {
//     for(uint32_t i = 0; i < LOG_MAX_COUNT; i++)
//     {
        
//     }
// }


struct LogEntry * LogList::GetItemFromTail(uint32_t idx)
{
    if((idx >= m_count) || (idx >= LOG_MAX_COUNT))
    {
        return NULL;
    }

    uint32_t retIdx = (m_nextIdx == 0)? LOG_MAX_COUNT-1 : m_nextIdx-1;;

    while(idx > 0)
    {
        retIdx = (retIdx == 0)? LOG_MAX_COUNT-1 : retIdx-1;
        idx--;
    }

    return &m_list[retIdx];
}
