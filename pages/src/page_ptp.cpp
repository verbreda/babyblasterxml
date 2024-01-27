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


#define COL_IDX_ID 0
#define COL_IDX_IP 1
#define COL_IDX_MAC 2
#define COL_IDX_REQ_CNT 3
#define COL_IDX_RESP_CNT 4
#define COL_IDX_AGE 5


static const std::string g_colHeaders[6][2] =
{
    {"", "Id"},
    {"Requested IP", "Requester IP"},
    {"Response MAC", ""},
    {"Req", "Count"},
    {"Resp", "Count"},
    {"Req Age (s)", "Resp Age (s)"}
};

static const uint32_t g_colWidths[6] =
{
    2,
    (IPV4_MAX_STR_LEN-1),
    (MAC_ADDRESS_STR_LEN-1),
    8,
    8,
    13
};

static const Align g_colAlign[6] =
{
    AlignRight,
    AlignLeft,
    AlignLeft,
    AlignRight,
    AlignRight,
    AlignRight
};


PagePTP::PagePTP(WINDOW *pWin, uint32_t rows, uint32_t cols, Data &data) : 
    PageBase(pWin, rows, cols, data, "PTP"), TableDef(data.Config, SUBPAGE_HEADER_ROW, rows-6, cols)
{
}


uint32_t PagePTP::GetColumnWidth(uint32_t colIdx)
{
    return g_colWidths[colIdx];
}

Align PagePTP::GetColumnAlignment(uint32_t colIdx)
{
    return g_colAlign[colIdx];
}

std::string PagePTP::GetColumnHeader1(uint32_t colIdx)
{
    return g_colHeaders[colIdx][0];
}

std::string PagePTP::GetColumnHeader2(uint32_t colIdx)
{
    return g_colHeaders[colIdx][1];
}

uint32_t PagePTP::GetColumnCount(void)
{
    return 6;
}

uint32_t PagePTP::GetHeaderCount(void)
{
    return 2;
}


uint32_t PagePTP::GetRowsPerEntry(void)
{
    return 2;
}

uint32_t PagePTP::GetRowCount(void)
{
    return 0; //GetData().ARP.size();
}

void PagePTP::DrawHeaders()
{
    //GetData().ARP.Lock();
    TableDef::DrawHeaders(m_pWin);
   // GetData().ARP.Unlock();
}


void PagePTP::Resize(uint32_t rows, uint32_t cols)
{
    PageBase::Resize(rows, cols);
    TableDef::SetSize(rows-5, cols);
}

std::string PagePTP::GetCellStringData(uint32_t entryIdx, uint32_t line, uint32_t col)
{
    std::string str = "";

        
    if(line == 0)
    {
        switch(col)
        {
            default:
            break;
        };
    }
    else
    {
        switch(col)
        {
            
            default:
            break;
        };
    }

    return str;
}

ThemeColor PagePTP::GetCellForeColor(uint32_t entryIdx, uint32_t line, uint32_t col)
{
    if(col == 0)
    {
        return THEME_COLOR_HEADER_FG;
    }
    else
    {
        
    }

    return THEME_COLOR_HEADER_FG;
}


void PagePTP::DrawData()
{
    //GetData().ARP.Lock();
    TableDef::DrawData(m_pWin);
    //GetData().ARP.Unlock();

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


int32_t PagePTP::GetSelectedIdx(void)
{
    return (int32_t)GetData().ARP.SelectedIdx();
}
