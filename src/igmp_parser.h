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

#ifndef IGMP_PARSER_H
#define IGMP_PARSER_H


#include "common.h"
#include <cstring>

#include "ipv4_address.h"
#include "mac_address.h"
#include <vector>

#define IGMP_V1_V2_LEN 8
#define IGMP_ALL_HOSTS_IPV4 "224.0.0.1"
#define IGMP_TTL 1

#define IGMP_V3_MIN_LEN 12

#define IGMP_V3_MAX_SOURCES 366

enum IGMPType : uint8_t
{
    IGMP_TYPE_V1_QUERY = 1,
    IGMP_TYPE_V1_REPORT = 2,
    IGMP_TYPE_V2_V3_QUERY = 0x11,
    IGMP_TYPE_V2_V1_REPORT = 0x12,
    IGMP_TYPE_V2_REPORT = 0x16,
    IGMP_TYPE_V2_LEAVE_GROUP = 0x17,
    IGMP_TYPE_V3_REPORT = 0x22
};


struct IGMPV1V2Msg
{
    uint32_t maxRespTimeMS;
    IPv4Address groupAddress; //zero for queries

    IGMPV1V2Msg()
    {
        Clear();
    }

    void Clear(void)
    {
        groupAddress.Zero();
    }
};

struct IGMPV3Query
{
    uint32_t maxRespTimeMS;
   
    IPv4Address groupAddress; //zero for queries

    bool sFlag;
    uint8_t querierRobustness;
    uint8_t queryIntervalS; //in seconds

    uint32_t numSources;
    IPv4Address sources[IGMP_V3_MAX_SOURCES];

    IGMPV3Query()
    {
        Clear();
    }

    void Clear(void)
    {
        groupAddress.Zero();
        numSources = 0;
    }
};

enum IGMPV3RecordType
{
    MODE_IS_INCLUDE = 1,
    MODE_IS_EXCLUDE = 2,
    MODE_CHANGE_TO_INCLUDE = 3,
    MODE_CHANGE_TO_EXCLUDE = 4,
    MODE_ALLOW_NEW_SOURCES = 5,
    MODE_BLOCK_OLD_SOURCES = 6
};

struct IGMPV3GroupRecord
{
    IGMPV3RecordType recordType;
    uint8_t auxDataLen;

    uint32_t numSources;
    IPv4Address mcastAddr;
    IPv4Address sources[IGMP_V3_MAX_SOURCES];

    IGMPV3GroupRecord()
    {
        Clear();
    }

    void Clear(void)
    {
        auxDataLen = 0;
        numSources = 0;
    }
};


struct IGMPV3Report
{
    std::vector<IGMPV3GroupRecord> groupRecords;

    IGMPV3Report()
    {
        Clear();
    }

    void Clear(void)
    {
        groupRecords.clear();
    }
};

struct IGMPParser
{
    IGMPType type;

    IGMPV1V2Msg v1v2Msg;
    IGMPV3Query v3Query;
    IGMPV3Report v3Report;
    
    bool isValid;

    IGMPParser()
    {
        Clear();
    }

    void Clear(void)
    {
        v1v2Msg.Clear();
        v3Query.Clear();
        v3Report.Clear();

        isValid =false;
    }


    bool IsEqual(const IGMPParser &pOther)
    {
        if(isValid == pOther.isValid)
        {
            return true;
        }
        else
        {
            return false;
        }
    }

    Status_t Parse(
        const uint8_t *const pIGMPPayload, uint32_t igmpPayloadLen);
};



#endif