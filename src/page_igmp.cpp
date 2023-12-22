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


PageIGMP::PageIGMP(WINDOW *pWin, Data &data) : PageBase(pWin, data, "IGMP")
{
    SetColumn(COL_IDX_ID, "", "Id", COL_ID_WIDTH, AlignRight);
    SetColumn(COL_IDX_TYPE, "", "Type", COL_TYPE_WIDTH, AlignRight);
    SetColumn(COL_IDX_IP, "Src IP", "Dst IP", COL_IP_WIDTH, AlignLeft);
    SetColumn(COL_IDX_GROUP_IP, "", "Group IP", COL_GROUP_IP_WIDTH, AlignLeft);
    
    SetColumn(COL_IDX_CNT, "", "Cnt", COL_CNT_WIDTH, AlignRight);
    SetColumn(COL_IDX_AGE, "Age", "(s)", COL_AGE_WIDTH, AlignRight);
}


void PageIGMP::DrawData()
{
    GetData().IGMP.Lock();

    ClearData();
    
    uint32_t row = 0;
    
    char tmpStr[32];

    for(uint32_t i = GetData().IGMP.SelectedIdx(); i < GetData().IGMP.size(); i++)
    {
        IGMPEntry igmpEntry = GetData().IGMP[i];

        SetCellColor(row, COL_IDX_ID, THEME_COLOR_HEADER_FG, THEME_COLOR_PRIMARY_BG);
        SetData(row, COL_IDX_ID, std::to_string(i));

        uint64_t nowUS = getTimeUS();
        uint32_t ageS  = (igmpEntry.lastTimeUS == 0) ? 0:
            (nowUS - igmpEntry.lastTimeUS) /1000000ull;

        if(ageS > 5)
        {
            SetCellColor(row, COL_IDX_TYPE, THEME_COLOR_OLD_FG, THEME_COLOR_PRIMARY_BG);
            SetCellColor(row, COL_IDX_IP, THEME_COLOR_OLD_FG, THEME_COLOR_PRIMARY_BG);
            SetCellColor(row+1, COL_IDX_IP, THEME_COLOR_OLD_FG, THEME_COLOR_PRIMARY_BG);
            SetCellColor(row, COL_IDX_GROUP_IP, THEME_COLOR_OLD_FG, THEME_COLOR_PRIMARY_BG);
            SetCellColor(row, COL_IDX_CNT, THEME_COLOR_OLD_FG, THEME_COLOR_PRIMARY_BG);
            SetCellColor(row, COL_IDX_AGE, THEME_COLOR_OLD_FG, THEME_COLOR_PRIMARY_BG);
        }
        else
        {
            SetCellColor(row, COL_IDX_TYPE, THEME_COLOR_NORMAL_FG, THEME_COLOR_PRIMARY_BG);
            SetCellColor(row, COL_IDX_IP, THEME_COLOR_NORMAL_FG, THEME_COLOR_PRIMARY_BG);
            SetCellColor(row+1, COL_IDX_IP, THEME_COLOR_NORMAL_FG, THEME_COLOR_PRIMARY_BG);
            SetCellColor(row, COL_IDX_GROUP_IP, THEME_COLOR_NORMAL_FG, THEME_COLOR_PRIMARY_BG);
            SetCellColor(row, COL_IDX_CNT, THEME_COLOR_NORMAL_FG, THEME_COLOR_PRIMARY_BG);
            SetCellColor(row, COL_IDX_AGE, THEME_COLOR_NORMAL_FG, THEME_COLOR_PRIMARY_BG);
        }

        std::string typeStr;

        switch(igmpEntry.type)
        {
            case IGMP_TYPE_V1_QUERY:
            typeStr ="v1 query";
            break;
            case IGMP_TYPE_V1_REPORT:
            typeStr ="v1 report";
            break;
            case IGMP_TYPE_V2_V3_QUERY:
            typeStr ="v2/3 query";
            break;
            case IGMP_TYPE_V2_V1_REPORT:
            typeStr ="v2/v1 report";
            break;
            case IGMP_TYPE_V2_REPORT:
            typeStr ="v2 report";
            break;
            case IGMP_TYPE_V2_LEAVE_GROUP:
            typeStr ="v2 leave";
            break;
            case IGMP_TYPE_V3_REPORT:
            typeStr ="v3 report";
            break;
            default:
            typeStr ="unknown";
            break;
        }

        SetData(row, COL_IDX_TYPE, typeStr);

        igmpEntry.srcIP.ToString(tmpStr);
        SetData(row, COL_IDX_IP, std::string(tmpStr));

        igmpEntry.dstIP.ToString(tmpStr);
        SetData(row+1, COL_IDX_IP, std::string(tmpStr));

        sprintf(tmpStr, "%*u", ColumnWidth(COL_IDX_CNT), igmpEntry.count);
        SetData(row, COL_IDX_CNT, std::string(tmpStr));

        sprintf(tmpStr, "%*u", ColumnWidth(COL_IDX_AGE), ageS);
        SetData(row, COL_IDX_AGE, std::string(tmpStr));

        igmpEntry.groupIP.ToString(tmpStr);
        SetData(row, COL_IDX_GROUP_IP, std::string(tmpStr));
        
        
        row+=2;
        
        if(row >= RowCount()-1)
        {
            break;
        }
    }

    PageBase::TableDef::DrawData(m_pWin);

    SetColor(THEME_COLOR_HEADER_FG, THEME_COLOR_PRIMARY_BG);
    mvwprintw(m_pWin, PAGE_INPUT_ROW, PAGE_INPUT_COL, "[C]lear data");

    GetData().IGMP.Unlock();
}


bool PageIGMP::OnKeyPress(int ch) 
{
    GetData().IGMP.Lock();
    switch(ch)
    {
        case KEY_PPAGE:
        GetData().IGMP.PageUp();
        return true;
        break;

        case KEY_NPAGE:
        GetData().IGMP.PageDown();
        return true;
        break;

        case KEY_UP:
        GetData().IGMP.LineUp();
        return true;
        break;

        case KEY_DOWN:
        GetData().IGMP.LineDown();
        return true;
        break;

        case 'c':
        case 'C':
        GetData().IGMP.clear();
        return true;
        break;

        default:
        break;
    }
    GetData().IGMP.Unlock();
    
    return false;
}
