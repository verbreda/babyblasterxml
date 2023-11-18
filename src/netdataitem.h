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

#ifndef NET_DATA_ITEM_H
#define NET_DATA_ITEM_H

#include "common.h"
#include "pkt_parser.h"
#include <mutex>
#include "pktstats.h"

enum NetDataSort
{
    SORT_BANDWIDTH,
    SORT_UDP_DST_PORT,
    SORT_DST_IP,
    SORT_DST_MAC
};


class NetDataItem : public PktStats
{
    std::mutex m_mutex;
    bool m_isInUse;
    PktParser m_parsedPkt;
    
    public:

    NetDataItem()
    {
        Clear();
    }
    ~NetDataItem()
    {

    }

    void Clear()
    {
        m_parsedPkt.Clear();
        m_isInUse = false;
    }

    bool IsInUse()
    {
        return m_isInUse;
    }
    void SetInUse(bool inUse)
    {
        m_isInUse = inUse;
    }

    void SetParsedPkt(const PktParser & parsedPkt);

    PktParser ParsedPkt()
    {
        return m_parsedPkt;
    }

    int Compare(NetDataSort sortType, NetDataItem &other);

    NetDataItem(const NetDataItem& other) 
    {
        m_parsedPkt = other.m_parsedPkt;
        m_isInUse = other.m_isInUse;
    }
};



#endif