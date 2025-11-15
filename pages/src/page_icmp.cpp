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
#include "page_icmp.h"
#include "data.h"


#define COL_IDX_ID 0
#define COL_IDX_IP 1
#define COL_IDX_MAC 2
#define COL_IDX_REQ_CNT 3
#define COL_IDX_RESP_CNT 4

#define COL_CNT 4

static const std::string g_colHeaders[COL_CNT][2] =
{
    {"", "Id"},
    {"Requested IP", "Requester IP"},
    {"Req", "Count"},
    {"Resp", "Count"}
};

static const uint32_t g_colWidths[COL_CNT] =
{
    2,
    (IPV4_MAX_STR_LEN-1),
    8,
    8
};

static const Align g_colAlign[COL_CNT] =
{
    AlignRight,
    AlignLeft,
    AlignRight,
    AlignRight
};


PageICMP::PageICMP(WINDOW *pWin, uint32_t rows, uint32_t cols, Data &data) : 
    PageBase(pWin, rows, cols, data, "ICMP"), TableDef(data.Config, SUBPAGE_HEADER_ROW, rows-6, cols)
{
}


uint32_t PageICMP::GetColumnWidth(uint32_t colIdx)
{
    return g_colWidths[colIdx];
}

Align PageICMP::GetColumnAlignment(uint32_t colIdx)
{
    return g_colAlign[colIdx];
}

std::string PageICMP::GetColumnHeader1(uint32_t colIdx)
{
    return g_colHeaders[colIdx][0];
}

std::string PageICMP::GetColumnHeader2(uint32_t colIdx)
{
    return g_colHeaders[colIdx][1];
}

uint32_t PageICMP::GetColumnCount(void)
{
    return COL_CNT;
}

uint32_t PageICMP::GetHeaderCount(void)
{
    return 2;
}


uint32_t PageICMP::GetRowsPerEntry(void)
{
    return 2;
}

uint32_t PageICMP::GetRowCount(void)
{
    return GetData().ICMP.size();
}

void PageICMP::DrawHeaders()
{
    GetData().ICMP.Lock();
    TableDef::DrawHeaders(m_pWin);
    GetData().ICMP.Unlock();
}


void PageICMP::Resize(uint32_t rows, uint32_t cols)
{
    PageBase::Resize(rows, cols);
    TableDef::SetSize(rows-5, cols);
}

std::string PageICMP::GetCellStringData(uint32_t entryIdx, uint32_t line, uint32_t col)
{
    std::string str = "";
    
    ICMPEntry icmpEntry = GetData().ICMP[entryIdx];

        
    if(line == 0)
    {
        switch(col)
        {
            case COL_IDX_ID:
            str = std::to_string(entryIdx);
            break;

            case COL_IDX_IP:
            str = icmpEntry.requestedIP.ToString();
            break;
            case COL_IDX_REQ_CNT:
            str = std::to_string(icmpEntry.requestCount);
            break;
            case COL_IDX_RESP_CNT:
            str = std::to_string(icmpEntry.responseCount);
            break;
            default:
            break;
        };
    }
    else
    {
        switch(col)
        {
            case COL_IDX_IP:
            str = icmpEntry.requesterIP.ToString();
            break;
            
            default:
            break;
        };
    }

    return str;
}

ThemeColor PageICMP::GetCellForeColor(uint32_t entryIdx, uint32_t line, uint32_t col)
{
    if(col == 0)
    {
        return THEME_COLOR_HEADER_FG;
    }
    else
    {
        //ICMPEntry icmpEntry = GetData().ICMP[entryIdx];
        //TODO
    }

    return THEME_COLOR_NORMAL_FG;
}


void PageICMP::DrawData()
{
    GetData().ICMP.Lock();
    TableDef::DrawData(m_pWin);
    GetData().ICMP.Unlock();

    SetThemeColor(THEME_COLOR_HEADER_FG, THEME_COLOR_PRIMARY_BG);
    mvwprintw(m_pWin, GetInputRow(), PAGE_INPUT_COL, "[C]lear data");
}


bool PageICMP::OnKeyPress(int ch) 
{
    switch(ch)
    {
        case KEY_PPAGE:
        GetData().ICMP.PageUp();
        return true;
        break;

        case KEY_NPAGE:
        GetData().ICMP.PageDown();
        return true;
        break;

        case KEY_UP:
        GetData().ICMP.LineUp();
        return true;
        break;

        case KEY_DOWN:
        GetData().ICMP.LineDown();
        return true;
        break;

        case 'C':
        GetData().ICMP.clear();
        return true;
        break;

        default:
        break;
    }
    
    return false;
}


int32_t PageICMP::GetSelectedIdx(void)
{
    return (int32_t)GetData().ICMP.SelectedIdx();
}
