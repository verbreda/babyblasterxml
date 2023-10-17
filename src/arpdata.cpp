#include "arpdata.h"
#include "mac_address.h"
#include "ipv4_address.h"
#include <vector>
#include <mutex>
#include "arp_parser.h"


ARPData::ARPData()
{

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
