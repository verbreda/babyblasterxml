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

#include "ptpdata.h"
#include "mac_address.h"
#include "ipv4_address.h"
#include <vector>
#include <mutex>
#include "ptp_parser.h"
#include <cstring>


PTPData::PTPData()
{

}

void PTPData::Clear()
{
    m_mutex.lock();
    m_announces.clear();
    m_pdelays.clear();
    m_syncs.clear();
    m_mutex.unlock();
}

void PTPData::Lock()
{
    m_mutex.lock();
}

void PTPData::Unlock()
{
    m_mutex.unlock();
}

void PTPData::addOrUpdateV2Announce(PTPParser ptpData)
{
    for(size_t i = 0; i < m_announces.size(); i++)
    {
        PTPAnnounceData_t *pAnn = &m_announces[i];

        if(
            (pAnn->lastMsg.v2.hdr.domainNo == 
                ptpData.v2.hdr.domainNo) &&
            (pAnn->lastMsg.v2.hdr.clockId == ptpData.v2.hdr.clockId) &&
            (pAnn->lastMsg.v2.announce.gmClockIdentity == ptpData.v2.announce.gmClockIdentity) )
        {
            //Check and update sequence number
            if(pAnn->lastMsg.v2.hdr.seqId + 1 != ptpData.v2.hdr.seqId)
            {
                pAnn->seqNoErrors++;
            }

            memcpy(&pAnn->lastMsg, &ptpData, sizeof(PTPParser));
            pAnn->msgCnt++;

            return;
        }
    }

    PTPAnnounceData_t ann;
    memcpy(&ann.lastMsg, &ptpData, sizeof(PTPParser));
    ann.seqNoErrors = 0;
    ann.msgCnt = 1;
    m_announces.push_back(ann);
}

void PTPData::addOrUpdateV2PdelayReq(PTPParser ptpData)
{
    for(size_t i = 0; i < m_pdelays.size(); i++)
    {
        PTPPdelayData_t *pEntry = &m_pdelays[i];

        if(
            (pEntry->lastReq.v2.hdr.domainNo == 
                ptpData.v2.hdr.domainNo) &&
            (pEntry->lastReq.v2.hdr.clockId == ptpData.v2.hdr.clockId))
        {
            //Check and update sequence number
            if(pEntry->lastReq.v2.hdr.seqId + 1 != ptpData.v2.hdr.seqId)
            {
                pEntry->reqSeqNoErrors++;
            }

            memcpy(&pEntry->lastReq, &ptpData, sizeof(PTPParser));
            pEntry->reqCnt++;
        }
        return;
    }

    PTPPdelayData_t newEntry;
    memcpy(&newEntry.lastReq, &ptpData, sizeof(PTPParser));
    newEntry.reqCnt = 1;
    newEntry.respCnt = 0;
    newEntry.fupCnt = 0;
    newEntry.reqSeqNoErrors = 0;
    newEntry.respSeqNoErrors = 0;
    newEntry.respFupSeqNoErrors = 0;
    
    m_pdelays.push_back(newEntry);
}

void PTPData::addOrUpdateV2PdelayResp(PTPParser ptpData)
{
    for(size_t i = 0; i < m_pdelays.size(); i++)
    {
        PTPPdelayData_t *pEntry = &m_pdelays[i];

        if(
            (pEntry->lastReq.v2.hdr.domainNo == 
                ptpData.v2.hdr.domainNo) &&
            (pEntry->lastReq.v2.hdr.clockId == 
                ptpData.v2.pDlyRsp.requestingPortId.clockId))
        {
            //Check and update sequence number
            if(pEntry->lastResp.v2.hdr.seqId + 1 != ptpData.v2.hdr.seqId)
            {
                pEntry->respSeqNoErrors++;
            }

            memcpy(&pEntry->lastResp, &ptpData, sizeof(PTPParser));
            pEntry->respCnt++;
            return;
        }
    }
    

}

void PTPData::addOrUpdateV2PdelayRespFup(PTPParser ptpData)
{
    for(size_t i = 0; i < m_pdelays.size(); i++)
    {
        PTPPdelayData_t *pEntry = &m_pdelays[i];

        if(
            (pEntry->lastReq.v2.hdr.domainNo == 
                ptpData.v2.hdr.domainNo) &&
            (pEntry->lastReq.v2.hdr.clockId ==
                ptpData.v2.pDlyRsp.requestingPortId.clockId))
        {
            //Check and update sequence number
            if(pEntry->lastResp.v2.hdr.seqId + 1 != ptpData.v2.hdr.seqId)
            {
                pEntry->respFupSeqNoErrors++;
            }

            memcpy(&pEntry->lastResp, &ptpData, sizeof(PTPParser));
            pEntry->fupCnt++;
            return;
        }
    }
}

void PTPData::addOrUpdateV2Sync(PTPParser ptpData)
{
    for(size_t i = 0; i < m_syncs.size(); i++)
    {
        PTPSyncData_t *pEntry = &m_syncs[i];

        if(
            (pEntry->lastSync.v2.hdr.domainNo == 
                ptpData.v2.hdr.domainNo) &&
            (pEntry->lastSync.v2.hdr.clockId ==
                ptpData.v2.hdr.clockId))
        {
            //Check and update sequence number
            if(pEntry->lastSync.v2.hdr.seqId + 1 != ptpData.v2.hdr.seqId)
            {
                pEntry->syncSeqNoErrors++;
            }

            memcpy(&pEntry->lastSync, &ptpData, sizeof(PTPParser));
            pEntry->syncCnt++;
            return;
        }
    }

    PTPSyncData_t newEntry;
    memcpy(&newEntry.lastSync, &ptpData, sizeof(PTPParser));
    newEntry.syncCnt = 1;
    newEntry.fupCnt = 0;
    newEntry.syncSeqNoErrors = 0;
    newEntry.fupSeqNoErrors = 0;
    
    m_syncs.push_back(newEntry);
}

void PTPData::addOrUpdateV2Fup(PTPParser ptpData)
{
    for(size_t i = 0; i < m_syncs.size(); i++)
    {
        PTPSyncData_t *pEntry = &m_syncs[i];

        if(
            (pEntry->lastSync.v2.hdr.domainNo == 
                ptpData.v2.hdr.domainNo) &&
            (pEntry->lastSync.v2.hdr.clockId == 
                ptpData.v2.hdr.clockId))
        {
            //Check and update sequence number
            if(pEntry->lastSync.v2.hdr.seqId != ptpData.v2.hdr.seqId)
            {
                pEntry->fupSeqNoErrors++;
            }

            memcpy(&pEntry->lastFup, &ptpData, sizeof(PTPParser));
            pEntry->fupCnt++;
            return;
        }
    }
}

void PTPData::AddMessage(PTPParser ptpData)
{
    m_mutex.lock();

    if(ptpData.versionPTP == 2)
    {
        switch(ptpData.v2.hdr.msgType)
        {
            case PTP_V2_MSG_TYPE_ANNOUNCE:
            addOrUpdateV2Announce(ptpData);
            break;

            case PTP_V2_MSG_TYPE_PDLY_REQ:
            addOrUpdateV2PdelayReq(ptpData);
            break;

            case PTP_V2_MSG_TYPE_PDLY_RSP:
            addOrUpdateV2PdelayResp(ptpData);
            break;

            case PTP_V2_MSG_TYPE_PDLY_RSP_FUP:
            addOrUpdateV2PdelayRespFup(ptpData);
            break;

            case PTP_V2_MSG_TYPE_SYNC:
            addOrUpdateV2Sync(ptpData);
            break;

            case PTP_V2_MSG_TYPE_FUP:
            addOrUpdateV2Fup(ptpData);
            break;

            default:
            break;
        }
    }

    m_mutex.unlock();
}
