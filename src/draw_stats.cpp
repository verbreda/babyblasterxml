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
#include "draw_stats.h"
#include "netdatalist.h"


void DrawStatsHeaders(WINDOW * win)
{
    int row = HEADER_ROW_START;

    setcolor(win, COLOR_CYAN, COLOR_BLACK);
    mvwprintw(win, row++, COL_S, "%s", "Cummulative Statistics");
    mvwhline(win, row, COL_S, '-', COLS);
}


void DrawStatsData(WINDOW *win, PktStats & totalStats)
{
    int row = 4;

    char tmpStr[10];
    setcolor(win, COLOR_BRIGHT_WHITE, COLOR_BLACK);

    mvwprintw(win, row, COL_0, "%s", "Packets");
    mvwprintw(win, row++, COL_5, "%*u", COL_5_WIDTH, totalStats.TotalPkts());

	mvwprintw(win, row, COL_0, "%s", "Data bytes");
    mvwprintw(win, row++, COL_5, "%*u", COL_5_WIDTH, totalStats.TotalBytes());

    mvwprintw(win, row, COL_0, "%s", "Wire bytes");
    mvwprintw(win, row++, COL_5, "%*u", COL_5_WIDTH, totalStats.TotalWireBytes());


    mvwprintw(win, row, COL_0, "%s", "Data Bandwidth (bps)");
    Base10ToSIStr(totalStats.Bandwidth(), tmpStr);
    mvwprintw(win, row++, COL_5, "%*s", COL_5_WIDTH, tmpStr);

    mvwprintw(win, row, COL_0, "%s", "Wire Bandwidth (bps)");
    Base10ToSIStr(totalStats.WireBandwidth(), tmpStr);
    mvwprintw(win, row++, COL_5, "%*s", COL_5_WIDTH, tmpStr);


    mvwprintw(win, row, COL_0, "%s", "Peak Data Bandwidth (bps)");
    Base10ToSIStr(totalStats.PeakBandwidth(), tmpStr);
    mvwprintw(win, row++, COL_5, "%*s", COL_5_WIDTH, tmpStr);

    mvwprintw(win, row, COL_0, "%s", "Peak Wire Bandwidth (bps)");
    Base10ToSIStr(totalStats.PeakWireBandwidth(), tmpStr);
    mvwprintw(win, row++, COL_5, "%*s", COL_5_WIDTH, tmpStr);
}
