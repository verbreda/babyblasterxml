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
#include "page_log.h"
#include "data.h"


#define COL_IDX_NO 0
#define COL_IDX_TIME 1
#define COL_IDX_SRC 2
#define COL_IDX_DST 3
#define COL_IDX_PROTO 4
#define COL_IDX_LEN 5

PageLog::PageLog(WINDOW *pWin, Data &data) : PageBase(pWin, data, "Log"), TableDef(data.Config, (LINES-5)/2, COLS)
{
    m_selectedIdx = GetData().Log.Count();
}


static const std::string g_colHeaders[] =
{
    "No",
    "Time",
    "Source",
    "Destination",
    "Proto",
    "LenB"
};


static const uint32_t g_colWidths[] =
{
    5, 17, MAC_ADDRESS_STR_LEN-1, MAC_ADDRESS_STR_LEN-1, 4, 4
};

static const Align g_colAlign[] =
{
    AlignRight, AlignLeft, AlignLeft, AlignLeft, AlignLeft, AlignRight
};


uint32_t PageLog::GetColumnWidth(uint32_t colIdx)
{
    return g_colWidths[colIdx];
}

Align PageLog::GetColumnAlignment(uint32_t colIdx)
{
    return g_colAlign[colIdx];
}

std::string PageLog::GetColumnHeader1(uint32_t colIdx)
{
    return g_colHeaders[colIdx];
}

void PageLog::DrawHeaders()
{
    GetData().Log.LockList();
    TableDef::DrawHeaders(m_pWin);
    GetData().Log.UnlockList();
}


uint32_t PageLog::GetColumnCount(void)
{
    return 6;
}

uint32_t PageLog::GetRowCount(void)
{
    return GetData().Log.Count();
}


std::string PageLog::GetCellStringData(uint32_t entryIdx, uint32_t line, uint32_t col)
{
    std::string str = "";
    char tmpStr[32];

    LogEntry *pEntry = GetData().Log.GetItemFromHead(entryIdx);
    if(pEntry == NULL)
    {
        str = "";
    }
    else
    {
        switch(col)
        {
            case COL_IDX_NO:
            str = std::to_string(pEntry->pktNo);
            break;
            case COL_IDX_TIME:
            sprintf(tmpStr, "%ld.%06ld", pEntry->ts.tv_sec, pEntry->ts.tv_usec);
            str = std::string(tmpStr);
            break;
            case COL_IDX_SRC:
            pEntry->pkt.ethHdr.srcMac.ToString(tmpStr);
            str = std::string(tmpStr);
            break;
            case COL_IDX_DST:
            pEntry->pkt.ethHdr.dstMac.ToString(tmpStr);
            str = std::string(tmpStr);
            break;
            case COL_IDX_PROTO:
            if(pEntry->pkt.ethHdr.ethType == ETH_TYPE_IPV4)
            {
                IPProtoToStr(pEntry->pkt.ipHdr.protocol, tmpStr);
            }
            else
            {
                EthTypeToStr(pEntry->pkt.ethHdr.ethType, tmpStr);
            }
            str = std::string(tmpStr);
            break;
            case COL_IDX_LEN:
            str = std::to_string(pEntry->pkt.pktLenB);
            break;
            default:
            break;
        };
    }

    return str;
}


ThemeColor PageLog::GetCellForeColor(uint32_t entryIdx, uint32_t line, uint32_t col)
{
    if(col == 0)
    {
        return THEME_COLOR_HEADER_FG;
    }
    else
    {
        LogEntry *pEntry = GetData().Log.GetItemFromHead(entryIdx);
        if(pEntry == NULL)
        {
            return THEME_COLOR_HEADER_FG;
        }
        else
        {
            if((col == COL_IDX_DST) &&
                GetData().IsMACMe(pEntry->pkt.ethHdr.dstMac))
            {
                return THEME_COLOR_HIGHLIGHTED_FG;
            }
            else if((col == COL_IDX_SRC) && 
                GetData().IsMACMe(pEntry->pkt.ethHdr.srcMac))
            {
                return THEME_COLOR_HIGHLIGHTED_FG;
            }
            else
            {
                return THEME_COLOR_NORMAL_FG;
            }
        }
    }
}

int32_t PageLog::GetSelectedIdx(void)
{
    return m_selectedIdx;
}


void PageLog::DrawData()
{
    GetData().Log.LockList();
    TableDef::DrawData(m_pWin);
    GetData().Log.UnlockList();


    uint32_t row = (LINES-5)/2 + 3;

    mvwhline(m_pWin, row, 0, 0, COLS);
    row++;

    LogEntry *pEntry = GetData().Log.GetItemFromHead(m_selectedIdx);

    if(pEntry != NULL)
    {
        int col = 4;
        for(uint32_t b = 0; b < pEntry->pkt.pktLenB; b++)
        {
            if(b % 16 == 0)
            {
                row++;
                col = 2;
                SetColor(THEME_COLOR_HEADER_FG, THEME_COLOR_PRIMARY_BG);
                mvwprintw(m_pWin, row, col, "%4u ", b);
                col+=6;
            }
            if(b % 8 == 0)
            {
                col+=3;
            }
            
            SetColor(THEME_COLOR_NORMAL_FG, THEME_COLOR_PRIMARY_BG);
            mvwprintw(m_pWin, row, col, "%02x ", pEntry->pkt.lastPacket[b]);
            col+=3;
        }
    }

    SetColor(THEME_COLOR_HEADER_FG, THEME_COLOR_PRIMARY_BG);
    mvwprintw(m_pWin, PAGE_INPUT_ROW, PAGE_INPUT_COL, "[C]lear");

}



bool PageLog::OnKeyPress(int ch) 
{
    switch(ch)
    {
        case KEY_HOME:
        Home();
        return true;
        break;
        case KEY_END:
        End();
        return true;
        break;
        case KEY_PPAGE:
        PageUp();
        return true;
        break;
        case KEY_NPAGE:
        PageDown();
        return true;
        break;
        case KEY_UP:
        LineUp();
        return true;
        break;
        case KEY_DOWN:
        LineDown();
        return true;
        break;

        case 'C':
        GetData().Log.Clear();
        return true;
        break;

        default:
        break;
    }
    
    return false;
}
