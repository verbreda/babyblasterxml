#include "pkt_parser.h"
#include <cstdio>

Status_t PktParser::Parse(uint8_t * pPkt, uint32_t pktLen)
{
    Clear();
    
    this->pktLenB = pktLen;

    int copyLen = MIN(pktLen, ETH_MAX_PKT_LEN_B);

    memcpy(this->lastPacket, pPkt, copyLen);

    if(ethHdr.Parse(pPkt, pktLen, &this->pPayload, &this->payloadLen) == STATUS_OK)
    {
        if((this->ethHdr.ethType == ETH_TYPE_IPV4) &&
            (STATUS_OK == ipHdr.Parse(this->pPayload, this->payloadLen, &this->pPayload, &this->payloadLen)))
        {
            if((this->ipHdr.protocol == IP_PROTOCOL_UDP) &&
            (STATUS_OK == udpHdr.Parse(this->pPayload, this->payloadLen, &this->pPayload, &this->payloadLen)))
            {

            }
            else if((this->ipHdr.protocol == IP_PROTOCOL_TCP) &&
            (STATUS_OK == tcpHdr.Parse(this->pPayload, this->payloadLen, 
                &this->pPayload, &this->payloadLen)))
            {

            }
        }
        else if((this->ethHdr.ethType == ETH_TYPE_IPV6) &&
            (STATUS_OK == ipv6Hdr.Parse(this->pPayload, this->payloadLen, &this->pPayload, &this->payloadLen)))
        {
            if((this->ipHdr.protocol == IP_PROTOCOL_UDP) &&
            (STATUS_OK == udpHdr.Parse(this->pPayload, this->payloadLen, &this->pPayload, &this->payloadLen)))
            {

            }
            else if((this->ipHdr.protocol == IP_PROTOCOL_TCP) &&
            (STATUS_OK == tcpHdr.Parse(this->pPayload, this->payloadLen, 
                &this->pPayload, &this->payloadLen)))
            {

            }
        }
        else if((this->ethHdr.ethType == ETH_TYPE_ARP) &&
            (STATUS_OK == arpHdr.Parse(this->pPayload, this->payloadLen)))
        {

        }
        return STATUS_OK;
    }
    else
    {
        return STATUS_ERROR;
    }
}
