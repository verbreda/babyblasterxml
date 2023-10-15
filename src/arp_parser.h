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
    uint8_t sha[6];
    IPv4Address spa;
    uint8_t tha[6];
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
        memset(sha, 0, 6);
        spa = 0;
        memset(tha, 0, 6);
        tpa = 0;
        isValid =false;
    }


    bool IsEqual(const ARPParser &pOther)
    {
        if( (isValid == pOther.isValid) &&
           (memcmp(sha, pOther.sha, 6) == 0) &&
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