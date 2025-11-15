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

#ifndef PTP_PARSER_H
#define PTP_PARSER_H

#include "common.h"

#define PTP_V2_CLOCK_ID_LEN 8
//typedef uint8_t PTPv2ClockId[PTP_V2_CLOCK_ID_LEN];

#define CLOCK_ID_STR_LEN (8*2+1) //includes null

#define CLOCK_ID_FORMAT "%02hhx%02hhx%02hhx%02hhx%02hhx%02hhx%02hhx%02hhx"

#define CLOCK_ID_VARS(var) (var)[0],(var)[1],(var)[2],(var)[3],(var)[4],(var)[5],(var)[6],(var)[7]

struct PTPv2ClockId
{
    uint8_t m_clockId[PTP_V2_CLOCK_ID_LEN];

    PTPv2ClockId();
    PTPv2ClockId(uint8_t *pByteArray);
    PTPv2ClockId(const char * const str);


    void Zero();

    std::string ToString();

    Status_t FromString(const char *const str);
    void ToByteArray(uint8_t * const pArray);
    void FromByteArray(const uint8_t * const pArray);
    //void operator=(const PTPv2ClockId& other);
    bool operator==(const PTPv2ClockId& other);
    bool operator!=(const PTPv2ClockId& other);
};

struct PTPv2PortId
{
    PTPv2ClockId clockId;
    uint16_t portNo;

    PTPv2PortId();
    PTPv2PortId(uint8_t *pByteArray);
    PTPv2PortId(const char * const str);

    std::string ToString();

    Status_t FromString(const char *const str);
    void ToByteArray(uint8_t * const pArray);
    void FromByteArray(const uint8_t * const pArray);
    //void operator=(const PTPv2ClockId& other);
    bool operator==(const PTPv2PortId& other);
    bool operator!=(const PTPv2PortId& other);
};


enum PTPv2TimeSource
{
    PTP_TIME_SOURCE_ATOMIC_CLOCK = 0x10,
    PTP_TIME_SOURCE_GPS = 0x20,
    PTP_TIME_SOURCE_TERR_RADIO = 0x30,
    PTP_TIME_SOURCE_PTP = 0x40,
    PTP_TIME_SOURCE_NTP = 0x50,
    PTP_TIME_SOURCE_HAND_SET = 0x60,
    PTP_TIME_SOURCE_OTHER = 0x90,
    PTP_TIME_SOURCE_INT_OSC = 0xA0
};

enum PTPv1MsgType: uint8_t
{
    PTP_V1_MSG_TYPE_EVENT = 1,
    PTP_V1_MSG_TYPE_GENERAL = 2,
};

enum PTPv1CtrlFieldType: uint8_t
{
    PTP_V1_CTRL_FIELD_SYNC    = 0,
    PTP_V1_CTRL_FIELD_DLY_REQ = 1,
    PTP_V1_CTRL_FIELD_FUP     = 2,
    PTP_V1_CTRL_FIELD_DLY_RSP = 3
};

enum PTPv2MsgType: uint8_t
{
    PTP_V2_MSG_TYPE_SYNC = 0x0,
    PTP_V2_MSG_TYPE_PDLY_REQ = 0x2,
    PTP_V2_MSG_TYPE_PDLY_RSP = 0x3,
    PTP_V2_MSG_TYPE_FUP = 0x8,
    PTP_V2_MSG_TYPE_PDLY_RSP_FUP = 0xa,
    PTP_V2_MSG_TYPE_ANNOUNCE = 0xb,
    PTP_V2_MSG_TYPE_SIGNALING = 0xc    
};

struct PTPParser
{
    bool isValid;

    uint8_t versionPTP;

    //v1 sync
    struct
    {
        uint16_t versionPTP;
        uint16_t versionNet;
        char subdomain[16];
        PTPv1MsgType msgType;
        uint8_t srcCommTech;
        uint8_t srcUuid[6];
        uint16_t srcPortId;
        uint16_t seqId;
        PTPv1CtrlFieldType ctrlField;
        uint16_t flags;

        //delay_resp only
        struct 
        {
            double dlyRcptTimestampS;
            uint8_t reqSrcCommTech;
            uint8_t reqSrcUuid[6];
            uint16_t reqSrcPortId;
            uint16_t reqSrcSequId;
        }dlyRsp;


        //fup only
        struct
        {
            uint16_t assocSeqId;
            double preciseOriginTimestampS;
        }fup;

        //delay_req and sync only
        struct
        {
            double originTimestampS;
            uint16_t epochNumber;
            uint16_t currentUTCOffset;
            uint8_t gmCommTech;
            uint8_t gmUuid[6];
            uint16_t gmPortId;
            uint16_t gmSequenceId;
            uint8_t gmClockStratum;
            uint8_t gmClockId[4];
            int16_t gmClockVariance;
            uint8_t gmPreferred;
            uint8_t gmIsBoundaryClock;
            uint8_t syncInterval;
            int16_t locClockVariance;
            uint16_t locStepsRemoved;
            uint8_t locClockStratum;
            uint8_t locClockId[4];
            uint8_t parentCommTech;
            uint8_t parentUuid[6];
            uint16_t parentPortField;
            int16_t estimatedMasterVariance;
            uint32_t estimatedMasterDrift;
            bool utcReasonable;
        }dlyReqSync;
    }v1;



    //v2 fields
    struct 
    {
        struct 
        {
            uint8_t majorSdoId;
            PTPv2MsgType msgType;
            uint8_t minorVersionPTP;
            uint8_t versionPTP;
            uint16_t msgLen;
            uint8_t domainNo;
            uint8_t minorSdoId;
            uint16_t flags;
            double correctionFieldNS;
            uint32_t msgTypeSpecific;
            PTPv2ClockId clockId;
            uint16_t srcPortId;
            uint16_t seqId;
            uint8_t ctrlField;
            int8_t logMsgPeriod;
        }hdr;

        //double originTimestampS;
        
        struct
        {
            //For announce only
            uint16_t originCurrentUTCOffset;
            uint8_t priority1;
            uint8_t gmClockClass;
            uint8_t gmClockAccuracy;
            int16_t gmClockVariance;
            uint8_t priority2;
            PTPv2ClockId gmClockIdentity;
            uint16_t locStepsRemoved;
            PTPv2TimeSource timeSource;

            uint16_t tlvType;
            uint16_t tlvLength;
            PTPv2ClockId pathTrace[7];

        }announce;

        struct
        {
            double originTimestampS;
        } sync;

        struct
        {
            double preciseOriginTimestampS;
        } fup;
        struct
        {
            double requestRcptTimestampS;

            PTPv2PortId requestingPortId;
        } pDlyRsp;
        struct
        {
            double responseOriginTimestampS;
            PTPv2PortId requestingPortId;
            
        } pDlyRspFup;
    
        
    }v2;



    PTPParser();

    void Clear(void);

    bool IsEqual(const PTPParser &pOther);

    Status_t Parse(const uint8_t * const pPacket, 
        uint32_t packetLenBytes);

    std::string ToString(void);

    private:
    Status_t ParseV1(const uint8_t * const pPacket, 
        uint32_t packetLenBytes);
    Status_t ParseV2(const uint8_t * const pPacket, 
        uint32_t packetLenBytes);
};


std::string PTPv1MsgTypeToStr(PTPv1MsgType msgType);

std::string PTPv2MessageTypeToStr(PTPv2MsgType msgType);

#endif