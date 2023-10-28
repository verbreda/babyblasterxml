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


#include "pages.h"
#include "page_l2.h"
#include "page_l3.h"
#include "page_raw.h"
#include "page_arp.h"
#include "page_stats.h"
#include "page_help.h"
#include "page_ifaces.h"

#include "data.h"
#include <unistd.h>

Pages::Pages()
{
    m_pWin = initscr();
    start_color();
    raw();  //instead of cbreak(); so we can capture ctrl-c and exit gracefully
    noecho();
    init_colorpairs();
    keypad(m_pWin, TRUE);
    nodelay(m_pWin, TRUE);

    m_pPageIfaces = new PageIfaces(m_pWin, GetPortList());
    m_pPageL2 = new PageL2(m_pWin, GetNetDataList());
    m_pPageL3 = new PageL3(m_pWin, GetNetDataList());
    m_pPageRaw = new PageRaw(m_pWin, GetNetDataList());
    m_pPageARP = new PageARP(m_pWin, GetARPData());
    m_pPageStats = new PageStats(m_pWin, GetTotalStats());
    m_pPageHelp = new PageHelp(m_pWin);

    m_pause = false;
    m_mode = MODE_IFACES;
    m_startDataIdx = 0;
    m_pCurrentPage = m_pPageIfaces;
}

Pages::~Pages()
{
    delete m_pPageIfaces;
    delete m_pPageL2;
    delete m_pPageL3;
    delete m_pPageRaw;
    delete m_pPageARP;
    delete m_pPageStats;
    delete m_pPageHelp;
}

void Pages::DrawModeBar()
{
    wclear(m_pWin);

    setcolor(m_pWin, COLOR_BLACK, COLOR_CYAN);

    int row = MODE_ROW;
    int col = COL_S;

    if(m_mode == MODE_IFACES)
    {
        setcolor(m_pWin, COLOR_BLACK, COLOR_CYAN);
    }
    else
    {
        setcolor(m_pWin, COLOR_CYAN, COLOR_BLACK);
    }
    mvwprintw(m_pWin, row, col, "  IFaces  ");
    col+=8;

    if(m_mode == MODE_L2)
    {
        setcolor(m_pWin, COLOR_BLACK, COLOR_CYAN);
    }
    else
    {
        setcolor(m_pWin, COLOR_CYAN, COLOR_BLACK);
    }
    mvwprintw(m_pWin, row, col, "   L2   ");
    col+=8;

    if(m_mode == MODE_L3)
    {
        setcolor(m_pWin, COLOR_BLACK, COLOR_CYAN);
    }
    else
    {
        setcolor(m_pWin, COLOR_CYAN, COLOR_BLACK);
    }
    mvwprintw(m_pWin, row, col, "   L3   ");
    col+=8;
    
    if(m_mode == MODE_RAW)
    {
        setcolor(m_pWin, COLOR_BLACK, COLOR_CYAN);
    }
    else
    {
        setcolor(m_pWin, COLOR_CYAN, COLOR_BLACK);
    }
    
    mvwprintw(m_pWin, row, col, "   RAW   ");
    col+=8;

    if(m_mode == MODE_STATS)
    {
        setcolor(m_pWin, COLOR_BLACK, COLOR_CYAN);
    }
    else
    {
        setcolor(m_pWin, COLOR_CYAN, COLOR_BLACK);
    }
    
    mvwprintw(m_pWin, row, col, "  STATS  ");
    col+=8;


    if(m_mode == MODE_ARP)
    {
        setcolor(m_pWin, COLOR_BLACK, COLOR_CYAN);
    }
    else
    {
        setcolor(m_pWin, COLOR_CYAN, COLOR_BLACK);
    }
    
    mvwprintw(m_pWin, row, col, "  ARP  ");
    col+=8;


    if(m_mode == MODE_HELP)
    {
        setcolor(m_pWin, COLOR_BLACK, COLOR_CYAN);
    }
    else
    {
        setcolor(m_pWin, COLOR_CYAN, COLOR_BLACK);
    }
    
    mvwprintw(m_pWin, row, col, "  HELP  ");
    col+=8;

    row++;
    
    setcolor(m_pWin, COLOR_CYAN, COLOR_BLACK);
    mvwhline(m_pWin, row, COL_S, '-', COLS);
}


void Pages::GuiThread(void)
{   

    bool pageRefresh = true;

    ChangeMode(MODE_IFACES);

    while(IsRunning())
    {
        int ch = toupper(wgetch(m_pWin));


        //If consumed by the page, do not do further processing
        if(m_pCurrentPage->OnKeyPress(ch))
        {
            continue;
        }

        switch(ch)
        {
            case ctrl('c'):
            case 'Q':
            StopThreads();
            break;

            case '2':
            ChangeMode(MODE_L2);
            pageRefresh = true;
            break;

            case '3':
            ChangeMode(MODE_L3);
            pageRefresh = true;
            break;

            case 'R':
            ChangeMode(MODE_RAW);
            pageRefresh = true;
            break;

            case 'S':
            ChangeMode(MODE_STATS);
            pageRefresh = true;
            break;

            case 'A':
            ChangeMode(MODE_ARP);
            pageRefresh = true;
            break;

            case 'H':
            case '?':
            ChangeMode(MODE_HELP);
            pageRefresh = true;
            break;

            case KEY_PPAGE:
            if(m_startDataIdx >= PAGE_SCROLL_DEFAULT_COUNT)
            {
                m_startDataIdx -= PAGE_SCROLL_DEFAULT_COUNT;
            }
            else
            {
                m_startDataIdx = 0;
            }
            pageRefresh = true;
            break;

            case KEY_NPAGE:
            if(m_startDataIdx < m_pCurrentPage->PageMaxItems() - PAGE_SCROLL_DEFAULT_COUNT - 1)
            {
                m_startDataIdx += PAGE_SCROLL_DEFAULT_COUNT;
            }
            pageRefresh = true;
            break;

            case KEY_UP:
            if(m_startDataIdx > 0)
            {
                m_startDataIdx--;
            }
            pageRefresh = true;
            break;

            case KEY_DOWN:
            if(m_startDataIdx < m_pCurrentPage->PageMaxItems() - 1)
            {
                m_startDataIdx++;
            }
            pageRefresh = true;
            break;

            case KEY_LEFT:
            ChangeMode(m_mode--);
            pageRefresh = true;
            break;

            case KEY_RIGHT:
            ChangeMode(m_mode++);
            pageRefresh = true;
            break;

            case 'P':
            m_pause = !m_pause;
            break;

            default:
            break;
        }


        if(!m_pause)
        {
            if(pageRefresh)
            {
                pageRefresh = false;
                wclear(m_pWin);
                DrawModeBar();
                m_pCurrentPage->DrawHeaders();
            }
            
            GetNetDataList()->RemoveOld(ENTRY_EXPIRE_MS);
            m_pCurrentPage->DrawData(m_startDataIdx);
            
            wrefresh(m_pWin);
        }
        usleep(50000);
    }
    endwin();
}


void Pages::ChangeMode(Mode_e newmode)
{
    if((newmode >= MODE_IFACES) && (newmode <= MODE_HELP))
    {
        switch(newmode)
        {
            case MODE_IFACES:
            m_pCurrentPage = m_pPageIfaces;
            break;
            case MODE_L2:
            m_pCurrentPage = m_pPageL2;
            break;
            case MODE_L3:
            m_pCurrentPage = m_pPageL3;
            break;
            case MODE_RAW:
            m_pCurrentPage = m_pPageRaw;
            break;
            case MODE_STATS:
            m_pCurrentPage = m_pPageStats;
            break;
            case MODE_HELP:
            m_pCurrentPage = m_pPageHelp;
            break;
            case MODE_ARP:
            m_pCurrentPage = m_pPageARP;
            break;
            
            default:
            m_pCurrentPage = m_pPageL2;
            break;
        };

        m_mode = newmode;
    }
}
