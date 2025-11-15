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

#ifndef PTP_DATA_H
#define PTP_DATA_H

#include "mac_address.h"
#include "ipv4_address.h"
#include <vector>
#include <mutex>
#include "ptp_parser.h"
#include "constants.h"

typedef struct PTPAnnounceData_s
{
    PTPParser lastMsg;

    uint32_t seqNoErrors;
    uint32_t msgCnt;

} PTPAnnounceData_t;


typedef struct PTPPdelayData_s
{
    PTPParser lastReq;
    PTPParser lastResp;
    PTPParser lastRespFup;

    double calcPdelay;
    double calcRateRatio;

    uint32_t reqCnt;
    uint32_t respCnt;
    uint32_t fupCnt;

    uint32_t reqSeqNoErrors;
    uint32_t respSeqNoErrors;
    uint32_t respFupSeqNoErrors;
    
} PTPPdelayData_t;


typedef struct PTPSyncData_s
{
    PTPParser lastSync;
    PTPParser lastFup;

    uint32_t syncSeqNoErrors;
    uint32_t fupSeqNoErrors;

    uint32_t syncCnt;
    uint32_t fupCnt;
} PTPSyncData_t;



class PTPData
{
    std::mutex m_mutex;

    std::vector<PTPAnnounceData_t> m_announces;
    std::vector<PTPPdelayData_t> m_pdelays;
    std::vector<PTPSyncData_t> m_syncs;
    
    public:
    PTPData();

    void Lock();
    void Unlock();
    void AddMessage(PTPParser ptpData);
    void Clear();

    std::vector<PTPAnnounceData_t> Announces() { return m_announces; }
    std::vector<PTPPdelayData_t> Pdelays() { return m_pdelays; }
    std::vector<PTPSyncData_t> Syncs() { return m_syncs; }

    private:
    void addOrUpdateV2Announce(PTPParser ptpData);
    void addOrUpdateV2PdelayReq(PTPParser ptpData);
    void addOrUpdateV2PdelayResp(PTPParser ptpData);
    void addOrUpdateV2PdelayRespFup(PTPParser ptpData);
    void addOrUpdateV2Sync(PTPParser ptpData);
    void addOrUpdateV2Fup(PTPParser ptpData);
};

#endif