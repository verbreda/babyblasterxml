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


PageHelp::PageHelp(WINDOW *pWin) : PageBase(pWin, NET_DATA_MAX_COUNT)
{
}


void PageHelp::DrawHeaders()
{
    int row = HEADER_ROW_START;
    
    mvwprintw(m_pWin, row++, COL_S, "%s", "Help");
    mvwhline(m_pWin, row++, COL_S, '-', COLS);
    row++;

    setcolor(m_pWin, COLOR_BLACK, COLOR_CYAN);
    mvwprintw(m_pWin, row, COL_S, "%-*s", COLS, "Navigation");
    row++;
    setcolor(m_pWin, COLOR_CYAN, COLOR_BLACK);

    mvwprintw(m_pWin, row, COL_S, "%s", "left arrow");
    mvwprintw(m_pWin, row, COL_1, "%s", "change view to left");
    row++;
    mvwprintw(m_pWin, row, COL_S, "%s", "right arrow");
    mvwprintw(m_pWin, row, COL_1, "%s", "change view to right");
    row++;
    mvwprintw(m_pWin, row, COL_S, "%s", "2");
    mvwprintw(m_pWin, row, COL_1, "%s", "view Layer 2 packet data");
    row++;
    mvwprintw(m_pWin, row, COL_S, "%s", "3");
    mvwprintw(m_pWin, row, COL_1, "%s", "view Layer 3 packet data");
    row++;
    mvwprintw(m_pWin, row, COL_S, "%s", "r/R");
    mvwprintw(m_pWin, row, COL_1, "%s", "view raw/hex packet data");
    row++;
    mvwprintw(m_pWin, row, COL_S, "%s", "a/A");
    mvwprintw(m_pWin, row, COL_1, "%s", "view ARP data");
    row++;
    mvwprintw(m_pWin, row, COL_S, "%s", "s/S");
    mvwprintw(m_pWin, row, COL_1, "%s", "view cummulative stats");
    row++;


    setcolor(m_pWin, COLOR_BLACK, COLOR_CYAN);
    mvwprintw(m_pWin, row, COL_S, "%-*s", COLS, "Scrolling");
    row++;
    setcolor(m_pWin, COLOR_CYAN, COLOR_BLACK);

    mvwprintw(m_pWin, row, COL_S, "%s", "up arrow");
    mvwprintw(m_pWin, row, COL_1, "%s", "move start row / scroll up");
    row++;
    mvwprintw(m_pWin, row, COL_S, "%s", "down arrow");
    mvwprintw(m_pWin, row, COL_1, "%s", "move start row / scroll down");
    row++;
    mvwprintw(m_pWin, row, COL_S, "%s", "page up");
    mvwprintw(m_pWin, row, COL_1, "%s", "move start row / scroll up 8 lines");
    row++;
    mvwprintw(m_pWin, row, COL_S, "%s", "page down");
    mvwprintw(m_pWin, row, COL_1, "%s", "move start row / scroll down 8 lines");
    row++;


    setcolor(m_pWin, COLOR_BLACK, COLOR_CYAN);
    mvwprintw(m_pWin, row, COL_S, "%-*s", COLS, "Operation");
    row++;
    setcolor(m_pWin, COLOR_CYAN, COLOR_BLACK);

    mvwprintw(m_pWin, row, COL_S, "%s", "p/P");
    mvwprintw(m_pWin, row, COL_1, "%s", "pause data capture");
    row++;
    mvwprintw(m_pWin, row, COL_S, "%s", "q/Q/ctrl-C");
    mvwprintw(m_pWin, row, COL_1, "%s", "quit");
    row++;
    
}


void PageHelp::DrawData(uint32_t startDataIdx)
{
}