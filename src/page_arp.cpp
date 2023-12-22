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
#include "data.h"


#define COL_IDX_ID 0
#define COL_IDX_IP 1
#define COL_IDX_MAC 2
#define COL_IDX_REQ_CNT 3
#define COL_IDX_RESP_CNT 4
#define COL_IDX_AGE 5

PageARP::PageARP(WINDOW *pWin, Data &data) : PageBase(pWin, data, "ARP")
{
    SetColumn(COL_IDX_ID, "", "Id", 2, AlignRight);
    SetColumn(COL_IDX_IP, "Requested IP", "Requester IP", (IPV4_MAX_STR_LEN-1), AlignLeft);
    SetColumn(COL_IDX_MAC, "", "Response MAC", (MAC_ADDRESS_STR_LEN-1), AlignLeft);
    
    SetColumn(COL_IDX_REQ_CNT, "Req", "Count", 8, AlignRight);
    SetColumn(COL_IDX_RESP_CNT, "Resp", "Count", 8, AlignRight);
    SetColumn(COL_IDX_AGE, "Req Age (s)", "Resp Age (s)", 13, AlignRight);
}


void PageARP::DrawData()
{
    GetData().ARP.Lock();

    ClearData();
    
    uint32_t row = 0;
    
    char tmpStr[32];

    for(uint32_t i = GetData().ARP.SelectedIdx(); i < GetData().ARP.size(); i++)
    {
        ARPEntry arpEntry = GetData().ARP[i];

        SetCellColor(row, COL_IDX_ID, THEME_COLOR_HEADER_FG, THEME_COLOR_PRIMARY_BG);
        SetData(row, COL_IDX_ID, std::to_string(i));

        uint64_t nowUS = getTimeUS();
        uint32_t requestAgeS  = (arpEntry.lastRequestTimeUS == 0) ? 0:
            (nowUS - arpEntry.lastRequestTimeUS) /1000000ull;

        uint32_t responseAgeS  = (arpEntry.lastResponseTimeUS == 0) ? 0:
            (nowUS - arpEntry.lastResponseTimeUS) /1000000ull;

        if(requestAgeS > 5)
        {
            SetCellColor(row, COL_IDX_IP, THEME_COLOR_OLD_FG, THEME_COLOR_PRIMARY_BG);
            SetCellColor(row+1, COL_IDX_IP, THEME_COLOR_OLD_FG, THEME_COLOR_PRIMARY_BG);
            SetCellColor(row, COL_IDX_MAC, THEME_COLOR_OLD_FG, THEME_COLOR_PRIMARY_BG);
            SetCellColor(row, COL_IDX_REQ_CNT, THEME_COLOR_OLD_FG, THEME_COLOR_PRIMARY_BG);
            SetCellColor(row, COL_IDX_RESP_CNT, THEME_COLOR_OLD_FG, THEME_COLOR_PRIMARY_BG);
            SetCellColor(row, COL_IDX_AGE, THEME_COLOR_OLD_FG, THEME_COLOR_PRIMARY_BG);
            SetCellColor(row+1, COL_IDX_AGE, THEME_COLOR_OLD_FG, THEME_COLOR_PRIMARY_BG);
        }
        else
        {
            SetCellColor(row, COL_IDX_IP, THEME_COLOR_NORMAL_FG, THEME_COLOR_PRIMARY_BG);
            SetCellColor(row+1, COL_IDX_IP, THEME_COLOR_NORMAL_FG, THEME_COLOR_PRIMARY_BG);
            SetCellColor(row, COL_IDX_MAC, THEME_COLOR_NORMAL_FG, THEME_COLOR_PRIMARY_BG);
            SetCellColor(row, COL_IDX_REQ_CNT, THEME_COLOR_NORMAL_FG, THEME_COLOR_PRIMARY_BG);
            SetCellColor(row, COL_IDX_RESP_CNT, THEME_COLOR_NORMAL_FG, THEME_COLOR_PRIMARY_BG);
            SetCellColor(row, COL_IDX_AGE, THEME_COLOR_NORMAL_FG, THEME_COLOR_PRIMARY_BG);
            SetCellColor(row+1, COL_IDX_AGE, THEME_COLOR_NORMAL_FG, THEME_COLOR_PRIMARY_BG);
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

    SetColor(THEME_COLOR_HEADER_FG, THEME_COLOR_PRIMARY_BG);
    mvwprintw(m_pWin, PAGE_INPUT_ROW, PAGE_INPUT_COL, "[C]lear data");

    GetData().ARP.Unlock();
}


bool PageARP::OnKeyPress(int ch) 
{
    switch(ch)
    {
        case KEY_PPAGE:
        GetData().ARP.PageUp();
        return true;
        break;

        case KEY_NPAGE:
        GetData().ARP.PageDown();
        return true;
        break;

        case KEY_UP:
        GetData().ARP.LineUp();
        return true;
        break;

        case KEY_DOWN:
        GetData().ARP.LineDown();
        return true;
        break;

        case 'c':
        case 'C':
        GetData().ARP.clear();
        return true;
        break;

        default:
        break;
    }
    
    return false;
}
