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
#include "page_l2.h"
#include "page_l3.h"
#include "page_raw.h"
#include "page_arp.h"
#include "page_stats.h"
#include "page_help.h"
#include "page_ifaces.h"
#include "port_list.h"


#define ctrl(x)           ((x) & 0x1f)

static NetDataList m_list;
static PortPCAP m_port;
static bool g_running = true;
static uint32_t g_startDataIdx = 0;
static Mode_e g_mode = MODE_L2;
static bool g_pause = false;
static PktStats m_totalStats;
static ARPData m_arpData;
static PortList m_portList;

static PageIfaces * m_pPageIfaces;
static PageL2 * m_pPageL2;
static PageL3 * m_pPageL3;
static PageRaw * m_pPageRaw;
static PageARP * m_pPageARP;
static PageStats * m_pPageStats;
static PageHelp * m_pPageHelp;

PageBase *m_pCurrentPage = m_pPageL2;


#define PAGE_SCROLL_DEFAULT_COUNT (10)
 

void ChangeMode(WINDOW *win, Mode_e newmode)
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

        g_mode = newmode;
    }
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

    m_pPageIfaces = new PageIfaces(win, &m_portList);
    m_pPageL2 = new PageL2(win, &m_list);
    m_pPageL3 = new PageL3(win, &m_list);
    m_pPageRaw = new PageRaw(win, &m_list);
    m_pPageARP = new PageARP(win, &m_arpData);
    m_pPageStats = new PageStats(win, &m_totalStats);
    m_pPageHelp = new PageHelp(win);

    bool pageRefresh = true;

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
            pageRefresh = true;
            break;

            case '3':
            ChangeMode(win, MODE_L3);
            pageRefresh = true;
            break;

            case 'R':
            ChangeMode(win, MODE_RAW);
            pageRefresh = true;
            break;

            case 'S':
            ChangeMode(win, MODE_STATS);
            pageRefresh = true;
            break;

            case 'A':
            ChangeMode(win, MODE_ARP);
            pageRefresh = true;
            break;

            case 'H':
            case '?':
            ChangeMode(win, MODE_HELP);
            pageRefresh = true;
            break;

            case KEY_PPAGE:
            if(g_startDataIdx >= PAGE_SCROLL_DEFAULT_COUNT)
            {
                g_startDataIdx -= PAGE_SCROLL_DEFAULT_COUNT;
            }
            else
            {
                g_startDataIdx = 0;
            }
            pageRefresh = true;
            break;

            case KEY_NPAGE:
            if(g_startDataIdx < NET_DATA_MAX_COUNT - PAGE_SCROLL_DEFAULT_COUNT - 1)
            {
                g_startDataIdx += PAGE_SCROLL_DEFAULT_COUNT;
            }
            pageRefresh = true;
            break;

            case KEY_UP:
            if(g_startDataIdx > 0)
            {
                g_startDataIdx--;
            }
            pageRefresh = true;
            break;

            case KEY_DOWN:
            if(g_startDataIdx < NET_DATA_MAX_COUNT - 1)
            {
                g_startDataIdx++;
            }
            pageRefresh = true;
            break;

            case KEY_LEFT:
            ChangeMode(win, g_mode--);
            pageRefresh = true;
            break;

            case KEY_RIGHT:
            ChangeMode(win, g_mode++);
            pageRefresh = true;
            break;

            case 'P':
            g_pause = !g_pause;
            break;

            default:
            break;
        }

        if(!g_pause)
        {
            if(pageRefresh)
            {
                pageRefresh = false;
                wclear(win);
                DrawModeBar(win, g_mode);
                m_pCurrentPage->DrawHeaders();
            }
            
            m_list.RemoveOld(ENTRY_EXPIRE_MS);
            m_pCurrentPage->DrawData(g_startDataIdx);
            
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


    delete m_pPageL2;
    delete m_pPageL3;
    delete m_pPageRaw;
    delete m_pPageARP;
    delete m_pPageStats;
    delete m_pPageHelp;

    return 0;
}
