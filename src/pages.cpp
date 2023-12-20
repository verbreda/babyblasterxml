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
#include "page_igmp.h"
#include "page_arp.h"
#include "page_stats.h"
#include "page_help.h"
#include "page_ifaces.h"
#include "page_gen.h"
#include "page_pkts.h"
#include "page_log.h"
#include "data.h"
#include <unistd.h>

void Pages::ShowSplash(WINDOW * win)
{
    wclear(win);

    setbackground(win, NORMAL_FG_COLOR, PRIMARY_BG_COLOR);
    
    const char * shark =
    " ____          ______     __   _____ _    _          _____  _  __\n"
    "|  _ \\   /\\   |  _ \\ \\   / /  / ____| |  | |   /\\   |  __ \\| |/ /\n"
    "| |_) | /  \\  | |_) \\ \\_/ /  | (___ | |__| |  /  \\  | |__) | ' / \n"
    "|  _ < / /\\ \\ |  _ < \\   /    \\___ \\|  __  | / /\\ \\ |  _  /|  <  \n"
    "| |_) / ____ \\| |_) | | |     ____) | |  | |/ ____ \\| | \\ \\| . \\ \n"
    "|____/_/    \\_\\____/  |_|    |_____/|_|  |_/_/    \\_\\_|  \\_\\_|\\_\\\n"
    "\n"
    "Network Sniffer\n"
    "\n"
    "Copyright (c) 2023 David Verbree\n"
    "\n"
    "MIT License. See LICENSE file for full license text.\n"
    ;

    uint32_t row = 0;
    uint32_t col = 0;

    setcolor(win, HEADER_FG_COLOR, HEADER_BG_COLOR);

    for(uint32_t i =0; i< strlen(shark); i++)
    {
        switch(shark[i])
        {
            default:
            mvwaddch(win, row, col++, shark[i]);
            break;
            case '\n':
            row++;
            col = 0;
            break;
        }
    }

    wrefresh(win);
    sleep(2);
}

Pages::Pages(Data &data) : m_data(data)
{
    m_pWin = initscr();
    
    start_color();
    raw();  //instead of cbreak(); so we can capture ctrl-c and exit gracefully
    noecho();
    init_colorpairs();
    keypad(m_pWin, TRUE);
    nodelay(m_pWin, TRUE);


    ShowSplash(m_pWin);

    m_pages[MODE_IFACES] = new PageIfaces(m_pWin, m_data);
    m_pages[MODE_L2] = new PageL2(m_pWin, m_data);
    m_pages[MODE_L3] =new PageL3(m_pWin, m_data);
    m_pages[MODE_RAW] = new PageRaw(m_pWin, m_data);
    m_pages[MODE_LOG] = new PageLog(m_pWin, m_data);
    m_pages[MODE_ARP] = new PageARP(m_pWin, m_data);
    m_pages[MODE_IGMP] = new PageIGMP(m_pWin, m_data);
    m_pages[MODE_STATS] = new PageStats(m_pWin, m_data);
    m_pages[MODE_GEN] = new PageGen(m_pWin, m_data);
    m_pages[MODE_PKTS] = new PagePkts(m_pWin, m_data);
    m_pages[MODE_HELP] = new PageHelp(m_pWin, m_data);

    m_mode = MODE_IFACES;
    m_pCurrentPage = m_pages[MODE_IFACES];
    m_refreshPage = true;



}

Pages::~Pages()
{
    for(Mode_e m = MODE_IFACES; m < MODE_COUNT; ++m)
    {
        delete m_pages[m];
    }
}

void Pages::DrawStatusBar()
{
    setcolor(m_pWin, STATUS_FG_COLOR, STATUS_BG_COLOR);
    mvwprintw(m_pWin, PAGE_STATUS_ROW, 0, "%-*s", COLS, " ");

    mvwprintw(m_pWin, PAGE_STATUS_ROW, COLS-48, "Pkts RX: %lu", m_data.Stats.TotalPkts());
    
    mvwprintw(m_pWin, PAGE_STATUS_ROW, COLS-28, "RX: ");
    if(m_data.Ports.CapturingCount() > 0 )
    {
        setcolor(m_pWin, STATUS_ENABLE_FG_COLOR, STATUS_BG_COLOR);
        mvwprintw(m_pWin, PAGE_STATUS_ROW, COLS-25, "on");
    }
    else
    {
        setcolor(m_pWin, STATUS_DISABLE_FG_COLOR, STATUS_BG_COLOR);
        mvwprintw(m_pWin, PAGE_STATUS_ROW, COLS-25, "off");
    }
    setcolor(m_pWin, STATUS_FG_COLOR, STATUS_BG_COLOR);


    mvwprintw(m_pWin, PAGE_STATUS_ROW, COLS-20, "TX: ");
    if(m_data.Ports.TransmittingCount() > 0)
    {
        setcolor(m_pWin, STATUS_ENABLE_FG_COLOR, STATUS_BG_COLOR);
        mvwprintw(m_pWin, PAGE_STATUS_ROW, COLS-17, "on");
    }
    else
    {
        setcolor(m_pWin, STATUS_DISABLE_FG_COLOR, STATUS_BG_COLOR);
        mvwprintw(m_pWin, PAGE_STATUS_ROW, COLS-17, "off");
    }
    setcolor(m_pWin, STATUS_FG_COLOR, STATUS_BG_COLOR);

    mvwprintw(m_pWin, PAGE_STATUS_ROW, COLS-12, "Updates: ");
    if(m_data.IsPaused())
    {
        setcolor(m_pWin, STATUS_DISABLE_FG_COLOR, STATUS_BG_COLOR);
        mvwprintw(m_pWin, PAGE_STATUS_ROW, COLS-3, "off");
    }
    else
    {
        setcolor(m_pWin, STATUS_ENABLE_FG_COLOR, STATUS_BG_COLOR);
        mvwprintw(m_pWin, PAGE_STATUS_ROW, COLS-3, "on");
    }
    setcolor(m_pWin, STATUS_FG_COLOR, STATUS_BG_COLOR);

}

void Pages::DrawModeBar()
{
    int row = 0;
    int col = 0;

    setcolor(m_pWin, MENU_FG_COLOR, MENU_BG_COLOR);
    mvwprintw(m_pWin, row, col, "  %-*s", 1, " ");
    col = 1;
    
    for(Mode_e m = MODE_IFACES; m < MODE_COUNT; ++m)
    {
        if(m_mode == m)
        {
            setcolor(m_pWin, MENU_SELECTED_FG_COLOR, MENU_SELECTED_BG_COLOR);
        }
        else
        {
            setcolor(m_pWin, MENU_FG_COLOR, MENU_BG_COLOR);;
        }

        mvwprintw(m_pWin, row, col, " %-*s", 8, m_pages[m]->Title());
        col+=6;
    }

    setcolor(m_pWin, MENU_FG_COLOR, MENU_BG_COLOR);
    mvwprintw(m_pWin, row, col, "  %-*s", COLS-col-2, " ");
    setcolor(m_pWin, NORMAL_FG_COLOR, NORMAL_BG_COLOR);
}

void Pages::GuiThread(void)
{
    m_refreshPage = true;

    ChangeMode(MODE_IFACES);

    while(m_data.IsRunning())
    {
        int ch = wgetch(m_pWin);
        if(ch != -1)
        {
            //If consumed by the page, do not do further processing
            if(m_pCurrentPage->OnKeyPress(ch))
            {
                m_refreshPage = true;
            }
            else
            {
                switch(ch)
                {
                    case ctrl('c'):
                    case 'Q':
                    case 'q':
                    m_data.StopThreads();
                    break;

                    case '?':
                    ChangeMode(MODE_HELP);
                    m_refreshPage = true;
                    break;

                    case KEY_LEFT:
                    ChangeMode(m_mode-1);
                    m_refreshPage = true;
                    break;

                    case KEY_RIGHT:
                    ChangeMode(m_mode+1);
                    m_refreshPage = true;
                    break;

                    case 'R':
                    m_data.LoadConfig();
                    break;

                    case 'S':
                    m_data.SaveConfig();
                    break;

                    case 'P':
                    case 'p':
                    m_data.Pause();
                    break;

                    default:
                    break;
                }
            }
        }

        if(!m_data.IsPaused())
        {
            m_data.Streams.RemoveOld(ENTRY_EXPIRE_MS);
            m_data.UpdateStats();
        }

        if(m_refreshPage)
        {
            m_refreshPage = false;
            wclear(m_pWin);

            setbackground(m_pWin, NORMAL_FG_COLOR, PRIMARY_BG_COLOR);
            
            DrawModeBar();
            m_pCurrentPage->DrawHeaders();
        }
        
        m_pCurrentPage->DrawData();
        DrawStatusBar();
        
        wrefresh(m_pWin);
        
        usleep(50000);
    }
    endwin();
}


void Pages::ChangeMode(Mode_e newmode)
{
    if((newmode >= MODE_IFACES) && (newmode <= MODE_HELP))
    {
        m_pCurrentPage = m_pages[newmode];
        m_mode = newmode;
    }
}
