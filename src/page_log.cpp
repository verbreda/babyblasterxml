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

PageLog::PageLog(WINDOW *pWin, Data &data) : PageBase(pWin, data, "Log")
{
    SetColumn(COL_IDX_NO, "No.", 5, AlignRight);
    SetColumn(COL_IDX_TIME, "Time", 17, AlignLeft);
    SetColumn(COL_IDX_SRC, "Source", MAC_ADDRESS_STR_LEN-1, AlignLeft);
    SetColumn(COL_IDX_DST, "Destination", MAC_ADDRESS_STR_LEN-1, AlignLeft);
    SetColumn(COL_IDX_PROTO, "Proto", 4, AlignLeft);
    SetColumn(COL_IDX_LEN, "LenB", 4, AlignRight);

    m_displayRowCount = (RowCount()-3)/2;
}

void PageLog::DrawData()
{
    char tmpStr[64];

    uint8_t selectedPkt[ETH_MAX_PKT_LEN_B] = {0};
    uint32_t selectedPktLen = 0;
    bool selectedPktValid = false;

    ClearData();
    GetData().Log.LockList();

    for(uint32_t rowIdx = 0; rowIdx < m_displayRowCount; rowIdx++)
    {
        uint32_t cntFromTail = m_displayRowCount - rowIdx-1;
        
        LogEntry *pEntry = GetData().Log.GetItemFromTail(cntFromTail);
        if(pEntry != NULL)
        {
            if(rowIdx == m_selectedRowIdx)
            {
                selectedPktLen = (pEntry->pkt.pktLenB > ETH_MAX_PKT_LEN_B) ? ETH_MAX_PKT_LEN_B: pEntry->pkt.pktLenB;
                memcpy(selectedPkt, pEntry->pkt.lastPacket, selectedPktLen);
                selectedPktValid = true;
                //SetRowColor(rowIdx, THEME_COLOR_SELECTED_FG, THEME_COLOR_SELECTED_BG);
                SetSelectedRow(rowIdx);
            }
            
            if(GetData().IsMACMe(pEntry->pkt.ethHdr.srcMac))
            {
                SetCellForeColor(rowIdx, COL_IDX_SRC, THEME_COLOR_HIGHLIGHTED_FG);
            }
            if(GetData().IsMACMe(pEntry->pkt.ethHdr.dstMac))
            {
                SetCellForeColor(rowIdx, COL_IDX_DST, THEME_COLOR_HIGHLIGHTED_FG);
            }
            
            SetData(rowIdx, COL_IDX_NO, std::to_string(pEntry->pktNo));

            sprintf(tmpStr, "%ld.%06ld", pEntry->ts.tv_sec, pEntry->ts.tv_usec);

            SetData(rowIdx, COL_IDX_TIME, std::string(tmpStr));
            
            pEntry->pkt.ethHdr.srcMac.ToString(tmpStr);
            SetData(rowIdx, COL_IDX_SRC, std::string(tmpStr));
            pEntry->pkt.ethHdr.dstMac.ToString(tmpStr);
            SetData(rowIdx, COL_IDX_DST, std::string(tmpStr));

            if(pEntry->pkt.ethHdr.ethType == ETH_TYPE_IPV4)
            {
                IPProtoToStr(pEntry->pkt.ipHdr.protocol, tmpStr);
            }
            else
            {
                EthTypeToStr(pEntry->pkt.ethHdr.ethType, tmpStr);
            }
            
            SetData(rowIdx, COL_IDX_PROTO, std::string(tmpStr));
            SetData(rowIdx, COL_IDX_LEN, std::to_string(pEntry->pkt.pktLenB));
        }
    }

    GetData().Log.UnlockList();

    PageBase::TableDef::DrawData(m_pWin);


    uint32_t row = m_displayRowCount+3;
    mvwhline(m_pWin, row, 0, 0, COLS);
    //row++;

    if(selectedPktValid)
    {
        uint8_t *pPtr = selectedPkt;
            
        int col = 4;
        for(uint32_t b = 0; b < selectedPktLen; b++)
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
            mvwprintw(m_pWin, row, col, "%02x ", *pPtr);
            col+=3;
            pPtr++;  

            if(row >= (uint32_t)LINES-3)
            {
                break;
            }
        }
    }

    SetColor(THEME_COLOR_HEADER_FG, THEME_COLOR_PRIMARY_BG);
    mvwprintw(m_pWin, PAGE_INPUT_ROW, PAGE_INPUT_COL, "[C]lear");

}



bool PageLog::OnKeyPress(int ch) 
{
    switch(ch)
    {
        case KEY_PPAGE:
        m_selectedRowIdx = (m_selectedRowIdx > 10)? m_selectedRowIdx - 10: 0;
        return true;
        break;

        case KEY_NPAGE:
        m_selectedRowIdx = (m_selectedRowIdx + 10 < m_displayRowCount)? m_selectedRowIdx + 10: m_displayRowCount-1;
        return true;
        break;

        case KEY_UP:
         m_selectedRowIdx = (m_selectedRowIdx > 0)? m_selectedRowIdx - 1: 0;
        return true;
        break;

        case KEY_DOWN:
        m_selectedRowIdx = (m_selectedRowIdx + 1 < m_displayRowCount)? m_selectedRowIdx + 1: m_displayRowCount-1;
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
