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
#include "page_stats.h"
#include "netdatalist.h"

PageStats::PageStats(WINDOW *pWin, PktStats *pStats): PageBase(pWin, "Stats", NET_DATA_MAX_COUNT)
{
    m_pStats = pStats;
}

void PageStats::DrawHeaders()
{
    int row = HEADER_ROW_START;

    setcolor(m_pWin, COLOR_CYAN, COLOR_BLACK);
    mvwprintw(m_pWin, row++, COL_S, "%s", "Cummulative Statistics");
    mvwhline(m_pWin, row, COL_S, '-', COLS);
}


void PageStats::DrawData(uint32_t startDataIdx)
{
    int row = 4;

    char tmpStr[10];
    setcolor(m_pWin, COLOR_BRIGHT_WHITE, COLOR_BLACK);

    mvwprintw(m_pWin, row, COL_0, "%s", "Packets");
    mvwprintw(m_pWin, row++, COL_5, "%*" PRIu64, COL_5_WIDTH, m_pStats->TotalPkts());

	mvwprintw(m_pWin, row, COL_0, "%s", "Data bytes");
    mvwprintw(m_pWin, row++, COL_5, "%*" PRIu64, COL_5_WIDTH, m_pStats->TotalBytes());

    mvwprintw(m_pWin, row, COL_0, "%s", "Wire bytes");
    mvwprintw(m_pWin, row++, COL_5, "%*" PRIu64, COL_5_WIDTH, m_pStats->TotalWireBytes());


    mvwprintw(m_pWin, row, COL_0, "%s", "Data Bandwidth (bps)");
    Base10ToSIStr(m_pStats->Bandwidth(), tmpStr);
    mvwprintw(m_pWin, row++, COL_5, "%*s", COL_5_WIDTH, tmpStr);

    mvwprintw(m_pWin, row, COL_0, "%s", "Wire Bandwidth (bps)");
    Base10ToSIStr(m_pStats->WireBandwidth(), tmpStr);
    mvwprintw(m_pWin, row++, COL_5, "%*s", COL_5_WIDTH, tmpStr);


    mvwprintw(m_pWin, row, COL_0, "%s", "Peak Data Bandwidth (bps)");
    Base10ToSIStr(m_pStats->PeakBandwidth(), tmpStr);
    mvwprintw(m_pWin, row++, COL_5, "%*s", COL_5_WIDTH, tmpStr);

    mvwprintw(m_pWin, row, COL_0, "%s", "Peak Wire Bandwidth (bps)");
    Base10ToSIStr(m_pStats->PeakWireBandwidth(), tmpStr);
    mvwprintw(m_pWin, row++, COL_5, "%*s", COL_5_WIDTH, tmpStr);
}
