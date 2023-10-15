#ifndef ARP_PARSER_H
#define ARP_PARSER_H


#include "common.h"
#include <cstring>


struct ARPParser
{
    uint16_t htype;
    uint16_t ptype;
    uint8_t hlen;
    uint8_t plen;
    uint16_t oper;
    MACAddress sha;
    IPv4Address spa;
    MACAddress tha;
    IPv4Address tpa;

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