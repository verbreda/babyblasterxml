#include "draw_common.h"
#include "draw_help.h"


void DrawHelpHeaders(WINDOW * win)
{
    int row = HEADER_ROW_START;

    
    mvwprintw(win, row++, COL_S, "%s", "Help");
    mvwhline(win, row++, COL_S, '-', COLS);
    row++;

    setcolor(win, COLOR_BLACK, COLOR_CYAN);
    mvwprintw(win, row, COL_S, "%-*s", COLS, "Navigation");
    row++;
    setcolor(win, COLOR_CYAN, COLOR_BLACK);

    mvwprintw(win, row, COL_S, "%s", "left arrow");
    mvwprintw(win, row, COL_1, "%s", "change view to left");
    row++;
    mvwprintw(win, row, COL_S, "%s", "right arrow");
    mvwprintw(win, row, COL_1, "%s", "change view to right");
    row++;
    mvwprintw(win, row, COL_S, "%s", "2");
    mvwprintw(win, row, COL_1, "%s", "view Layer 2 packet data");
    row++;
    mvwprintw(win, row, COL_S, "%s", "3");
    mvwprintw(win, row, COL_1, "%s", "view Layer 3 packet data");
    row++;
    mvwprintw(win, row, COL_S, "%s", "r/R");
    mvwprintw(win, row, COL_1, "%s", "view raw/hex packet data");
    row++;
    mvwprintw(win, row, COL_S, "%s", "a/A");
    mvwprintw(win, row, COL_1, "%s", "view ARP data");
    row++;
    mvwprintw(win, row, COL_S, "%s", "s/S");
    mvwprintw(win, row, COL_1, "%s", "view cummulative stats");
    row++;


    setcolor(win, COLOR_BLACK, COLOR_CYAN);
    mvwprintw(win, row, COL_S, "%-*s", COLS, "Scrolling");
    row++;
    setcolor(win, COLOR_CYAN, COLOR_BLACK);

    mvwprintw(win, row, COL_S, "%s", "up arrow");
    mvwprintw(win, row, COL_1, "%s", "move start row / scroll up");
    row++;
    mvwprintw(win, row, COL_S, "%s", "down arrow");
    mvwprintw(win, row, COL_1, "%s", "move start row / scroll down");
    row++;
    mvwprintw(win, row, COL_S, "%s", "page up");
    mvwprintw(win, row, COL_1, "%s", "move start row / scroll up 8 lines");
    row++;
    mvwprintw(win, row, COL_S, "%s", "page down");
    mvwprintw(win, row, COL_1, "%s", "move start row / scroll down 8 lines");
    row++;


    setcolor(win, COLOR_BLACK, COLOR_CYAN);
    mvwprintw(win, row, COL_S, "%-*s", COLS, "Operation");
    row++;
    setcolor(win, COLOR_CYAN, COLOR_BLACK);

    mvwprintw(win, row, COL_S, "%s", "p/P");
    mvwprintw(win, row, COL_1, "%s", "pause data capture");
    row++;
    mvwprintw(win, row, COL_S, "%s", "q/Q/ctrl-C");
    mvwprintw(win, row, COL_1, "%s", "quit");
    row++;
    
}

