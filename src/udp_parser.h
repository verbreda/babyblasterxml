#ifndef UDP_PARSER_H
#define UDP_PARSER_H


#include "common.h"


struct UDPParser
{
    uint16_t srcPort;
    uint16_t dstPort;
    uint16_t length; //include udp header and data
    uint16_t checksum;
    bool isValid;

    UDPParser()
    {
        Clear();
    }

    void Clear(void)
    {
        srcPort = 0;
        dstPort = 0;
        length = 0;
        checksum = 0;
        isValid =false;
    }


    bool IsEqual(const UDPParser &pOther)
    {
        if( (isValid == pOther.isValid) &&
            ((srcPort >= 49152) || (pOther.srcPort >= 49152) || (srcPort == pOther.srcPort)) &&
            ((dstPort >= 49152) ||(pOther.dstPort >= 49152) || (dstPort == pOther.dstPort)) )
        {
            return true;
        }
        else
        {
            return false;
        }
    }

    Status_t Parse(
        const uint8_t *const pUDPPayload, uint32_t udpPayloadLen,
        const uint8_t **pPayload, uint32_t *pPayloadLen);
};


void UDPPortToStr(uint16_t portNo, char * portName);

#endif