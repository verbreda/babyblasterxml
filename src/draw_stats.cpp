#include "draw_common.h"
#include "draw_stats.h"
#include "netdatalist.h"


extern bool IsMacMe(uint8_t *pMac);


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


    mvwprintw(win, row, COL_0, "%s", "Total pkts");
    mvwprintw(win, row++, COL_5, "%*u", COL_5_WIDTH, totalStats.TotalPkts());

	mvwprintw(win, row, COL_0, "%s", "Total bytes");
    Base10ToSIStr(totalStats.TotalBytes(), tmpStr);
    mvwprintw(win, row++, COL_5, "%*s", COL_5_WIDTH, tmpStr);

    mvwprintw(win, row, COL_0, "%s", "Current Bandwidth (bps)");
    Base10ToSIStr(totalStats.Bandwidth(), tmpStr);
    mvwprintw(win, row++, COL_5, "%*s", COL_5_WIDTH, tmpStr);


    mvwprintw(win, row, COL_0, "%s", "Peak Bandwidth (bps)");
    Base10ToSIStr(totalStats.PeakBandwidth(), tmpStr);
    mvwprintw(win, row++, COL_5, "%*s", COL_5_WIDTH, tmpStr);

}
