/*
  Copyright 2023 David A. Verbree (david@verbree.org)
  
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
#include "arpdata.h"
#include "pkt_parser.h"

#include "draw_common.h"
#include "draw_l2.h"
#include "draw_l3.h"
#include "draw_raw.h"
#include "draw_arp.h"
#include "draw_stats.h"
#include "draw_help.h"


#define ctrl(x)           ((x) & 0x1f)


static NetDataList m_list;
static PortPCAP m_port;
static bool g_running = true;
static int g_startDataIdx = 0;
static Mode_e g_mode = MODE_L2;
static bool g_pause = false;
static PktStats m_totalStats;

static ARPData m_arpData;


void DrawHeaders(WINDOW *win, Mode_e mode)
{
    DrawModeBar(win, mode);

    switch(mode)
    {
        case MODE_L2:
        DrawL2Headers(win, g_startDataIdx);
        break;
        case MODE_L3:
        DrawL3Headers(win, g_startDataIdx);
        break;
        case MODE_RAW:
        DrawRawHeaders(win, g_startDataIdx);
        break;
        case MODE_STATS:
        DrawStatsHeaders(win);
        break;
        case MODE_HELP:
        DrawHelpHeaders(win);
        break;
        case MODE_ARP:
        DrawARPHeaders(win, g_startDataIdx);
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
        DrawL2Data(win, g_startDataIdx, m_list);
        break;
        case MODE_L3:
        DrawL3Data(win, g_startDataIdx, m_list);
        break;
        case MODE_RAW:
        DrawRawData(win, g_startDataIdx, m_list);
        break;
        case MODE_STATS:
        DrawStatsData(win, m_totalStats);
        break;
        case MODE_ARP:
        DrawARPData(win, g_startDataIdx, m_arpData);
        break;
        case MODE_HELP:
        break;
        default:
        break;
    };
}

void ChangeMode(WINDOW *win, Mode_e newmode)
{
    if((newmode >= MODE_L2) && (newmode <= MODE_HELP))
    {
        g_mode = newmode;
        g_startDataIdx = 0;
        wclear(win);
        DrawHeaders(win, g_mode);
    }
}

void ChangeScroll(WINDOW *win, int newStartDataIdx)
{
    g_startDataIdx = newStartDataIdx;
    wclear(win);
    DrawHeaders(win, g_mode);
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

    g_startDataIdx = 0;
    
    ChangeMode(win, MODE_L2);

    while(g_running)
    {
        int ch = toupper(wgetch(win));

        switch(ch)
        {
            case ctrl('c'):
            case 'Q':
            g_running = false;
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

            case 'H':
            case '?':
            ChangeMode(win, MODE_HELP);
            break;

            case KEY_PPAGE:
            if(g_startDataIdx >= 8)
            {
                ChangeScroll(win, g_startDataIdx-8);
            }
            break;

            case KEY_NPAGE:
            if(g_startDataIdx <NET_DATA_MAX_COUNT-9)
            {
                ChangeScroll(win, g_startDataIdx+8);
            }
            break;

            case KEY_UP:
            if(g_startDataIdx > 0)
            {
                ChangeScroll(win, g_startDataIdx-1);
            }
            break;

            case KEY_DOWN:
            if(g_startDataIdx <NET_DATA_MAX_COUNT-1)
            {
                ChangeScroll(win, g_startDataIdx+1);
            }
            break;

            case KEY_LEFT:
            ChangeMode(win, g_mode--);
            break;

            case KEY_RIGHT:
            ChangeMode(win, g_mode++);
            break;

            case 'P':
            g_pause = !g_pause;
            break;

            default:
            break;
        }

        if(!g_pause)
        {
            DrawData(win, g_mode);
            wrefresh(win);
        }
        usleep(50000);
    }
    endwin();
}


void CaptureThread(void)
{
    uint8_t pPacket[ETH_MAX_PKT_LEN_B];
    
    PktParser parser;

    while(g_running)
    {
        uint32_t packetLen = m_port.PortRecvRawPacket(pPacket);
        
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
                if(parser.arpHdr.isValid)
                {
                    m_arpData.AddMessage(parser.arpHdr);
                }
            }
        }
    }

    m_port.PortClose();
}


int main(int argc, char *argv[])
{
    if(argc != 2)
    {
        std:: cout << "Invalid number or parameters." << std::endl;
        std:: cout << "Syntax is: \"nv <inteface>\"" << std::endl;
        return -1;
    }

    Status_t status = m_port.PortInit(argv[1]);
    if(status != STATUS_OK)
    {
        std::cout << "Could not initialize capture on interface" <<std::endl;
        return -1;
    }

    MACSet(m_port.GetMACAddress());
    IPv4Set(m_port.GetIPv4Address());

    std::thread captureThread(CaptureThread);
    std::thread guiThread(GuiThread);

    captureThread.join();
    guiThread.join();

    return 0;
}
