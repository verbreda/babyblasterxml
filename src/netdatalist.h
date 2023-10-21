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

#ifndef NET_DATA_LIST_H
#define NET_DATA_LIST_H

#include <list>
#include <mutex>
#include "netdataitem.h"
#include "pkt_parser.h"

#define NET_DATA_MAX_COUNT 50

#define FOREACHNETDATAITEM(var) for(uint32_t (var)=0; (var)<NET_DATA_MAX_COUNT; (var)++)
#define FOREACHNETDISPLAYEDDATAITEM(var) for(uint32_t (var)=startDataIdx; (var)<NET_DATA_MAX_COUNT; (var)++)

class NetDataList
{
    NetDataItem m_list[NET_DATA_MAX_COUNT];
    std::mutex m_mutex;

public:
    NetDataList();
    void LockList(){m_mutex.lock();}
    void UnlockList(){m_mutex.unlock();}
    void AddOrUpdate(const PktParser &pktParser);
    void RemoveOld(uint64_t ageMS);

private:
    void updateEntry(struct NetDataItem *pItem, const PktParser &pktParser);
    void addEntry(const PktParser &pktParser);

public:

    struct NetDataItem * GetItem(uint32_t idx);
};

#endif