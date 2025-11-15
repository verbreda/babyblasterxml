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

#include "draw_common.h"
#include "page_ptp.h"
#include "data.h"

#define SECTION_ROW_COUNT  ((m_pageRows-4)/3)

#define ANNOUNCE_SECTION_START_ROW  (2)
#define PDELAY_SECTION_START_ROW    (ANNOUNCE_SECTION_START_ROW + SECTION_ROW_COUNT)
#define SYNC_SECTION_START_ROW      (PDELAY_SECTION_START_ROW + SECTION_ROW_COUNT)

PagePTP::PagePTP(WINDOW *pWin, uint32_t rows, uint32_t cols, Data &data) : 
    PageBase(pWin, rows, cols, data, "PTP")
{
    m_annTableDef.AddCol("", "Src Clock ID", 16, AlignLeft);
    m_annTableDef.AddCol("", "SPort", 5, AlignLeft);
    //m_annTableDef.AddCol("GMClkID", 16, AlignLeft);
    m_annTableDef.AddCol("Prio1", "Prio2", 5, AlignRight);
    m_annTableDef.AddCol("Cnt", "SeqErr", 8, AlignRight);

    m_pdelayTableDef.AddCol("Req Clock ID", "Resp Clock ID", 16, AlignLeft);
    m_pdelayTableDef.AddCol("Req Rcpt TS", "Rsp Origin TS", 18, AlignLeft);
    m_pdelayTableDef.AddCol("Req Cnt", "Req Err", 9, AlignRight);
    m_pdelayTableDef.AddCol("Rsp Cnt", "Rsp Err", 9, AlignRight);
    m_pdelayTableDef.AddCol("Fup Cnt", "Fup Err", 9, AlignRight);
    

    m_syncTableDef.AddCol("", "Src ClkID", 16, AlignLeft);
    m_syncTableDef.AddCol("", "OriginTS", 18, AlignLeft);
    m_syncTableDef.AddCol("Sync Cnt", "Sync Err", 9, AlignRight);
    m_syncTableDef.AddCol("Fup Cnt", " Fup Err", 9, AlignRight);
    
}


void PagePTP::DrawHeaders()
{

    SetThemeColor(THEME_COLOR_HIGHLIGHTED_FG, THEME_COLOR_PRIMARY_BG);
    mvwprintw(m_pWin, 1, m_pageCols-20, "WORK IN PROGRESS");

    SetThemeColor(THEME_COLOR_HEADER_FG, THEME_COLOR_PRIMARY_BG);

    mvwprintw(m_pWin, ANNOUNCE_SECTION_START_ROW, COL_S, "Announces (v2 and AS only)");
    m_annTableDef.DrawHeaderRow(m_pWin, ANNOUNCE_SECTION_START_ROW+1);

    SetThemeColor(THEME_COLOR_HEADER_FG, THEME_COLOR_PRIMARY_BG);
    mvwprintw(m_pWin, PDELAY_SECTION_START_ROW, COL_S, "Peer Delays (v2 and AS only)");
    m_pdelayTableDef.DrawHeaderRow(m_pWin, PDELAY_SECTION_START_ROW+1);

    SetThemeColor(THEME_COLOR_HEADER_FG, THEME_COLOR_PRIMARY_BG);
    mvwprintw(m_pWin, SYNC_SECTION_START_ROW, COL_S, "Syncs (v2 and AS only)");
    m_syncTableDef.DrawHeaderRow(m_pWin, SYNC_SECTION_START_ROW+1);
}


void PagePTP::Resize(uint32_t rows, uint32_t cols)
{
    PageBase::Resize(rows, cols);
}


void PagePTP::DrawData()
{
    SetThemeColor(THEME_COLOR_NORMAL_FG, THEME_COLOR_PRIMARY_BG);

    uint32_t dataRow = ANNOUNCE_SECTION_START_ROW + 4;

    for(size_t i = 0; i < GetData().PTP.Announces().size(); i++)
    {
        PTPAnnounceData_t entry = GetData().PTP.Announces()[i];
        
        m_annTableDef.ClrData();
        m_annTableDef.SetData(0, entry.lastMsg.v2.hdr.clockId.ToString());
        m_annTableDef.SetData(1, std::to_string(entry.lastMsg.v2.hdr.srcPortId));
        m_annTableDef.SetData(2, std::to_string(entry.lastMsg.v2.announce.priority1));
        m_annTableDef.SetData(3, std::to_string(entry.msgCnt));

        m_annTableDef.DrawDataRow(m_pWin, dataRow);
        dataRow++;

        m_annTableDef.ClrData();
        m_annTableDef.SetData(2, std::to_string(entry.lastMsg.v2.announce.priority2));
        m_annTableDef.SetData(3, std::to_string(entry.seqNoErrors));

        m_annTableDef.DrawDataRow(m_pWin, dataRow);

        dataRow++;
        
    }

    dataRow = PDELAY_SECTION_START_ROW + 4;

    for(size_t i = 0; i < GetData().PTP.Pdelays().size(); i++)
    {
        PTPPdelayData_t entry = GetData().PTP.Pdelays()[i];

        m_pdelayTableDef.ClrData();
        m_pdelayTableDef.SetData(0, entry.lastReq.v2.hdr.clockId.ToString());
        m_pdelayTableDef.SetData(1, std::to_string(entry.lastResp.v2.pDlyRsp.requestRcptTimestampS));

        m_pdelayTableDef.SetData(2, std::to_string(entry.reqCnt));
        m_pdelayTableDef.SetData(3, std::to_string(entry.respCnt));
        m_pdelayTableDef.SetData(4, std::to_string(entry.respCnt));
        m_pdelayTableDef.DrawDataRow(m_pWin, dataRow);
        dataRow++;

        m_pdelayTableDef.ClrData();
        m_pdelayTableDef.SetData(0, entry.lastResp.v2.hdr.clockId.ToString());
        m_pdelayTableDef.SetData(1, std::to_string(entry.lastRespFup.v2.pDlyRspFup.responseOriginTimestampS));

        m_pdelayTableDef.SetData(2, std::to_string(entry.reqSeqNoErrors));
        m_pdelayTableDef.SetData(3, std::to_string(entry.respSeqNoErrors));
        m_pdelayTableDef.SetData(4, std::to_string(entry.respFupSeqNoErrors));
        
        m_pdelayTableDef.DrawDataRow(m_pWin, dataRow);
        dataRow++;
        
    }

    dataRow = SYNC_SECTION_START_ROW + 4;

    for(size_t i = 0; i < GetData().PTP.Syncs().size(); i++)
    {
        PTPSyncData_t entry = GetData().PTP.Syncs()[i];
        
        m_syncTableDef.ClrData();
        m_syncTableDef.SetData(0, entry.lastSync.v2.hdr.clockId.ToString());
        m_syncTableDef.SetData(1, std::to_string(entry.lastSync.v2.fup.preciseOriginTimestampS));

        m_syncTableDef.SetData(2, std::to_string(entry.syncCnt));
        m_syncTableDef.SetData(3, std::to_string(entry.fupCnt));


        m_syncTableDef.DrawDataRow(m_pWin, dataRow);
        dataRow++;

        m_syncTableDef.ClrData();
        m_syncTableDef.SetData(2, std::to_string(entry.syncSeqNoErrors));
        m_syncTableDef.SetData(3, std::to_string(entry.fupSeqNoErrors));

        m_syncTableDef.DrawDataRow(m_pWin, dataRow);
        dataRow++;
    }


    SetThemeColor(THEME_COLOR_HEADER_FG, THEME_COLOR_PRIMARY_BG);
    mvwprintw(m_pWin, GetInputRow(), PAGE_INPUT_COL, "[C]lear data");
}


bool PagePTP::OnKeyPress(int ch) 
{
    switch(ch)
    {
        case KEY_PPAGE:
        //GetData().ARP.PageUp();
        return true;
        break;

        case KEY_NPAGE:
        //GetData().ARP.PageDown();
        return true;
        break;

        case KEY_UP:
        //GetData().ARP.LineUp();
        return true;
        break;

        case KEY_DOWN:
        //GetData().ARP.LineDown();
        return true;
        break;

        case 'C':
        //GetData().ARP.clear();
        return true;
        break;

        default:
        break;
    }
    
    return false;
}

