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
#include "page_raw.h"
#include "data.h"


#define COL_0_WIDTH (MAC_ADDRESS_STR_LEN-1) //mac/ip
#define COL_1_WIDTH 9

#define COL_0 (COL_S + COL_S_WIDTH + COL_GAP)
#define COL_1 (COL_0 + COL_0_WIDTH + COL_GAP)

#define DATA_ROW_START 4
#define PKT_VIEW_START (DATA_ROW_START+2)
#define PKT_VIEW_ROWS (GetInputRow()-PKT_VIEW_START-1)

PageRaw::PageRaw(WINDOW *pWin, uint32_t rows, uint32_t cols, Data &data) : 
    PageBase(pWin, rows, cols, data, "Raw")
{
    m_hexViewRowStartOffset = 0;
}

void PageRaw::DrawHeaders()
{
    uint32_t row = HEADER_ROW_START;

    SetThemeColor(THEME_COLOR_HEADER_FG, THEME_COLOR_PRIMARY_BG);
    mvwprintw(m_pWin, row+1, COL_S, "%s", "Id");
    mvwhline(m_pWin, row+2, COL_S, 0, COL_S_WIDTH);
    mvwprintw(m_pWin, row, COL_0, "%s", "Dst MAC");
    mvwprintw(m_pWin, row+1, COL_0, "%s", "Src MAC");
    mvwhline(m_pWin, row+2, COL_0, 0, COL_0_WIDTH);

    mvwprintw(m_pWin, row, COL_1, "%s", "PktLen (B)");
    mvwhline(m_pWin, row+2, COL_1, 0, COL_1_WIDTH);
}


void PageRaw::DrawData()
{
    uint32_t row = DATA_ROW_START;

    char tmpStr[32];

    wmove(m_pWin, row, COL_S);
    wclrtobot(m_pWin);

    row = HEADER_ROW_START;
    uint32_t col = m_pageCols-30;

    wmove(m_pWin, row, col);

    if(has_colors())
    {
        setcolor(m_pWin, COLOR_BRIGHT_WHITE, 
            GetConfig().GetThemeColor(THEME_COLOR_PRIMARY_BG));
        wprintw(m_pWin, "Key: ");

        setcolor(m_pWin, COLOR_BRIGHT_CYAN, 
            GetConfig().GetThemeColor(THEME_COLOR_PRIMARY_BG));
        wprintw(m_pWin, "Ether ");
        setcolor(m_pWin, COLOR_BRIGHT_YELLOW, 
            GetConfig().GetThemeColor(THEME_COLOR_PRIMARY_BG));
        wprintw(m_pWin, "IP ");
        setcolor(m_pWin, COLOR_BRIGHT_GREEN, 
            GetConfig().GetThemeColor(THEME_COLOR_PRIMARY_BG));
        wprintw(m_pWin, "UDP ");
        setcolor(m_pWin, COLOR_BRIGHT_MAGENTA, 
            GetConfig().GetThemeColor(THEME_COLOR_PRIMARY_BG));
        wprintw(m_pWin, "TCP ");
        setcolor(m_pWin, COLOR_BRIGHT_RED, 
            GetConfig().GetThemeColor(THEME_COLOR_PRIMARY_BG));
        wprintw(m_pWin, "ARP ");
        setcolor(m_pWin, COLOR_BRIGHT_BLUE, 
            GetConfig().GetThemeColor(THEME_COLOR_PRIMARY_BG));
        wprintw(m_pWin, "IGMP ");

        setcolor(m_pWin, COLOR_BRIGHT_WHITE, 
            GetConfig().GetThemeColor(THEME_COLOR_PRIMARY_BG));
    }

    row = DATA_ROW_START;

    GetData().Streams.LockList();

    uint32_t selectedIdx = GetData().Streams.SelectedIdx();

    SetThemeColor(THEME_COLOR_HEADER_FG, THEME_COLOR_PRIMARY_BG);
    mvwprintw(m_pWin, row, COL_S, "%u", selectedIdx);

    StreamItem *pItem = GetData().Streams.GetItem(selectedIdx);

    if((pItem != NULL) && (pItem->IsInUse()))
    {
        PktParser pkt = pItem->ParsedPkt();
        m_pktLen = pkt.pktLenB;

        //If new entry, make brighter
        if(pItem->AgeMS() <= ENTRY_EXPIRE_MS/2)
        {
            SetThemeColor(THEME_COLOR_NORMAL_FG, THEME_COLOR_PRIMARY_BG);
        }
        else
        {
            SetThemeColor(THEME_COLOR_OLD_FG, THEME_COLOR_PRIMARY_BG);
        }

        pkt.ethHdr.dstMac.ToString(tmpStr);
        mvwprintw(m_pWin, row, COL_0, "%*s", COL_0_WIDTH, tmpStr);
        
        pkt.ethHdr.srcMac.ToString(tmpStr);
        mvwprintw(m_pWin, row+1, COL_0, "%*s", COL_0_WIDTH, tmpStr);

        mvwprintw(m_pWin, row, COL_1, "%*u", COL_1_WIDTH, pkt.pktLenB);

        if(GetData().IsPacketHexViewEnabled())
        {
            DrawPacketHexView(pkt, PKT_VIEW_START, PKT_VIEW_ROWS, m_hexViewRowStartOffset);
        }
        else
        {
            DrawPacketDecodeView(pkt, PKT_VIEW_START, PKT_VIEW_ROWS);
        }
    }
    else
    {
        mvwprintw(m_pWin, row, COL_0, "(slot empty)");
        m_pktLen = 0;
    }

    GetData().Streams.UnlockList();


    SetThemeColor(THEME_COLOR_HEADER_FG, THEME_COLOR_PRIMARY_BG);
    mvwprintw(m_pWin, GetInputRow(), PAGE_INPUT_COL, "Ctrl+up/down/pgup/pgdn/home/end to scroll hex");
}


bool PageRaw::OnKeyPress(int ch) 
{
    switch(ch)
    {
        case KEY_PPAGE:
        GetData().Streams.PageUp();
        return true;
        break;

        case KEY_NPAGE:
        GetData().Streams.PageDown();
        return true;
        break;

        case KEY_UP:
        GetData().Streams.LineUp();
        return true;
        break;

        case KEY_DOWN:
        GetData().Streams.LineDown();
        return true;
        break;

        case KEY_CTRL_UP:
        CtrlUp();
        return true;
        break;
        case KEY_CTRL_DN:
        CtrlDown();
        return true;
        break;
        case KEY_CTRL_HOME:
        CtrlHome();
        return true;
        break;
        case KEY_CTRL_END:
        CtrlEnd();
        return true;
        break;
        case KEY_CTRL_PGUP:
        CtrlPageUp();
        return true;
        break;
        case KEY_CTRL_PGDN:
        CtrlPageDown();
        return true;
        break;


        default:
        break;
    }
    
    return false;
}


void PageRaw::CtrlUp()
{
    if(m_hexViewRowStartOffset > 0)
    {
        m_hexViewRowStartOffset--;
    }
}

void PageRaw::CtrlDown()
{
    if(m_hexViewRowStartOffset+PKT_VIEW_ROWS < (m_pktLen/16))
    {
        m_hexViewRowStartOffset++;
    }
}

void PageRaw::CtrlPageUp()
{
    if(m_hexViewRowStartOffset > PKT_VIEW_ROWS)
    {
        m_hexViewRowStartOffset -= PKT_VIEW_ROWS;
    }
    else
    {
        m_hexViewRowStartOffset = 0;
    }
}

void PageRaw::CtrlPageDown()
{
    if(m_hexViewRowStartOffset + PKT_VIEW_ROWS < (m_pktLen/16))
    {
        m_hexViewRowStartOffset += PKT_VIEW_ROWS;
    }
}

void PageRaw::CtrlHome()
{
    m_hexViewRowStartOffset = 0;
}

void PageRaw::CtrlEnd()
{
    if(m_pktLen/16 >= PKT_VIEW_ROWS)
    {
        m_hexViewRowStartOffset = (m_pktLen/16) - PKT_VIEW_ROWS;
    }
    else
    {
        m_hexViewRowStartOffset = 0;
    }
}