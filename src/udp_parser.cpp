#include "udp_parser.h"
#include <cstdio>
#include <cstring>

Status_t UDPParser::Parse(const uint8_t *const pUDPPayload, uint32_t udpPayloadLen,
    const uint8_t **pPayload, uint32_t *pPayloadLen)
{
    Clear();
    if(udpPayloadLen >= 8)
    {
        srcPort = PACK_U16_ARR(pUDPPayload, 0);
        dstPort = PACK_U16_ARR(pUDPPayload, 2);
        length = PACK_U16_ARR(pUDPPayload, 2);
        checksum = PACK_U16_ARR(pUDPPayload, 2);
        if(pPayload != NULL)
        {
            *pPayload = &pUDPPayload[8];
        }
        if(pPayloadLen != NULL)
        {
            *pPayloadLen = udpPayloadLen - 8;
        }
        isValid = true;
        return STATUS_OK;
    }
    else
    {
        return STATUS_ERROR;
    }
}

void UDPPortToStr(uint16_t portNo, char * portName)
{
    if(portNo >= 49152)
    {
        strcpy(portName, "EPH");
    }
    else
    {
        sprintf(portName, "%u", portNo);
    }
}