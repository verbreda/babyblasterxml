/*
The MIT License (MIT)

Copyright (c) 2024 David Verbree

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

#include "ptp_parser.h"
#include <cstring>
#include <sstream>
#include <iomanip>
#include <string>


inline std::string BufferToHexStr(uint8_t * pBuf, uint32_t len)
{
    std::stringstream ss;
    ss << std::hex;

    for(uint32_t i = 0; i < len; i++)
    {
        ss << std::setw(2) << std::setfill('0') << (int)pBuf[i];
    }
    return ss.str();
}

std::string PTPv1MsgTypeToStr(PTPv1MsgType msgType)
{
    std::string str = "";
    switch(msgType)
    {
        case PTP_V1_MSG_TYPE_EVENT:
        str = "event";
        break;
        case PTP_V1_MSG_TYPE_GENERAL:
        str = "general";
        break;
        default:
        str = "invalid";
        break;
    };

    return str;
}

std::string PTPv2MessageTypeToStr(PTPv2MsgType msgType)
{
    std::string str = "";

    switch(msgType)
    {
    case PTP_V2_MSG_TYPE_SYNC:
    str = "sync";
    break;
    case PTP_V2_MSG_TYPE_PDLY_REQ:
    str = "pdelay request";
    break;
    case PTP_V2_MSG_TYPE_PDLY_RSP:
    str = "pdelay response";
    break;
    case PTP_V2_MSG_TYPE_FUP:
    str = "follow-up";
    break;
    case PTP_V2_MSG_TYPE_PDLY_RSP_FUP:
    str = "pdelay response follow-up";
    break;
    case PTP_V2_MSG_TYPE_ANNOUNCE:
    str = "announce";
    break;
    case PTP_V2_MSG_TYPE_SIGNALING:
    str = "signaling";
    break;
    default:
    str = "invalid";
    break;
    };

    return str;
}

PTPParser::PTPParser()
{
    Clear();
}

void PTPParser::Clear(void)
{
    isValid = false;
}

bool PTPParser::IsEqual(const PTPParser &pOther)
{
    if(isValid && pOther.isValid)
    {
    }

    return false;
}

Status_t PTPParser::ParseV1(const uint8_t * const pPacket, 
    uint32_t packetLenBytes)
{
    uint32_t offset = 0;
    v1.versionPTP = PACK_U16_ARR(pPacket, offset);
    offset += 2;
    v1.versionNet = PACK_U16_ARR(pPacket, offset);
    offset += 2;
    strncpy(v1.subdomain, (char*)&pPacket[offset], 16);
    offset += 16;

    v1.msgType = (PTPv1MsgType)pPacket[offset++];
    v1.srcCommTech = pPacket[offset++];
    memcpy(v1.srcUuid, &pPacket[offset], 6);
    offset += 6;

    v1.srcPortId = PACK_U16_ARR(pPacket, offset);
    offset += 2;

    v1.seqId = PACK_U16_ARR(pPacket, offset);
    offset += 2;

    v1.ctrlField = (PTPv1CtrlFieldType)pPacket[offset++];

    //skip byte
    offset++;

    v1.flags = PACK_U16_ARR(pPacket, offset);
    offset += 2;

    offset += 4;

    //sync or delay req
    if(v1.msgType == PTP_V1_MSG_TYPE_EVENT)
    {
        if((v1.ctrlField == PTP_V1_CTRL_FIELD_SYNC) ||
            (v1.ctrlField == PTP_V1_CTRL_FIELD_DLY_REQ))
        {
            uint32_t sec = PACK_U32_ARR(pPacket, offset);
            offset += 4;
            uint32_t ns = PACK_U32_ARR(pPacket, offset);
            offset += 4;

            v1.dlyReqSync.originTimestampS = 
                (double)sec + ((double)ns / 1000000000.0);

            v1.dlyReqSync.epochNumber = PACK_U16_ARR(pPacket, offset);
            offset += 2;

            v1.dlyReqSync.currentUTCOffset = PACK_U16_ARR(pPacket, offset);
            offset += 2;

            //skip byte
            offset++;

            v1.dlyReqSync.gmCommTech = pPacket[offset++];
            memcpy(v1.dlyReqSync.gmUuid, &pPacket[offset], 6);
            offset+=6;
            v1.dlyReqSync.gmPortId = PACK_U16_ARR(pPacket, offset);
            offset+=2;
            v1.dlyReqSync.gmSequenceId = PACK_U16_ARR(pPacket, offset);
            offset+=2;

            //skip 3 B
            offset+=3;

            v1.dlyReqSync.gmClockStratum = pPacket[offset++];

            memcpy(v1.dlyReqSync.gmClockId, &pPacket[offset], 4);
            offset += 4;

            //skip 2 B
            offset+=2;

            v1.dlyReqSync.gmClockVariance = (int16_t)PACK_U16_ARR(pPacket, offset);
            offset+=2;

            //skip 1 B
            offset++;

            v1.dlyReqSync.gmPreferred = pPacket[offset++];

            //skip 1 B
            offset++;

            v1.dlyReqSync.gmIsBoundaryClock = pPacket[offset++];

            //skip 3 B
            offset+=3;

            v1.dlyReqSync.syncInterval = pPacket[offset++];

            //skip 2 B
            offset+=2;

            v1.dlyReqSync.locClockVariance = (int16_t)PACK_U16_ARR(pPacket, offset);
            offset+=2;

            //skip 2 B
            offset+=2;

            v1.dlyReqSync.locStepsRemoved = PACK_U16_ARR(pPacket, offset);
            offset+=2;

            //skip 3 B
            offset+=3;

            v1.dlyReqSync.locClockStratum = pPacket[offset++];

            memcpy(v1.dlyReqSync.locClockId, &pPacket[offset], 4);
            offset += 4;

            //skip byte
            offset++;

            v1.dlyReqSync.parentCommTech = pPacket[offset++];
            memcpy(v1.dlyReqSync.parentUuid, &pPacket[offset], 6);
            offset+=6;

            //skip 2 B
            offset+=2;

            v1.dlyReqSync.parentPortField = PACK_U16_ARR(pPacket, offset);
            offset+=2;

            //skip 2 B
            offset+=2;

            v1.dlyReqSync.estimatedMasterVariance = (int16_t)PACK_U16_ARR(pPacket, offset);
            offset+=2;

            v1.dlyReqSync.estimatedMasterDrift = PACK_U32_ARR(pPacket, offset);
            offset+=4;

            //skip 3 B
            offset+=3;

            v1.dlyReqSync.utcReasonable = pPacket[offset++];

            isValid = true;
            return STATUS_OK;
        }
        else
        {
            return STATUS_ERROR;
        }
    }
    else
    {
        //General msg
        if(v1.ctrlField == PTP_V1_CTRL_FIELD_FUP)
        {
            offset += 2;

            v1.fup.assocSeqId = PACK_U16_ARR(pPacket, offset);
            offset += 2;

            uint32_t sec = PACK_U32_ARR(pPacket, offset);
            offset += 4;
            uint32_t ns = PACK_U32_ARR(pPacket, offset);
            offset += 4;

            v1.fup.preciseOriginTimestampS = 
                (double)sec + ((double)ns / 1000000000.0);

            isValid = true;
            return STATUS_OK;
        }
        else if(v1.ctrlField == PTP_V1_CTRL_FIELD_DLY_RSP)
        {
            uint32_t sec = PACK_U32_ARR(pPacket, offset);
            offset += 4;
            uint32_t ns = PACK_U32_ARR(pPacket, offset);
            offset += 4;

            v1.dlyRsp.dlyRcptTimestampS = 
                (double)sec + ((double)ns / 1000000000.0);

            //skip 1B
            offset++;

            v1.dlyRsp.reqSrcCommTech = pPacket[offset++];

            memcpy(v1.dlyRsp.reqSrcUuid, &pPacket[offset], 6);
            offset += 6;

            v1.dlyRsp.reqSrcPortId = PACK_U16_ARR(pPacket, offset);
            offset+=2;

            v1.dlyRsp.reqSrcSequId = PACK_U16_ARR(pPacket, offset);
            offset+=2;

            isValid = true;
            return STATUS_OK;
        }
        else
        {
            return STATUS_ERROR;
        }
    }

    return STATUS_ERROR;
}


Status_t PTPParser::ParseV2(const uint8_t * const pPacket, 
    uint32_t packetLenBytes)
{
    //Make sure packets is at least long enough for the header
    if(packetLenBytes < 34)
    {
        return STATUS_ERROR;
    }

    uint32_t offset = 0;
    v2.hdr.majorSdoId = pPacket[offset]>>4;
    v2.hdr.msgType = (PTPv2MsgType)(pPacket[offset] & 0x0f);
    offset++;

    v2.hdr.minorSdoId = pPacket[offset]>>4;
    v2.hdr.versionPTP = pPacket[offset] & 0x0f;
    offset++;

    v2.hdr.msgLen = PACK_U16_ARR(pPacket, offset);
    offset += 2;

    v2.hdr.domainNo = pPacket[offset++];

    v2.hdr.minorSdoId = pPacket[offset++];

    v2.hdr.flags = PACK_U16_ARR(pPacket, offset);
    offset += 2;

    uint64_t ns64 = (uint64_t)(PACK_U16_ARR(pPacket, offset)) << 32u;
    offset += 2;
    ns64 += (uint64_t)PACK_U32_ARR(pPacket, offset);
    offset += 4;
    uint16_t subNS = PACK_U16_ARR(pPacket, offset);
    offset += 2;

    v2.hdr.correctionFieldNS = (double)ns64 + 
        ((double)subNS / (double)(2<<16));

    v2.hdr.msgTypeSpecific = PACK_U32_ARR(pPacket, offset);
    offset += 4;

    v2.hdr.clockId.FromByteArray(&pPacket[offset]);
    offset += PTP_V2_CLOCK_ID_LEN;

    v2.hdr.srcPortId = PACK_U16_ARR(pPacket, offset);
    offset += 2;

    v2.hdr.seqId = PACK_U16_ARR(pPacket, offset);
    offset += 2;

    v2.hdr.ctrlField = pPacket[offset++];

    v2.hdr.logMsgPeriod = pPacket[offset++];

    //end of header

    if(v2.hdr.msgType == PTP_V2_MSG_TYPE_ANNOUNCE)
    {
        if(packetLenBytes < 64)
        {
            return STATUS_ERROR;
        }

        //reserved
        offset += 10;

        v2.announce.originCurrentUTCOffset = PACK_U16_ARR(pPacket, offset);
        offset += 2;

        //skip 1 B reserved
        offset++;

        v2.announce.priority1 = pPacket[offset++];
        v2.announce.gmClockClass = pPacket[offset++];
        v2.announce.gmClockAccuracy = pPacket[offset++];
        v2.announce.gmClockVariance = (int16_t)PACK_U16_ARR(pPacket, offset);
        offset += 2;
        v2.announce.priority2 = pPacket[offset++];

        v2.announce.gmClockIdentity.FromByteArray(&pPacket[offset]);
        offset += PTP_V2_CLOCK_ID_LEN;

        v2.announce.locStepsRemoved = PACK_U16_ARR(pPacket, offset);
        offset += 2;

        v2.announce.timeSource = (PTPv2TimeSource)pPacket[offset++];

        if(offset < packetLenBytes)
        {
            //Parse path trace TLV
            v2.announce.tlvType = PACK_U16_ARR(pPacket, offset);
            offset += 2;
            v2.announce.tlvLength = PACK_U16_ARR(pPacket, offset);
            offset += 2;
            for(uint32_t i = 0; i < v2.announce.tlvLength/8; i++)
            {
                v2.announce.pathTrace[i].FromByteArray(&pPacket[offset]);
                offset += PTP_V2_CLOCK_ID_LEN;
            }
        }

        isValid = true;
        return STATUS_OK;
    }
    else if(v2.hdr.msgType == PTP_V2_MSG_TYPE_SIGNALING)
    {
        // targetPortIdentity - 8B
        // message interval request TLV, gPTP-capable TLV, or
        //gPTP-capable message interval request TLV - 16 B

        isValid = true;
        return STATUS_OK;
    }
    else if(v2.hdr.msgType == PTP_V2_MSG_TYPE_SYNC)
    {
        //These following 10 bytes are reserved announce messages
        uint64_t sec = (uint64_t)PACK_U16_ARR(pPacket, offset) << 32;
        offset += 2;
        sec += PACK_U32_ARR(pPacket, offset);
        offset += 4;
        uint32_t ns32 = PACK_U32_ARR(pPacket, offset);
        offset += 4;
        v2.sync.originTimestampS = (double)sec + ((double)ns32 / 1000000000.0);

        //todo follow_up tlv
        isValid = true;
        return STATUS_OK;
    }
    else if(v2.hdr.msgType == PTP_V2_MSG_TYPE_PDLY_REQ)
    {
        isValid = true;
        return STATUS_OK;
    }
    else if(v2.hdr.msgType == PTP_V2_MSG_TYPE_PDLY_RSP)
    {
        uint64_t sec = (uint64_t)PACK_U16_ARR(pPacket, offset) << 32;
        offset += 2;
        sec += PACK_U32_ARR(pPacket, offset);
        offset += 4;
        uint32_t ns32 = PACK_U32_ARR(pPacket, offset);
        offset += 4;
        v2.pDlyRsp.requestRcptTimestampS = (double)sec + ((double)ns32 / 1000000000.0);
        v2.pDlyRsp.requestingPortId.FromByteArray(&pPacket[offset]);
        offset += 10;

        isValid = true;
        return STATUS_OK;
    }
    else if(v2.hdr.msgType == PTP_V2_MSG_TYPE_FUP)
    {
        uint64_t sec = (uint64_t)PACK_U16_ARR(pPacket, offset) << 32;
        offset += 2;
        sec += PACK_U32_ARR(pPacket, offset);
        offset += 4;
        uint32_t ns32 = PACK_U32_ARR(pPacket, offset);
        offset += 4;
        v2.fup.preciseOriginTimestampS = (double)sec + ((double)ns32 / 1000000000.0);

        //todo follow_up tlv
        isValid = true;
        return STATUS_OK;
    }
    else if(v2.hdr.msgType == PTP_V2_MSG_TYPE_PDLY_RSP_FUP)
    {
        uint64_t sec = (uint64_t)PACK_U16_ARR(pPacket, offset) << 32;
        offset += 2;
        sec += PACK_U32_ARR(pPacket, offset);
        offset += 4;
        uint32_t ns32 = PACK_U32_ARR(pPacket, offset);
        offset += 4;
        v2.pDlyRspFup.responseOriginTimestampS = (double)sec + ((double)ns32 / 1000000000.0);
        v2.pDlyRspFup.requestingPortId.FromByteArray(&pPacket[offset]);
        offset += 10;
        isValid = true;
        return STATUS_OK;
    }
    else
    {
        return STATUS_ERROR;
    }
    return STATUS_ERROR;
}

Status_t PTPParser::Parse(const uint8_t * const pPacket, 
    uint32_t packetLenBytes) 
{
    Status_t retval = STATUS_ERROR;

    versionPTP = pPacket[1] & 0x0F;

    if(versionPTP == 1)
    {
        retval = ParseV1(pPacket, packetLenBytes);
    }
    else if(versionPTP == 2)
    {
        retval = ParseV2(pPacket, packetLenBytes);
    }
    else
    {
        retval = STATUS_ERROR; 
    }
    return retval;
}

std::string PTPParser::ToString(void)
{
    std::stringstream ss;

    ss.setf(std::ios::fixed);
    ss.precision(8);

    if(versionPTP == 1)
    {
        ss << "1588v1 Message:" << std::endl;
        ss << "\tversionPTP: " << std::dec << v1.versionPTP << std::endl;
        ss << "\tversionNet: " << std::dec << v1.versionNet << std::endl;
        ss << "\tsubdomain:  " << std::string(v1.subdomain) << std::endl;
        ss << "\tmessageType: " << PTPv1MsgTypeToStr(v1.msgType) << std::endl;

        ss << "\tsrcCommTech: " << std::dec << (unsigned)v1.srcCommTech << std::endl;

        ss << "DECODE NOT YET COMPLETED - WIP" << std::endl;
    }
    else if(versionPTP == 2)
    {
        ss << "1588v2 Message:" << std::endl;
        ss << "\tmajorSdoId:        " << std::dec << (unsigned)v2.hdr.majorSdoId << std::endl;
        ss << "\tmsgType:           " << PTPv2MessageTypeToStr(v2.hdr.msgType) << std::endl;
        ss << "\tminorVersionPTP:   " << std::dec << (unsigned)v2.hdr.minorVersionPTP << std::endl;
        ss << "\tversionPTP:        " << std::dec << (unsigned)v2.hdr.versionPTP << std::endl;
        ss << "\tmsgLen:            " << std::dec << v2.hdr.msgLen << std::endl;
        ss << "\tdomainNo:          " << std::dec << (unsigned)v2.hdr.domainNo << std::endl;
        ss << "\tminorSdoId:        " << std::dec << (unsigned)v2.hdr.minorSdoId << std::endl;
        ss << "\tflags:             0x" << std::hex << v2.hdr.flags << std::endl;
        ss << "\tcorrectionFieldNS: " << std::dec << v2.hdr.correctionFieldNS << std::endl;
        ss << "\tmsgTypeSpecific:   " << std::dec << v2.hdr.msgTypeSpecific << std::endl;
        ss << "\tclockId:           " << v2.hdr.clockId.ToString() << std::endl;
        ss << "\tsrcPortId:         " << std::dec << v2.hdr.srcPortId << std::endl;
        ss << "\tseqId:             " << std::dec << v2.hdr.seqId << std::endl;
        ss << "\tctrlField:         0x" << std::hex << (unsigned)v2.hdr.ctrlField << std::endl;
        ss << "\tlogMsgPeriod:      " << std::dec << (int)v2.hdr.logMsgPeriod << std::endl;

        switch(v2.hdr.msgType)
        {
            case PTP_V2_MSG_TYPE_SYNC:
            ss << "\toriginTimestampS: " << std::dec << v2.sync.originTimestampS << std::endl;
            break;

            case PTP_V2_MSG_TYPE_FUP:
            ss << "\tpreciseOriginTimestampS: " << std::dec << v2.fup.preciseOriginTimestampS << std::endl;
            break;
            case PTP_V2_MSG_TYPE_PDLY_RSP:
            ss << "\trequestRcptTimestampS: " << std::dec << v2.pDlyRsp.requestRcptTimestampS << std::endl;
            ss << "\trequestingPortId:      " << v2.pDlyRsp.requestingPortId.ToString() << std::endl;
            break;
            case PTP_V2_MSG_TYPE_PDLY_RSP_FUP:
            ss << "\trequestRcptTimestampS: " << std::dec << v2.pDlyRspFup.responseOriginTimestampS << std::endl;
            ss << "\trequestingPortId:      " << v2.pDlyRspFup.requestingPortId.ToString() << std::endl;
            break;

            case PTP_V2_MSG_TYPE_ANNOUNCE:
            ss << "\toriginCurrentUTCOffset: " << std::dec << v2.announce.originCurrentUTCOffset << std::endl;
            ss << "\tpriority1:              " << std::dec << (unsigned)v2.announce.priority1 << std::endl;
            ss << "\tgmClockClass:           " << std::dec << (unsigned)v2.announce.gmClockClass << std::endl;
            ss << "\tgmClockAccuracy:        " << std::dec << (unsigned)v2.announce.gmClockAccuracy << std::endl;
            ss << "\tgmClockVariance:        " << std::dec << v2.announce.gmClockVariance << std::endl;
            ss << "\tpriority2:              " << std::dec << (unsigned)v2.announce.priority2 << std::endl;
            ss << "\tgmClockIdentity:        " << v2.announce.gmClockIdentity.ToString() << std::endl;
            ss << "\tlocStepsRemoved:        " << std::dec << v2.announce.locStepsRemoved << std::endl;
            ss << "\ttimeSource:             " << std::dec << v2.announce.timeSource << std::endl;
            ss << "\ttlvType:                " << std::dec << v2.announce.tlvType << std::endl;
            ss << "\ttlvLength:              " << std::dec << v2.announce.tlvLength << std::endl;
            ss << "\tTLV decode not yet implemented" << std::endl;
            break;

            default:
            break;
        }

    }
    
    return ss.str();
}


void PTPv2ClockId::Zero()
{
    memset(m_clockId, 0, PTP_V2_CLOCK_ID_LEN);
}

PTPv2ClockId::PTPv2ClockId()
{
    Zero();
}

PTPv2ClockId::PTPv2ClockId(uint8_t *pByteArray)
{
    Zero();
    FromByteArray(pByteArray);
}

PTPv2ClockId::PTPv2ClockId(const char * const str)
{
    Zero();
    FromString(str);
}

std::string PTPv2ClockId::ToString()
{
    char str[CLOCK_ID_STR_LEN];
    sprintf(str, CLOCK_ID_FORMAT, CLOCK_ID_VARS(m_clockId));
    return std::string(str);
}

Status_t PTPv2ClockId::FromString(const char *const str)
{
    if(8 == sscanf(str, CLOCK_ID_FORMAT,
        &m_clockId[0], &m_clockId[1], &m_clockId[2],
        &m_clockId[3], &m_clockId[4], &m_clockId[5],
        &m_clockId[6], &m_clockId[7]))
    {
        return STATUS_OK;
    }
    else
    {
        return STATUS_ERROR;
    }
}

void PTPv2ClockId::ToByteArray(uint8_t * const pArray)
{
    memcpy(pArray, m_clockId, PTP_V2_CLOCK_ID_LEN);
}

void PTPv2ClockId::FromByteArray(const uint8_t * const pArray)
{
    memcpy(m_clockId, pArray, PTP_V2_CLOCK_ID_LEN);
}


bool PTPv2ClockId::operator==(const PTPv2ClockId& other)
{
    return (memcmp(m_clockId, other.m_clockId, PTP_V2_CLOCK_ID_LEN)==0);
}

bool PTPv2ClockId::operator!=(const PTPv2ClockId& other)
{
    return (memcmp(m_clockId, other.m_clockId, PTP_V2_CLOCK_ID_LEN)!=0);
}

PTPv2PortId::PTPv2PortId()
{
    clockId.Zero();
    portNo = 0;
}

PTPv2PortId::PTPv2PortId(uint8_t *pByteArray)
{
    clockId.FromByteArray(pByteArray);
    portNo = PACK_U16_ARR(pByteArray, PTP_V2_CLOCK_ID_LEN);
}

PTPv2PortId::PTPv2PortId(const char * const str)
{
    FromString(str);
}

std::string PTPv2PortId::ToString()
{
    char portIdStr[5];
    sprintf(portIdStr, "%04x", portNo);
    return clockId.ToString() + std::string(portIdStr);
}

Status_t PTPv2PortId::FromString(const char *const str)
{
    char clockIdStr[CLOCK_ID_STR_LEN];
    strncpy(clockIdStr, str, CLOCK_ID_STR_LEN-1);
    clockIdStr[CLOCK_ID_STR_LEN-1]=0;

    if((STATUS_OK == clockId.FromString(clockIdStr)) &&
        (1==sscanf(&str[CLOCK_ID_STR_LEN-1], "%4hx", &portNo)))
        {
            return STATUS_OK;
        }
        else
        {
            return STATUS_ERROR;
        }
}

void PTPv2PortId::ToByteArray(uint8_t * const pArray)
{
    clockId.ToByteArray(pArray);
    pArray[PTP_V2_CLOCK_ID_LEN] = UNPACK_U16(portNo, 0);
    pArray[PTP_V2_CLOCK_ID_LEN+1] = UNPACK_U16(portNo, 1);
}

void PTPv2PortId::FromByteArray(const uint8_t * const pArray)
{
    clockId.FromByteArray(pArray);
    portNo = PACK_U16_ARR(pArray, PTP_V2_CLOCK_ID_LEN);
}

bool PTPv2PortId::operator==(const PTPv2PortId& other)
{
    if((clockId == other.clockId) &&
    (portNo == other.portNo))
    {
        return true;
    }
    else
    {
        return false;
    }
}

bool PTPv2PortId::operator!=(const PTPv2PortId& other)
{
    if((clockId == other.clockId) &&
    (portNo == other.portNo))
    {
        return false;
    }
    else
    {
        return true;
    }
}