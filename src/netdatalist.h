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

    std::mutex m_mutex;

public:
    NetDataList();
    void Lock(){m_mutex.lock();}
    void Unlock(){m_mutex.unlock();}
    void RemoveOldEntries(void);
    void AddOrUpdate(EthHdr_t *pEthHdr, IPHdr_t *pIpHdr, uint32_t pktLenB);
    bool EthHdrMatch(EthHdr_t *pEthHdr1, EthHdr_t *pEthHdr2);
    void UpdateEntry(struct NetDataItem *pItem, uint32_t pktLenB);
    void AddEntry(EthHdr_t *pEthHdr, IPHdr_t *pIpHdr, uint32_t pktLenB);
    void UpdateTime(struct NetDataItem *pItem);

    uint32_t GetBandwidth(struct NetDataItem *pItem, uint32_t windowMS);

    struct NetDataItem * GetItem(uint32_t idx)
    {
        return &m_list[idx];
    }
};

#endif