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
#include "page_igmp.h"
#include "data.h"


#define COL_IDX_ID 0
#define COL_ID_WIDTH 2

#define COL_IDX_TYPE 1
#define COL_TYPE_WIDTH 10

#define COL_IDX_IP 2
#define COL_IP_WIDTH (IPV4_MAX_STR_LEN-1)

#define COL_IDX_GROUP_IP 3
#define COL_GROUP_IP_WIDTH (IPV4_MAX_STR_LEN-1)

#define COL_IDX_CNT 4
#define COL_CNT_WIDTH 4

#define COL_IDX_AGE 5
#define COL_AGE_WIDTH 4


static const std::string g_colHeaders[6][2] =
{
    {"", "Id"},
    {"", "Type"},
    {"Src IP", "Dst IP"},
    {"", "Group IP"},
    {"", "Count"},
    {"Age", "(s)"}
};

static const uint32_t g_colWidths[6] =
{
    COL_ID_WIDTH,
    COL_TYPE_WIDTH,
    COL_IP_WIDTH,
    COL_GROUP_IP_WIDTH,
    COL_CNT_WIDTH,
    COL_AGE_WIDTH
};


static const Align g_colAlign[6] =
{
    AlignRight,
    AlignRight,
    AlignLeft,
    AlignLeft,
    AlignRight,
    AlignRight
};


PageIGMP::PageIGMP(WINDOW *pWin, uint32_t rows, uint32_t cols, Data &data) : 
    PageBase(pWin, rows, cols, data, "IGMP"), 
    TableDef(data.Config, rows-5, cols)
{
}



void PageIGMP::Resize(uint32_t rows, uint32_t cols)
{
    PageBase::Resize(rows, cols);
    TableDef::SetSize(rows-5, cols);
}

uint32_t PageIGMP::GetColumnWidth(uint32_t colIdx)
{
    return g_colWidths[colIdx];
}

Align PageIGMP::GetColumnAlignment(uint32_t colIdx)
{
    return g_colAlign[colIdx];
}

std::string PageIGMP::GetColumnHeader1(uint32_t colIdx)
{
    return g_colHeaders[colIdx][0];
}

std::string PageIGMP::GetColumnHeader2(uint32_t colIdx)
{
    return g_colHeaders[colIdx][1];
}

uint32_t PageIGMP::GetColumnCount(void)
{
    return 6;
}

uint32_t PageIGMP::GetHeaderCount(void)
{
    return 2;
}


uint32_t PageIGMP::GetRowsPerEntry(void)
{
    return 2;
}

uint32_t PageIGMP::GetRowCount(void)
{
    return GetData().IGMP.size();
}

void PageIGMP::DrawHeaders()
{
    GetData().IGMP.Lock();
    TableDef::DrawHeaders(m_pWin);
    GetData().IGMP.Unlock();
}


std::string PageIGMP::GetCellStringData(uint32_t entryIdx, uint32_t line, uint32_t col)
{
    std::string str = "";
    char tmpStr[32];
    
    IGMPEntry igmpEntry = GetData().IGMP[entryIdx];

    uint64_t nowUS = getTimeUS();
    uint32_t ageS  = (igmpEntry.lastTimeUS == 0) ? 0:
            (nowUS - igmpEntry.lastTimeUS) /1000000ull;

    if(line == 0)
    {
        switch(col)
        {
            case COL_IDX_ID:
            str = std::to_string(entryIdx);
            break;

            case COL_IDX_TYPE:
                switch(igmpEntry.type)
                {
                    case IGMP_TYPE_V1_QUERY:
                    str ="v1 query";
                    break;
                    case IGMP_TYPE_V1_REPORT:
                    str ="v1 report";
                    break;
                    case IGMP_TYPE_V2_V3_QUERY:
                    str ="v2/3 query";
                    break;
                    case IGMP_TYPE_V2_V1_REPORT:
                    str ="v2/v1 report";
                    break;
                    case IGMP_TYPE_V2_REPORT:
                    str ="v2 report";
                    break;
                    case IGMP_TYPE_V2_LEAVE_GROUP:
                    str ="v2 leave";
                    break;
                    case IGMP_TYPE_V3_REPORT:
                    str ="v3 report";
                    break;
                    default:
                    str ="unknown";
                    break;
                }
            break;
            case COL_IDX_IP:
            igmpEntry.srcIP.ToString(tmpStr);
            str = std::string(tmpStr);
            break;
            case COL_IDX_GROUP_IP:
            igmpEntry.groupIP.ToString(tmpStr);
            str = std::string(tmpStr);
            break;
            case COL_IDX_CNT:
            str = std::to_string(igmpEntry.count);
            break;
            case COL_IDX_AGE:
            str = std::to_string(ageS);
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
            igmpEntry.dstIP.ToString(tmpStr);
            str = std::string(tmpStr);
            break;

            case COL_IDX_GROUP_IP:
            str = IGMPGroupIPToStr(igmpEntry.groupIP);
            break;
            
            default:
            break;
        };
    }

    return str;
}


ThemeColor PageIGMP::GetCellForeColor(uint32_t entryIdx, uint32_t line, uint32_t col)
{
    if(col == 0)
    {
        return THEME_COLOR_HEADER_FG;
    }
    else
    {
        IGMPEntry igmpEntry = GetData().IGMP[entryIdx];


        uint64_t nowUS = getTimeUS();
        uint32_t ageS  = (igmpEntry.lastTimeUS == 0) ? 0:
                (nowUS - igmpEntry.lastTimeUS) /1000000ull;

        if(ageS > 5)
        {
            return THEME_COLOR_OLD_FG;
        }
        else
        {
            return THEME_COLOR_NORMAL_FG;
        }
    }
}


void PageIGMP::DrawData()
{
    GetData().IGMP.Lock();
    TableDef::DrawData(m_pWin);
    GetData().IGMP.Unlock();

    SetThemeColor(THEME_COLOR_HEADER_FG, THEME_COLOR_PRIMARY_BG);
    mvwprintw(m_pWin, GetInputRow(), PAGE_INPUT_COL, "[C]lear data");
}


bool PageIGMP::OnKeyPress(int ch) 
{
    bool retval = false;
    GetData().IGMP.Lock();
    switch(ch)
    {
        case KEY_PPAGE:
        GetData().IGMP.PageUp();
        retval = true;
        break;

        case KEY_NPAGE:
        GetData().IGMP.PageDown();
        retval = true;
        break;

        case KEY_UP:
        GetData().IGMP.LineUp();
        retval = true;
        break;

        case KEY_DOWN:
        GetData().IGMP.LineDown();
        retval = true;
        break;

        case 'C':
        GetData().IGMP.clear();
        retval = true;
        break;

        default:
        break;
    }
    GetData().IGMP.Unlock();
    
    return retval;
}


int32_t PageIGMP::GetSelectedIdx(void)
{
    return (int32_t)GetData().IGMP.SelectedIdx();
}
