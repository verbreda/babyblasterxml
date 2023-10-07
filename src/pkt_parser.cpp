#include "pkt_parser.h"
#include "eth_parser.h"
#include "ip_parser.h"
#include "udp_parser.h"

Status_t PktParser::Parse(uint8_t * pPkt, uint32_t pktLen)
{
    Clear();
    
    this->pktLenB = pktLen;

    memcpy(this->lastPacket, pPkt, pktLen);

    if(ethHdr.Parse(pPkt, pktLen, &this->pPayload, &this->payloadLen) == STATUS_OK)
    {
        if((this->ethHdr.ethType == ETH_TYPE_IPV4) &&
        (STATUS_OK == ipHdr.Parse(this->pPayload, this->payloadLen, &this->pPayload, &this->payloadLen)))
        {
            if((this->ipHdr.protocol == IPV4_PROTOCOL_UDP) &&
            (STATUS_OK == udpHdr.Parse(this->pPayload, this->payloadLen, &this->pPayload, &this->payloadLen)))
            {

            }
            else if((this->ipHdr.protocol == IPV4_PROTOCOL_TCP) &&
            (STATUS_OK == tcpHdr.Parse(this->pPayload, this->payloadLen, 
                &this->pPayload, &this->payloadLen)))
            {

            }
        }
        return STATUS_OK;
    }
    else
    {
        return STATUS_ERROR;
    }
}
