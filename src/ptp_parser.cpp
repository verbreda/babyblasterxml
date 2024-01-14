#include "ptp_parser.h"
#include <cstring>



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

    v1.msgType = (PTPv1MessageType)pPacket[offset++];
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

    memcpy(v2.hdr.clockId, &pPacket[offset], 8);
    offset += 8;

    v2.hdr.srcPortId = PACK_U16_ARR(pPacket, offset);
    offset += 2;

    v2.hdr.seqId = PACK_U16_ARR(pPacket, offset);
    offset += 2;

    v2.hdr.ctrlField = pPacket[offset++];

    v2.hdr.logMsgPeriod = pPacket[offset++];

    uint64_t sec = (uint64_t)PACK_U16_ARR(pPacket, offset) << 32;
    offset += 2;

    sec += PACK_U32_ARR(pPacket, offset);
    offset += 4;

    uint32_t ns32 = PACK_U32_ARR(pPacket, offset);
    offset += 4;

    v2.originTimestampS = (double)sec + ((double)ns32 / 1000000000.0);

    if(v2.hdr.msgType == PTP_V2_MSG_TYPE_ANNOUNCE)
    {
        v2.announce.originCurrentUTCOffset = PACK_U16_ARR(pPacket, offset);
        offset += 2;

        //skip 1 B
        offset++;

        v2.announce.priority1 = pPacket[offset++];
        v2.announce.gmClockClass = pPacket[offset++];
        v2.announce.gmClockAccuracy = pPacket[offset++];
        v2.announce.gmClockVariance = (int16_t)PACK_U16_ARR(pPacket, offset);
        offset += 2;
        v2.announce.priority2 = pPacket[offset++];

        memcpy(v2.announce.gmClockIdentity, &pPacket[offset], 8);
        offset += 8;

        v2.announce.locStepsRemoved = PACK_U16_ARR(pPacket, offset);
        offset += 2;

        v2.announce.timeSource = (PTPv2TimeSource)pPacket[offset++];
    }

    return STATUS_OK;
}

Status_t PTPParser::Parse(const uint8_t * const pPacket, 
    uint32_t packetLenBytes) 
{
    Status_t retval = STATUS_ERROR;

    uint8_t versionPTP = pPacket[1] & 0x0F;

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
    return "";
}

