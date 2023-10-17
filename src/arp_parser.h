#ifndef ARP_PARSER_H
#define ARP_PARSER_H


#include "common.h"
#include <cstring>

#define ARP_HTYPE_ETHERNET 1
#define ARP_PTYPE_IPV4 0x0800
#define ARP_OPER_REQUEST 1
#define ARP_OPER_REPLY 2

struct ARPParser
{
    uint16_t htype;
    uint16_t ptype;
    uint8_t hlen;
    uint8_t plen;
    uint16_t oper;
    MACAddress sha; //MAC of requester or MAC of response
    IPv4Address spa; //Sender IP
    MACAddress tha; //MAC of requester
    IPv4Address tpa; //IP looking for

    bool isValid;

    ARPParser()
    {
        Clear();
    }

    void Clear(void)
    {
        htype = 0;
        ptype = 0;
        hlen = 0;
        plen = 0;
        oper = 0;
        sha.Zero();
        spa = 0;
        tha.Zero();
        tpa = 0;
        isValid =false;
    }


    bool IsEqual(const ARPParser &pOther)
    {
        if( (isValid == pOther.isValid) &&
           (sha == pOther.sha) &&
           (spa == pOther.spa) &&
           (tpa == pOther.tpa))
        {
            return true;
        }
        else
        {
            return false;
        }
    }

    Status_t Parse(
        const uint8_t *const pARPPayload, uint32_t arpPayloadLen);
};



#endif