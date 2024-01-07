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
#include "page_help.h"

#define COL_1 COL_S
#define COL_1_WIDTH 16
#define COL_2 (COL_1 + COL_1_WIDTH + COL_GAP)
#define COL_2_WIDTH 40

PageHelp::PageHelp(WINDOW *pWin, Data &data) : PageBase(pWin, data, "Help")
{
}


void PageHelp::DrawHeaders()
{
    SetColor(THEME_COLOR_HEADER_FG, THEME_COLOR_PRIMARY_BG);

    int row = HEADER_ROW_START;

    mvwprintw(m_pWin, row, COL_1, "%s", "Baby Shark Network Sniffer v. " VERSION);
    row++;
    mvwprintw(m_pWin, row, COL_1, "Config: %s", GetData().GetConfigFilePath().c_str());
    row++;
    mvwprintw(m_pWin, row, COL_1, "Rows: %02u Cols: %02u", LINES, COLS);
    row++;
    
    row++;
    
    mvwprintw(m_pWin, row, COL_1, "%-*s", COL_1_WIDTH, "Keystroke");
    mvwhline(m_pWin, row+1, COL_1, 0, COL_1_WIDTH);
    mvwprintw(m_pWin, row, COL_2, "%-*s", COL_2_WIDTH, "Description");
    mvwhline(m_pWin, row+1, COL_2, 0, COL_2_WIDTH);
    
    row+=2;

    SetColor(THEME_COLOR_NORMAL_FG, THEME_COLOR_PRIMARY_BG);

    mvwprintw(m_pWin, row, COL_1, "%s", "left arrow");
    mvwprintw(m_pWin, row, COL_2, "%s", "change view to left");
    row++;
    mvwprintw(m_pWin, row, COL_1, "%s", "right arrow");
    mvwprintw(m_pWin, row, COL_2, "%s", "change view to right");
    row++;
    mvwprintw(m_pWin, row, COL_1, "%s", "up arrow");
    mvwprintw(m_pWin, row, COL_2, "%s", "move start row / scroll up");
    row++;
    mvwprintw(m_pWin, row, COL_1, "%s", "down arrow");
    mvwprintw(m_pWin, row, COL_2, "%s", "move start row / scroll down");
    row++;
    mvwprintw(m_pWin, row, COL_1, "%s", "page up");
    mvwprintw(m_pWin, row, COL_2, "%s", "move start row / scroll up 8 lines");
    row++;
    mvwprintw(m_pWin, row, COL_1, "%s", "page down");
    mvwprintw(m_pWin, row, COL_2, "%s", "move start row / scroll down 8 lines");
    row++;
    mvwprintw(m_pWin, row, COL_1, "%s", "S");
    mvwprintw(m_pWin, row, COL_2, "%s", "save config to file '$HOME/babyshark.xml'");
    row++;
    mvwprintw(m_pWin, row, COL_1, "%s", "L");
    mvwprintw(m_pWin, row, COL_2, "%s", "(re)load config from '$HOME/babyshark.xml'");
    row++;
    mvwprintw(m_pWin, row, COL_1, "%s", "p");
    mvwprintw(m_pWin, row, COL_2, "%s", "pause display update");
    row++;
    mvwprintw(m_pWin, row, COL_1, "%s", "q/Q/ctrl-C");
    mvwprintw(m_pWin, row, COL_2, "%s", "quit");

    row++;
    mvwprintw(m_pWin, row, COL_1, "%s", "F on IF page");
    mvwprintw(m_pWin, row, COL_2, "%s", "Set PCAP filter -- syntax described here:");
    mvwprintw(m_pWin, row+1, COL_2, "%s", "https://www.tcpdump.org/manpages/pcap-filter.7.html");
}


void PageHelp::DrawData()
{
}