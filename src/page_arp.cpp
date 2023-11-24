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
#include "page_arp.h"
#include "page_arp.h"
#include "streamlist.h"


#define COL_IDX_ID 0
#define COL_IDX_IP 1
#define COL_IDX_MAC 2
#define COL_IDX_REQ_CNT 3
#define COL_IDX_RESP_CNT 4
#define COL_IDX_AGE 5

PageARP::PageARP(WINDOW *pWin, ARPData *pARPData) : PageBase(pWin, "ARP")
{
    m_pARPData = pARPData;

    SetColumn(COL_IDX_ID, "", "Id", 2, AlignRight);
    SetColumn(COL_IDX_IP, "Requested IP", "Requester IP", (IPV4_MAX_STR_LEN-1), AlignLeft);
    SetColumn(COL_IDX_MAC, "", "Response MAC", (MAC_ADDRESS_STR_LEN-1), AlignLeft);
    
    SetColumn(COL_IDX_REQ_CNT, "Req", "Count", 8, AlignRight);
    SetColumn(COL_IDX_RESP_CNT, "Resp", "Count", 8, AlignRight);
    SetColumn(COL_IDX_AGE, "Req Age (s)", "Resp Age (s)", 13, AlignRight);
}


void PageARP::DrawData()
{
    m_pARPData->Lock();

    ClearData();
    
    uint32_t row = 0;
    
    char tmpStr[32];

    for(uint32_t i = m_pARPData->SelectedIdx(); i < m_pARPData->size(); i++)
    {
        ARPEntry arpEntry = m_pARPData->at(i);

        SetCellColor(row, COL_IDX_ID, HEADER_FG_COLOR, HEADER_BG_COLOR);
        SetData(row, COL_IDX_ID, std::to_string(i));

        uint64_t nowUS = getTimeUS();
        uint32_t requestAgeS  = (arpEntry.lastRequestTimeUS == 0) ? 0:
            (nowUS - arpEntry.lastRequestTimeUS) /1000000ull;

        uint32_t responseAgeS  = (arpEntry.lastResponseTimeUS == 0) ? 0:
            (nowUS - arpEntry.lastResponseTimeUS) /1000000ull;

        if(requestAgeS > 5)
        {
            SetCellColor(row, COL_IDX_IP, OLD_FG_COLOR, OLD_BG_COLOR);
            SetCellColor(row+1, COL_IDX_IP, OLD_FG_COLOR, OLD_BG_COLOR);
            SetCellColor(row, COL_IDX_MAC, OLD_FG_COLOR, OLD_BG_COLOR);
            SetCellColor(row, COL_IDX_REQ_CNT, OLD_FG_COLOR, OLD_BG_COLOR);
            SetCellColor(row, COL_IDX_RESP_CNT, OLD_FG_COLOR, OLD_BG_COLOR);
            SetCellColor(row, COL_IDX_AGE, OLD_FG_COLOR, OLD_BG_COLOR);
            SetCellColor(row+1, COL_IDX_AGE, OLD_FG_COLOR, OLD_BG_COLOR);
        }
        else
        {
            SetCellColor(row, COL_IDX_IP, NORMAL_FG_COLOR, NORMAL_BG_COLOR);
            SetCellColor(row+1, COL_IDX_IP, NORMAL_FG_COLOR, NORMAL_BG_COLOR);
            SetCellColor(row, COL_IDX_MAC, NORMAL_FG_COLOR, NORMAL_BG_COLOR);
            SetCellColor(row, COL_IDX_REQ_CNT, NORMAL_FG_COLOR, NORMAL_BG_COLOR);
            SetCellColor(row, COL_IDX_RESP_CNT, NORMAL_FG_COLOR, NORMAL_BG_COLOR);
            SetCellColor(row, COL_IDX_AGE, NORMAL_FG_COLOR, NORMAL_BG_COLOR);
            SetCellColor(row+1, COL_IDX_AGE, NORMAL_FG_COLOR, NORMAL_BG_COLOR);
        }

        arpEntry.requestedIP.ToString(tmpStr);
        SetData(row, COL_IDX_IP, std::string(tmpStr));

        arpEntry.requesterIP.ToString(tmpStr);
        SetData(row+1, COL_IDX_IP, std::string(tmpStr));
        
        sprintf(tmpStr, "%*u", ColumnWidth(COL_IDX_REQ_CNT), arpEntry.requestCount);
        SetData(row, COL_IDX_REQ_CNT, std::string(tmpStr));

        sprintf(tmpStr, "%*u", ColumnWidth(COL_IDX_AGE), requestAgeS);
        SetData(row, COL_IDX_AGE, std::string(tmpStr));

        if(arpEntry.responseValid)
        {
            arpEntry.responseMAC.ToString(tmpStr);
            SetData(row, COL_IDX_MAC, std::string(tmpStr));

            sprintf(tmpStr, "%*u", ColumnWidth(COL_IDX_RESP_CNT), arpEntry.responseCount);
            SetData(row, COL_IDX_RESP_CNT, std::string(tmpStr));

            sprintf(tmpStr, "%*u", ColumnWidth(COL_IDX_AGE), responseAgeS);
            SetData(row+1, COL_IDX_AGE, std::string(tmpStr));
        }

        row += 2;
        
        if(row >= RowCount()-1)
        {
            break;
        }
    }

    PageBase::TableDef::DrawData(m_pWin);

    setcolor(m_pWin, HEADER_FG_COLOR, HEADER_BG_COLOR);
    mvwprintw(m_pWin, PAGE_INPUT_ROW, PAGE_INPUT_COL, "[C]lear data");

    m_pARPData->Unlock();
}


bool PageARP::OnKeyPress(int ch) 
{
    switch(ch)
    {
        case KEY_PPAGE:
        m_pARPData->PageUp();
        return true;
        break;

        case KEY_NPAGE:
        m_pARPData->PageDown();
        return true;
        break;

        case KEY_UP:
        m_pARPData->LineUp();
        return true;
        break;

        case KEY_DOWN:
        m_pARPData->LineDown();
        return true;
        break;

        case 'c':
        case 'C':
        m_pARPData->clear();
        return true;
        break;

        default:
        break;
    }
    
    return false;
}
