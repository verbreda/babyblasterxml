#ifndef ARP_DATA_H
#define ARP_DATA_H

#include "mac_address.h"
#include "ipv4_address.h"
#include <vector>
#include <mutex>
#include "arp_parser.h"


struct ARPEntry
{
    IPv4Address requestedIP;
    MACAddress responseMAC;
    bool responseValid;
    

    MACAddress requesterMAC;
    IPv4Address requesterIP;
    uint32_t requestCount;
    
    uint32_t responseCount;
    uint64_t lastResponseTimeUS;
    uint64_t lastRequestTimeUS;
};


class ARPData : public std::vector<ARPEntry>
{
    std::mutex m_mutex;

    public:
    ARPData();
    void Lock();
    void Unlock();
    void AddMessage(ARPParser arpData);
};


#endif