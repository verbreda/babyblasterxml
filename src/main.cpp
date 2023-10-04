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
#include "ether.h"
#include "ethhdr.h"
#include <unistd.h>
#include "netdatalist.h"

#include <ncurses.h>

static NetDataList m_list;

#define MAC_FORMAT "%02x:%02x:%02x:%02x:%02x:%02x"
#define MAC_VARS(var) (var)[0],(var)[1],(var)[2],(var)[3],(var)[4],(var)[5]

#define MAC_STR_LEN 17

#define COL_GAP 1

#define COL_0_WIDTH MAC_STR_LEN //dst mac
#define COL_1_WIDTH MAC_STR_LEN //src mac
#define COL_2_WIDTH 4 //vid
#define COL_3_WIDTH 3 //pcp
#define COL_4_WIDTH 4 //ethtype
#define COL_5_WIDTH 7 //pkt count
#define COL_6_WIDTH 9 //byte count
#define COL_7_WIDTH 9 //bandwidth bps

#define COL_0 2
#define COL_1 (COL_0 + COL_0_WIDTH + COL_GAP)
#define COL_2 (COL_1 + COL_1_WIDTH + COL_GAP)
#define COL_3 (COL_2 + COL_2_WIDTH + COL_GAP)
#define COL_4 (COL_3 + COL_3_WIDTH + COL_GAP)
#define COL_5 (COL_4 + COL_4_WIDTH + COL_GAP)
#define COL_6 (COL_5 + COL_5_WIDTH + COL_GAP)
#define COL_7 (COL_6 + COL_6_WIDTH + COL_GAP)


void GuiThread(void)
{   
    
    initscr();
    start_color();
    cbreak();
    keypad(stdscr, TRUE);
    noecho();


    init_pair(1, COLOR_CYAN, COLOR_BLACK);

    WINDOW *win = newwin(LINES, COLS, 0, 0);
    wattron(win, COLOR_PAIR(1));
    box(win, 0 , 0);
    wborder(win, '|', '|', '-', '-', '+', '+', '+', '+');
    
    int row =1;
	mvwprintw(win, row, COL_0, "%s", "Dst MAC");
    mvwprintw(win, row, COL_1, "%s", "Src MAC");
    mvwprintw(win, row, COL_2, "%s", "VID");
    mvwprintw(win, row, COL_3, "%s", "PCP");
    mvwprintw(win, row, COL_4, "%s", "Type");
    mvwprintw(win, row, COL_5, "%s", "Pkts");
    mvwprintw(win, row, COL_6, "%s", "Bytes");
    mvwprintw(win, row, COL_7, "%s", "bps");
    wattroff(win, COLOR_PAIR(1));
    row++;
	wrefresh(win);

    while(1)
    {
        int row =2;
        m_list.Lock();

        bool newEntry = false;
        FOREACHNETDATAITEM(i)
        {
            struct NetDataItem *pItem = m_list.GetItem(i);
            
            if(pItem->isInUse)
            {
                if((pItem->isChanged || pItem->isNew))
                {
                    mvwprintw(win, row, COL_0, MAC_FORMAT, MAC_VARS(pItem->ethHdr.dstMac));
                    mvwprintw(win, row, COL_1, MAC_FORMAT, MAC_VARS(pItem->ethHdr.srcMac));
                    mvwprintw(win, row, COL_2, "%4u", pItem->ethHdr.vid);
                    mvwprintw(win, row, COL_3, "%3u", pItem->ethHdr.pcp);
                    mvwprintw(win, row, COL_4, "%04x", pItem->ethHdr.ethType);
                    mvwprintw(win, row, COL_5, "%7" PRIu64, pItem->totalPktCount);
                    mvwprintw(win, row, COL_6, "%9" PRIu64, pItem->totalByteCount);
                    mvwprintw(win, row, COL_7, "%9" PRIu32, m_list.GetBandwidth(pItem, 5000));
                }
            }
            else
            {
                wmove(win, row, COL_0);
                wclrtoeol(win);
            }

            pItem->isChanged = false;
            pItem->isNew = false;
            row++;
        }

        m_list.Unlock();
        wrefresh(win);
        usleep(100000);
    }
}


void CaptureThread(const char * iface)
{
    std::cout << "Running capture thread" <<std::endl;


    PortHandle_t portCaptureHandle;
    Status_t status = PortInit(&portCaptureHandle, iface);
    if(status != STATUS_OK)
    {
        std::cout << "Port init error" <<std::endl;    
        return;
    }

    uint8_t pPacket[66000];
    
    
    uint64_t next1HzTimeoutUS = getTimeUS() + 1000000;

    while(1)
    {
        int packetLen = PortRecvRawPacket(&portCaptureHandle, pPacket);
        
        if(packetLen <=0 )
        {
            usleep(12300);
            
        }
        else
        {
            EthHdr_t ethHdr = {0};

            if(EthParseHeader(pPacket, packetLen, &ethHdr, NULL, NULL) == STATUS_OK)
            {
                m_list.AddOrUpdate(&ethHdr, packetLen);
            }
        }

        uint64_t now = getTimeUS();
        if(now >= next1HzTimeoutUS)
        {
            m_list.RemoveOldEntries();
            next1HzTimeoutUS = now + 1000000;
        }
    }
}


int main(int argc, char *argv[])
{

    std::thread captureThread(CaptureThread, argv[1]);
    std::thread guiThread(GuiThread);

    captureThread.join();
    guiThread.join();
}
