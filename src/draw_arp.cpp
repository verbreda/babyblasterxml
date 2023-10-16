#include "draw_common.h"
#include "draw_arp.h"
#include "netdatalist.h"


void DrawARPHeaders(WINDOW * win)
{
    int row = HEADER_ROW_START;

    setcolor(win, COLOR_CYAN, COLOR_BLACK);
    mvwprintw(win, row++, COL_S, "%s", "ARP");
    mvwhline(win, row, COL_S, '-', COLS);
}


void DrawARPData(WINDOW *win)
{
    
}
