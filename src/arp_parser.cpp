#include "arp_parser.h"

#define ARP_PAYLOAD_LEN_B 28

#define ARP_OFF_HTYPE 0
#define ARP_OFF_PTYPE 2
#define ARP_OFF_HLEN 4
#define ARP_OFF_PLEN 5
#define ARP_OFF_OPER 6
#define ARP_OFF_SHA 8
#define ARP_OFF_SPA 14
#define ARP_OFF_THA 18
#define ARP_OFF_TPA 24

#define ARP_HTYPE_ETHERNET 1
#define ARP_PTYPE_IPV4 0x0800
#define ARP_OPER_REQUEST 1
#define ARP_OPER_REPLY 2

Status_t ARPParser::Parse(
    const uint8_t *const pARPPayload, uint32_t arpPayloadLen)
{
    Clear();
    if(arpPayloadLen < 28)
    {
        return STATUS_ERROR;
    }
    else
    {
        htype = PACK_U16_ARR(pARPPayload, ARP_OFF_HTYPE);
        ptype = PACK_U16_ARR(pARPPayload, ARP_OFF_PTYPE);
        hlen = pARPPayload[ARP_OFF_HLEN];
        plen = pARPPayload[ARP_OFF_PLEN];
        oper = PACK_U16_ARR(pARPPayload, 6);

        sha.FromByteArray(&pARPPayload[ARP_OFF_SHA]);
        spa.FromByteArray(&pARPPayload[ARP_OFF_SPA]);
        tha.FromByteArray(&pARPPayload[ARP_OFF_THA]);
        tpa.FromByteArray(&pARPPayload[ARP_OFF_TPA]);

        isValid = true;
        return STATUS_OK;
    }
}