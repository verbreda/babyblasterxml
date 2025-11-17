/*
The MIT License (MIT)

Copyright (c) 2023 David Verbree

Permission is hereby granted, free of charge, to any person obtaining a copy of
this software and associated documentation files (the "Software"), to deal in
the Software without restriction, including without limitation the rights to
use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies of
the Software, and to permit persons to whom the Software is furnished to do so,
subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
*/

#include "eth_parser.h"
#include <cstring>
#include <cstdlib>
#include <cstdio>
#include <sstream>

Status_t EthParser::Parse(const uint8_t * const pRawPacket,
    uint32_t packetLenBytes, const uint8_t **pPayload, uint32_t *pPayloadLen)
{
    Clear();

    if((pRawPacket != NULL)&&(packetLenBytes>=ETH_MIN_HDR_LEN_B))
    {
        dstMac.FromByteArray(&pRawPacket[ETH_HDR_OFF_DST]);
        srcMac.FromByteArray(&pRawPacket[ETH_HDR_OFF_SRC]);

        uint32_t offset = ETH_HDR_OFF_UNTAGGED_ETHTYPE;

        while(offset < packetLenBytes-2)
        {
            ethType = PACK_U16_ARR(pRawPacket, offset);
            offset += 2;

            if((ethType == ETH_TYPE_STAG) || (ethType == ETH_TYPE_VLAN_DBL))
            {
                isSTagged = true;
                spcp = pRawPacket[offset]>>5;
                sdei = (pRawPacket[offset]>>4)&0x1;
                svid =
                    ((uint16_t)(pRawPacket[offset]&0xF)<<8) |
                    (uint16_t)(pRawPacket[offset+1]);
                offset += 2;
            }
            else if(ethType == ETH_TYPE_VLAN)
            {
                isCTagged = true;
                pcp = pRawPacket[offset]>>5;
                dei = (pRawPacket[offset]>>4)&0x1;
                vid =
                    ((uint16_t)(pRawPacket[offset]&0xF)<<8) |
                    (uint16_t)(pRawPacket[offset+1]);
                offset += 2;
            }
            else if(ethType == ETH_TYPE_RTAG)
            {
                isRTagged = true;
                //Skip the reserved field
                offset += 2;
                seqNo = PACK_U16_ARR(pRawPacket, offset);
                offset += 2;
            }
            else
            {
                if(pPayload != NULL)
                {
                    *pPayload = &pRawPacket[offset];
                }
                if(pPayloadLen != NULL)
                {
                    *pPayloadLen = packetLenBytes-offset;
                }
                isValid = true;
                return STATUS_OK;
            }
        }
    }

    return STATUS_ERROR;
}


uint32_t EthParser::Build(
    uint8_t *pPacket, uint32_t packetMaxLen, uint8_t *pPayload, uint32_t payloadLenBytes)
{
    uint32_t pktLen = 0;

    dstMac.ToByteArray(&pPacket[pktLen]);
    pktLen += ETH_ADDR_LEN_B;
    srcMac.ToByteArray(&pPacket[pktLen]);
    pktLen += ETH_ADDR_LEN_B;

    if(isSTagged)
    {
        uint32_t vlanTag = ETH_PACK_VLAN_TAG(spcp, sdei,
            svid);
        UNPACK_U32_ARR(pPacket, pktLen, vlanTag);
        pktLen += 4;
    }

    if(isCTagged)
    {
        uint32_t vlanTag = ETH_PACK_VLAN_TAG(pcp, dei,
            vid);
        UNPACK_U32_ARR(pPacket, pktLen, vlanTag);
        pktLen += 4;
    }

    if(isRTagged)
    {
        UNPACK_U16_ARR(pPacket, pktLen, ETH_TYPE_RTAG);
        pktLen += 2;
        //Reserved field
        pPacket[pktLen++] = 0;
        pPacket[pktLen++] = 0;

        UNPACK_U16_ARR(pPacket, pktLen, seqNo);
        pktLen += 2;
    }

    UNPACK_U16_ARR(pPacket, pktLen, ethType);
    pktLen += 2;

    memcpy(&pPacket[pktLen], pPayload, payloadLenBytes);
    pktLen += payloadLenBytes;

    return pktLen;
}

std::string EthTypeToStr(uint16_t ethType)
{
    std::stringstream ss;
    switch(ethType)
    {
        case ETH_TYPE_ARP:
        ss << "ARP";
        break;
        case ETH_TYPE_IPV4:
        ss << "IPv4";
        break;
        case ETH_TYPE_VLAN:
        ss << "VLAN";
        break;
        case ETH_TYPE_MPLS_UCAST:
        ss << "MPLS UNI";
        break;
        case ETH_TYPE_MPLS_MCAST:
        ss << "MPLS MC";
        break;
        case ETH_TYPE_IPV6:
        ss << "IPv6";
        break;
        case ETH_TYPE_PTP:
        ss << "PTP";
        break;
        case ETH_TYPE_MACSEC:
        ss << "MACSec";
        break;
        case ETH_TYPE_EAPOL:
        ss << "EAPoL";
        break;

        default:
        if(ethType <= 1500)
        {
            ss << "EII";
        }
        else
        {
            ss << "0x" << std::hex << ethType;
        }
        break;
    };

    return ss.str();
}


std::string EthParser::ToString(void)
{
    std::stringstream ss;

    ss << "Ether Frame Header:" << std::endl;
    ss << "\tDst MAC: " << dstMac.ToString() << std::endl;
    ss << "\tSrc MAC: " << srcMac.ToString() << std::endl;
    ss << "\tEthType: 0x" << std::hex << ethType << std::endl;

    if(isRTagged)
    {
        ss << "\tR-tag seq no: " << std::dec << seqNo << std::endl;
    }
    if(isSTagged)
    {
        ss << "\tS-tag VID: " << std::dec << svid << " PCP: " << (uint32_t)spcp << " DEI: " << sdei << std::endl;
    }
    if(isCTagged)
    {
        ss << "\tC-tag VID: " << std::dec << vid << " PCP: " << (uint32_t)pcp << " DEI: " << dei << std::endl;
    }


    return ss.str();
}

std::string EthParser::GetTypeStr(void)
{
    if((dstMac == MACAddress("01:80:c2:00:00:00")) ||
    (dstMac == MACAddress("01:80:c2:00:00:08")))
    {
        return "STP";
    }
    else if(dstMac == MACAddress("01:80:c2:00:00:01"))
    {
        return "802.3x";
    }
    else if(dstMac == MACAddress("01:80:c2:00:00:02"))
    {
        return "802.3ah";
    }
    else if((dstMac == MACAddress("01:1B:19:00:00:00"))||
    (dstMac == MACAddress("01:80:C2:00:00:0E")))
    {
        return "PTPv2";
    }
    else
    {
        return EthTypeToStr(ethType);
    }
}
