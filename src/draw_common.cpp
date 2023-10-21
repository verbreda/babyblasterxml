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
            int fgbg = (fg<<4) | bg;
            init_pair(fgbg, fg, bg);
        }
    }
}


void setcolor(WINDOW *win, int fg, int bg)
{
    int fgbg = ((fg & 0x7) << 4) | (bg & 0x7);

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

    if(mode == MODE_IFACES)
    {
        setcolor(win, COLOR_BLACK, COLOR_CYAN);
    }
    else
    {
        setcolor(win, COLOR_CYAN, COLOR_BLACK);
    }
    mvwprintw(win, row, col, "  IFaces  ");
    col+=8;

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