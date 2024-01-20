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
#include <tgmath.h>


#define COL_START_ID 1
#define COL_WIDTH_ID 3

#define COL_START_DST_MAC (COL_START_ID+COL_WIDTH_ID+COL_GAP)
#define COL_WIDTH_DST_MAC (MAC_ADDRESS_STR_LEN-1)

#define COL_START_SRC_MAC (COL_START_DST_MAC+COL_WIDTH_DST_MAC+COL_GAP)
#define COL_WIDTH_SRC_MAC (MAC_ADDRESS_STR_LEN-1)

#define COL_START_LEN     (COL_START_SRC_MAC+COL_WIDTH_SRC_MAC+COL_GAP)
#define COL_WIDTH_LEN     9


#define DATA_ROW_START 3
#define PKT_VIEW_START (DATA_ROW_START+2)
#define PKT_VIEW_ROWS (GetInputRow()-PKT_VIEW_START-1)

PageRaw::PageRaw(WINDOW *pWin, uint32_t rows, uint32_t cols, Data &data) : 
    PageBase(pWin, rows, cols, data, "Raw")
{
    m_hexViewRowStartOffset = 0;

    m_pktView = PacketViewHex;
    m_windowMS = 1000;
}

void PageRaw::DrawHeaders()
{
    uint32_t row = HEADER_ROW_START;

    SetThemeColor(THEME_COLOR_HEADER_FG, THEME_COLOR_PRIMARY_BG);

    mvwprintw(m_pWin, row, COL_START_ID, "%s", "Id");
    mvwhline(m_pWin, row+1, COL_START_ID, 0, COL_WIDTH_ID);
    
    mvwprintw(m_pWin, row, COL_START_DST_MAC, "%s", "Dst MAC");
    mvwhline(m_pWin, row+1, COL_START_DST_MAC, 0, COL_WIDTH_DST_MAC);

    mvwprintw(m_pWin, row, COL_START_SRC_MAC, "%s", "Src MAC");
    mvwhline(m_pWin, row+1, COL_START_SRC_MAC, 0, COL_WIDTH_SRC_MAC);

    mvwprintw(m_pWin, row, COL_START_LEN, "%s", "PktLen (B)");
    mvwhline(m_pWin, row+1, COL_START_LEN, 0, COL_WIDTH_LEN);
}


std::string GetCh(uint32_t prev, uint32_t now, uint32_t next)
{
    std::string ch = "-";
    if(prev < now)
    {
        if(now < next)
        {
            //down down
            ch = "\\";
        }
        else if(now > next)
        {
            //down up
            ch = "\\/";
        }
        else
        {
            //down straight
            ch = "\\-";
        }
    }
    else if(prev > now)
    {
        if(now < next)
        {
            //up down
            ch = "/\\";
        }
        else if(now > next)
        {
            //up up
            ch = "/";
        }
        else
        {
            //up straight
            ch = "/-";
        }
    }
    else
    {
        if(now < next)
        {
            //straight down
            ch = "-\\";
        }
        else if(now > next)
        {
            //straight up
            ch = "-/";
        }
        else
        {
            //straight straight
            ch = "--";
        }
    }

    return ch;
}


void PageRaw::DrawData()
{
    uint32_t row = DATA_ROW_START;

    wmove(m_pWin, row, 0);
    wclrtobot(m_pWin);

    row = HEADER_ROW_START;
    uint32_t col = m_pageCols-30;

    wmove(m_pWin, row, col);

    if((has_colors()) && (GetPacketView()==PacketViewHex))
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

        setcolor(m_pWin, COLOR_BRIGHT_WHITE, 
            GetConfig().GetThemeColor(THEME_COLOR_PRIMARY_BG));
    }
    else
    {
        wclrtoeol(m_pWin);
    }

    row = DATA_ROW_START;

    GetData().Streams.LockList();

    uint32_t selectedIdx = GetData().Streams.SelectedIdx();

    SetThemeColor(THEME_COLOR_HEADER_FG, THEME_COLOR_PRIMARY_BG);
    mvwprintw(m_pWin, row, COL_START_ID, "%u", selectedIdx);

    StreamItem *pItem = GetData().Streams.GetItem(selectedIdx);

    if((pItem != NULL) && (pItem->IsInUse()))
    {
        PktParser pkt = pItem->ParsedPkt();
        
        //If new entry, make brighter
        if(pItem->AgeMS() <= ENTRY_EXPIRE_MS/2)
        {
            SetThemeColor(THEME_COLOR_NORMAL_FG, THEME_COLOR_PRIMARY_BG);
        }
        else
        {
            SetThemeColor(THEME_COLOR_OLD_FG, THEME_COLOR_PRIMARY_BG);
        }

        mvwprintw(m_pWin, row, COL_START_DST_MAC, "%*s", COL_WIDTH_DST_MAC, 
            pkt.ethHdr.dstMac.ToString().c_str());
        
        mvwprintw(m_pWin, row, COL_START_SRC_MAC, "%*s", COL_WIDTH_SRC_MAC, 
            pkt.ethHdr.srcMac.ToString().c_str());

        mvwprintw(m_pWin, row, COL_START_LEN, "%*u", COL_WIDTH_LEN, pkt.pktLenB);

        row++;

        mvwhline(m_pWin, row, COL_START_ID, 0, m_pageCols-COL_START_ID);

        if((GetPacketView()==PacketViewHex))
        {
            m_pktDataRows = pkt.pktLenB/16;
            DrawPacketHexView(pkt, PKT_VIEW_START, PKT_VIEW_ROWS, m_hexViewRowStartOffset);
        }
        else if((GetPacketView()==PacketViewDecode))
        {
            m_pktDataRows = StrNewlineCount(pkt.ToString());
            DrawPacketDecodeView(pkt, PKT_VIEW_START, PKT_VIEW_ROWS, m_hexViewRowStartOffset);
        }
        else
        {
            //Data rows and view rows are the same (no up/down scrolling)
            m_pktDataRows = PKT_VIEW_ROWS;

            SetThemeColor(THEME_COLOR_HEADER_FG, THEME_COLOR_PRIMARY_BG);

            uint32_t charsPerMark = 2;
            uint32_t yAxisCol = 8;
            uint32_t yStartRow = PKT_VIEW_START + m_pktDataRows - 2;
            uint32_t interval = m_pktDataRows/10;
            uint32_t r = yStartRow;
            uint32_t xStartCol = yAxisCol+1;
            uint32_t xCols = m_pageCols - xStartCol;
            uint32_t x_intervals = xCols/charsPerMark;
            double msPerI = (double)m_windowMS / ((double)x_intervals);

            //Draw y axis
            mvwvline(m_pWin, PKT_VIEW_START, yAxisCol, 0, PKT_VIEW_ROWS);

            //Draw y labels
            for(uint32_t y = 0; y<=1000; y+=100)
            {
                mvwprintw(m_pWin, r, 0, "%*u M -", 4, y);
                r -= interval;
            }

            //Draw x axis

            mvwhline(m_pWin, yStartRow+1, yAxisCol, 0, xCols);

            uint32_t c = xStartCol;

            for(uint32_t i = 0; i < x_intervals; i++)
            {
                uint64_t lastMS = pItem->GetLastUpdateTimeMS();

                if((i % 4) == 0)
                {
                    double ms = msPerI * i + (double)(lastMS - m_windowMS);
                    mvwprintw(m_pWin, yStartRow+2, c, "%-u", ((uint32_t)ms)&0xffff);
                    mvwprintw(m_pWin, yStartRow+1, c, "|");
                }
                c+=charsPerMark;
            }


            SetThemeColor(THEME_COLOR_HIGHLIGHTED_FG, THEME_COLOR_PRIMARY_BG);


            //Draw graph
            double wireMbps[x_intervals];
            pItem->GetWireMbps(wireMbps, x_intervals, m_windowMS);

            
            
            c = xStartCol;

            for(uint32_t i = 0; i < x_intervals; i++)
            {
                int r = yStartRow - (int)round((interval*(wireMbps[i]/100.0)));

                int rnext = r;
                int rprev = r;

                if(i < x_intervals-1)
                {
                    rnext = yStartRow - (int)round((interval*(wireMbps[i+1]/100.0)));
                }
                if(i > 0)
                {
                    rprev = yStartRow - (int)round((interval*(wireMbps[i-1]/100.0)));
                }

                if(r >= PKT_VIEW_START)
                {
                    mvwprintw(m_pWin, r, c, GetCh( rprev, r, rnext).c_str());
                }

                if(c > xStartCol)
                {
                    for(int r2 = rprev+1; (r2 < r); r2++)
                    {
                        if(r2 >= PKT_VIEW_START)
                        {
                            mvwprintw(m_pWin, r2, c-1, "|");
                        }
                    }
                    for(int r2 = rprev-1; (r2 > r); r2--)
                    {
                        if(r2 >= PKT_VIEW_START)
                        {
                            mvwprintw(m_pWin, r2, c-1, "|");
                        }
                    }
                }
                c+=charsPerMark;
            }

        }
    }
    else
    {
        mvwprintw(m_pWin, row, COL_START_DST_MAC, "(slot empty)");
        m_pktDataRows = 0;
    }

    GetData().Streams.UnlockList();

    if(GetPacketView()==PacketViewGraph)
    {
        SetThemeColor(THEME_COLOR_HEADER_FG, THEME_COLOR_PRIMARY_BG);
        mvwprintw(m_pWin, GetInputRow(), PAGE_INPUT_COL, "[TAB] cycle pkt view; +/- to zoom (%u ms window)", m_windowMS);
    }
    else
    {
        SetThemeColor(THEME_COLOR_HEADER_FG, THEME_COLOR_PRIMARY_BG);
        mvwprintw(m_pWin, GetInputRow(), PAGE_INPUT_COL, "[TAB] cycle pkt view; Ctrl+up/down to scroll");
    }
}


void PageRaw::ZoomIn(void)
{
    if(m_windowMS >= 200)
    {
        m_windowMS -= 100;
    }
}

void PageRaw::ZoomOut(void)
{
    if(m_windowMS < 10000)
    {
        m_windowMS += 100;
    }
}


bool PageRaw::OnKeyPress(int ch) 
{
    switch(ch)
    {
        case '\t':
        if(m_pktView==PacketViewHex)
        {
            m_pktView = PacketViewDecode;
        }
        else if(m_pktView == PacketViewDecode)
        {
            m_pktView = PacketViewGraph;
        }
        else if(m_pktView == PacketViewGraph)
        {
            m_pktView = PacketViewHex;
        }
        return true;
        break;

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

        case '-':
        ZoomOut();
        return true;
        break;

        case '+':
        case '=':
        ZoomIn();
        return true;
        break;

        default:
        //NoticeMsg("Unknown command: 0x%x", ch);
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
    if(m_hexViewRowStartOffset+PKT_VIEW_ROWS < m_pktDataRows)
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
    if(m_hexViewRowStartOffset + PKT_VIEW_ROWS < m_pktDataRows)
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
    if(m_pktDataRows >= PKT_VIEW_ROWS)
    {
        m_hexViewRowStartOffset = m_pktDataRows - PKT_VIEW_ROWS;
    }
    else
    {
        m_hexViewRowStartOffset = 0;
    }
}