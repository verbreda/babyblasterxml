#ifndef NET_DATA_LIST_H
#define NET_DATA_LIST_H

#include <list>
#include <mutex>
#include "netdataitem.h"
#include "pkt_parser.h"

#define NET_DATA_MAX_COUNT 15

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