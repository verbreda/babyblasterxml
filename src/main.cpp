/*
  Copyright 2021-2022 David A. Verbree (david@verbree.org)
  
  Permission is hereby granted, free of charge, to any person obtaining a copy 
  of this software and associated documentation files (the "Software"), to deal 
  in the Software without restriction, including without limitation the rights 
  to use, copy, modify, merge, publish, distribute, sublicense, and/or sell 
  copies of the Software, and to permit persons to whom the Software is 
  furnished to do so, subject to the following conditions:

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

#include <iostream>
#include <thread>
#include "port.h"
#include <unistd.h>
#include <ncurses.h>

#include "common.h"
#include "netdatalist.h"

#include "pkt_parser.h"

#include "draw_common.h"
#include "draw_l2.h"
#include "draw_l3.h"
#include "draw_raw.h"
#include "draw_arp.h"
#include "draw_stats.h"


#define ctrl(x)           ((x) & 0x1f)


static NetDataList m_list;
static PortHandle_t m_port;
static bool running = true;
static int startDataIdx = 0;
static Mode_e m_mode = MODE_L2;
static bool g_pause = false;
static PktStats m_totalStats;

bool IsMacMe(uint8_t *pMac)
{
    if(memcmp(pMac, m_port.myMac, 6) == 0)
    {
        return true;
    }
    else
    {
        return false;
    }
}



void DrawHelpHeaders(WINDOW * win)
{
    int row = HEADER_ROW_START;

    setcolor(win, COLOR_CYAN, COLOR_BLACK);
    mvwprintw(win, row++, COL_S, "%s", "Help");
    mvwhline(win, row, COL_S, '-', COLS);
}



void DrawHeaders(WINDOW *win, Mode_e mode)
{
    DrawModeBar(win, mode);

    switch(mode)
    {
        case MODE_L2:
        DrawL2Headers(win, startDataIdx);
        break;
        case MODE_L3:
        DrawL3Headers(win, startDataIdx);
        break;
        case MODE_RAW:
        DrawRawHeaders(win, startDataIdx);
        break;
        case MODE_STATS:
        DrawStatsHeaders(win);
        break;
        case MODE_HELP:
        DrawHelpHeaders(win);
        break;
        case MODE_ARP:
        DrawARPHeaders(win);
        break;
        default:
        break;
    };
}

void DrawData(WINDOW *win, Mode_e mode)
{
    m_list.RemoveOld(ENTRY_EXPIRE_MS);
    switch(mode)
    {
        case MODE_L2:
        DrawL2Data(win, startDataIdx, m_list);
        break;
        case MODE_L3:
        DrawL3Data(win, startDataIdx, m_list);
        break;
        case MODE_RAW:
        DrawRawData(win, startDataIdx, m_list);
        break;
        case MODE_STATS:
        DrawStatsData(win, m_totalStats);
        break;
        case MODE_ARP:
        DrawARPData(win);
        break;
        case MODE_HELP:
        //DrawHelpData(win);
        break;
        default:
        break;
    };
}

void ChangeMode(WINDOW *win, Mode_e newmode)
{
    if((newmode >= MODE_L2) && (newmode <= MODE_HELP))
    {
        m_mode = newmode;
        startDataIdx = 0;
        wclear(win);
        DrawHeaders(win, m_mode);
    }
}

void ChangeScroll(WINDOW *win, int newStartDataIdx)
{
    startDataIdx = newStartDataIdx;
    wclear(win);
    DrawHeaders(win, m_mode);
}

void GuiThread(void)
{   
    WINDOW *win = initscr();
    start_color();
    raw();  //instead of cbreak(); so we can capture ctrl-c and exit gracefully
    noecho();
    init_colorpairs();
    keypad(win, TRUE);
    nodelay(win, TRUE);

    startDataIdx = 0;
    
    ChangeMode(win, MODE_L2);

    while(running)
    {
        int ch = toupper(wgetch(win));

        switch(ch)
        {
            case ctrl('c'):
            case 'Q':
            running = false;
            break;

            case '2':
            ChangeMode(win, MODE_L2);
            break;

            case '3':
            ChangeMode(win, MODE_L3);
            break;

            case 'R':
            ChangeMode(win, MODE_RAW);
            break;

            case 'S':
            ChangeMode(win, MODE_STATS);
            break;

            case 'A':
            ChangeMode(win, MODE_ARP);
            break;

            case KEY_PPAGE:
            if(startDataIdx >= 8)
            {
                ChangeScroll(win, startDataIdx-8);
            }
            break;

            case KEY_NPAGE:
            if(startDataIdx <NET_DATA_MAX_COUNT-9)
            {
                ChangeScroll(win, startDataIdx+8);
            }
            break;

            case KEY_UP:
            if(startDataIdx > 0)
            {
                ChangeScroll(win, startDataIdx-1);
            }
            break;

            case KEY_DOWN:
            if(startDataIdx <NET_DATA_MAX_COUNT-1)
            {
                ChangeScroll(win, startDataIdx+1);
            }
            break;

            case KEY_LEFT:
            ChangeMode(win, m_mode--);
            break;

            case KEY_RIGHT:
            ChangeMode(win, m_mode++);
            break;

            case 'P':
            g_pause = !g_pause;
            break;

            default:
            break;
        }

        if(!g_pause)
        {
            DrawData(win, m_mode);
            wrefresh(win);
        }
        usleep(50000);
    }
    endwin();
}


void CaptureThread(const char * iface)
{
    Status_t status = PortInit(&m_port, iface);
    if(status != STATUS_OK)
    {
        std::cout << "Port init error" <<std::endl;    
        return;
    }

    uint8_t pPacket[ETH_MAX_PKT_LEN_B];
    
    PktParser parser;

    while(running)
    {
        uint32_t packetLen = PortRecvRawPacket(&m_port, pPacket);
        
        if(packetLen == 0 )
        {
            usleep(6000);
            
        }
        else
        {
            if(parser.Parse(pPacket, packetLen) == STATUS_OK)
            {
                m_list.AddOrUpdate(parser);
                m_totalStats.AddToStats(packetLen);
                m_totalStats.UpdateBandwidth(3000);
            }
        }
    }

    PortClose(&m_port);
}


int main(int argc, char *argv[])
{

    std::thread captureThread(CaptureThread, argv[1]);
    std::thread guiThread(GuiThread);

    captureThread.join();
    guiThread.join();

    return 0;
}
