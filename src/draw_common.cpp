#include "draw_common.h"


MACAddress m_myMAC;
IPv4Address m_myIPv4;


void MACSet(MACAddress mac)
{
    m_myMAC = mac;
}

MACAddress MACGet(void)
{
    return m_myMAC;
}


void IPv4Set(IPv4Address ipv4)
{
    m_myIPv4 = ipv4;
}

IPv4Address IPv4Get(void)
{
    return m_myIPv4;
}

void init_colorpairs(void)
{
    for (int bg = 0; bg <= 7; bg++) 
    {
        for (int fg = 0; fg <= 7; fg++) 
        {
            int fgbg = (fg<<3) | bg;
            init_pair(fgbg, fg, bg);
        }
    }
}


void setcolor(WINDOW *win, int fg, int bg)
{
    int fgbg = ((fg & 0x7) << 3) | (bg & 0x7);

    wattron(win, COLOR_PAIR(fgbg));
    if (fg & COLOR_BRIGHT) 
    {
        wattron(win, A_BOLD);
    }
    else
    {
        wattroff(win, A_BOLD);
    }
}

void DrawModeBar(WINDOW *win, int mode)
{
    wclear(win);

    setcolor(win, COLOR_BLACK, COLOR_CYAN);

    int row = MODE_ROW;
    int col = COL_S;

    if(mode == MODE_L2)
    {
        setcolor(win, COLOR_BLACK, COLOR_CYAN);
    }
    else
    {
        setcolor(win, COLOR_CYAN, COLOR_BLACK);
    }
    mvwprintw(win, row, col, "   L2   ");
    col+=8;

    if(mode == MODE_L3)
    {
        setcolor(win, COLOR_BLACK, COLOR_CYAN);
    }
    else
    {
        setcolor(win, COLOR_CYAN, COLOR_BLACK);
    }
    mvwprintw(win, row, col, "   L3   ");
    col+=8;
    
    if(mode == MODE_RAW)
    {
        setcolor(win, COLOR_BLACK, COLOR_CYAN);
    }
    else
    {
        setcolor(win, COLOR_CYAN, COLOR_BLACK);
    }
    
    mvwprintw(win, row, col, "   RAW   ");
    col+=8;

    if(mode == MODE_STATS)
    {
        setcolor(win, COLOR_BLACK, COLOR_CYAN);
    }
    else
    {
        setcolor(win, COLOR_CYAN, COLOR_BLACK);
    }
    
    mvwprintw(win, row, col, "  STATS  ");
    col+=8;


    if(mode == MODE_ARP)
    {
        setcolor(win, COLOR_BLACK, COLOR_CYAN);
    }
    else
    {
        setcolor(win, COLOR_CYAN, COLOR_BLACK);
    }
    
    mvwprintw(win, row, col, "  ARP  ");
    col+=8;


    if(mode == MODE_HELP)
    {
        setcolor(win, COLOR_BLACK, COLOR_CYAN);
    }
    else
    {
        setcolor(win, COLOR_CYAN, COLOR_BLACK);
    }
    
    mvwprintw(win, row, col, "  HELP  ");
    col+=8;

    row++;
    
    setcolor(win, COLOR_CYAN, COLOR_BLACK);
    mvwhline(win, row, COL_S, '-', COLS);
}