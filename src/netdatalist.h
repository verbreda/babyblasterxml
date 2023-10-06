#ifndef NET_DATA_LIST_H
#define NET_DATA_LIST_H

#include <list>
#include <mutex>
#include "netdataitem.h"

#define NET_DATA_MAX_COUNT 20

#define FOREACHNETDATAITEM(var) for(uint32_t (var)=0; (var)<NET_DATA_MAX_COUNT; (var)++)

class NetDataList
{
    NetDataItem m_list[NET_DATA_MAX_COUNT];
    uint32_t m_windowMS;
    std::mutex m_mutex;

public:
    NetDataList();
    void Lock(){m_mutex.lock();}
    void Unlock(){m_mutex.unlock();}
    void AddOrUpdate(EthHdr_t *pEthHdr, IPHdr_t *pIpHdr, uint32_t pktLenB);
    bool EthHdrMatch(EthHdr_t *pEthHdr1, EthHdr_t *pEthHdr2);
    
    void Update(struct NetDataItem *pItem);


private:
    void updateTime(struct NetDataItem *pItem);
    void updateEntry(struct NetDataItem *pItem, uint32_t pktLenB);
    void addEntry(EthHdr_t *pEthHdr, IPHdr_t *pIpHdr, uint32_t pktLenB);

public:

    struct NetDataItem * GetItem(uint32_t idx)
    {
        return &m_list[idx];
    }
};

#endif