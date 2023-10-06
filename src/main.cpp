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
#include "iphdr.h"
#include "ip_parser.h"

static NetDataList m_list;

#define MAC_FORMAT "%02x:%02x:%02x:%02x:%02x:%02x"
#define MAC_VARS(var) (var)[0],(var)[1],(var)[2],(var)[3],(var)[4],(var)[5]

#define IP_FORMAT "%u.%u.%u.%u"
#define IP_VARS(var)  (((var)>>24)&0xff), (((var)>>16)&0xff), (((var)>>8)&0xff), (((var)>>0)&0xff)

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

short curs_color(int fg)
{
    switch (7 & fg) {           /* RGB */
    case 0:                     /* 000 */
        return (COLOR_BLACK);
    case 1:                     /* 001 */
        return (COLOR_BLUE);
    case 2:                     /* 010 */
        return (COLOR_GREEN);
    case 3:                     /* 011 */
        return (COLOR_CYAN);
    case 4:                     /* 100 */
        return (COLOR_RED);
    case 5:                     /* 101 */
        return (COLOR_MAGENTA);
    case 6:                     /* 110 */
        return (COLOR_YELLOW);
    case 7:                     /* 111 */
        return (COLOR_WHITE);
    }
    return COLOR_WHITE;
}

int colornum(int fg, int bg)
{
    int B, bbb, ffff;

    B = 1 << 7;
    bbb = (7 & bg) << 4;
    ffff = 7 & fg;

    return (B | bbb | ffff);
}
void init_colorpairs(void)
{
    int fg, bg;
    int colorpair;

    for (bg = 0; bg <= 7; bg++) {
        for (fg = 0; fg <= 7; fg++) {
            colorpair = colornum(fg, bg);
            init_pair(colorpair, curs_color(fg), curs_color(bg));
        }
    }
}

int is_bold(int fg)
{
    /* return the intensity bit */

    int i;

    i = 1 << 3;
    return (i & fg);
}

void setcolor(WINDOW *win, int fg, int bg)
{
    /* set the color pair (colornum) and bold/bright (A_BOLD) */

    wattron(win, COLOR_PAIR(colornum(fg, bg)));
    if (is_bold(fg)) {
        wattron(win, A_BOLD);
    }
    else
    {
        wattroff(win, A_BOLD);
    }
}

void unsetcolor(WINDOW *win, int fg, int bg)
{
    /* unset the color pair (colornum) and
       bold/bright (A_BOLD) */

    wattroff(win, COLOR_PAIR(colornum(fg, bg)));
    if (is_bold(fg)) {
        wattroff(win, A_BOLD);
    }
}

void GuiThread(void)
{   
    initscr();
    start_color();
    cbreak();
    keypad(stdscr, TRUE);
    noecho();

    init_colorpairs();

    WINDOW *win = newwin(LINES, COLS, 0, 0);
    
    setcolor(win, 3, 0);

    box(win, 0 , 0);
    wborder(win, ' ', ' ', '-', ' ', ' ', ' ', ' ', ' ');
    
    int row =1;
	mvwprintw(win, row, COL_0, "%s", "Dst MAC");
    mvwprintw(win, row, COL_1, "%s", "Src MAC");
    mvwprintw(win, row, COL_2, "%s", "VID");
    mvwprintw(win, row, COL_3, "%s", "PCP");
    mvwprintw(win, row, COL_4, "%s", "Type");
    mvwprintw(win, row, COL_5, "%s", "Pkts");
    mvwprintw(win, row, COL_6, "%s", "Bytes");
    mvwprintw(win, row, COL_7, "%s", "bps");
    unsetcolor(win, 3, 0);

    row++;

    while(1)
    {
        int row =2;

        uint64_t nowS = getTimeS();
        m_list.Lock();

        FOREACHNETDATAITEM(i)
        {
            struct NetDataItem *pItem = m_list.GetItem(i);

            if(pItem->isInUse)
            {
                m_list.Update(pItem);
                uint32_t ageS = nowS - (pItem->lastRxTimeUS/1000000);
                
                if(ageS <= 2)
                setcolor(win, 15, 0);
                else if(ageS <= 4)
                setcolor(win, 7, 0);
                else
                setcolor(win, 8, 0);
                
                mvwprintw(win, row, COL_0, MAC_FORMAT, MAC_VARS(pItem->ethHdr.dstMac));
                mvwprintw(win, row, COL_1, MAC_FORMAT, MAC_VARS(pItem->ethHdr.srcMac));
                mvwprintw(win, row, COL_2, "%4u", pItem->ethHdr.vid);
                mvwprintw(win, row, COL_3, "%3u", pItem->ethHdr.pcp);
                mvwprintw(win, row, COL_4, "%04x", pItem->ethHdr.ethType);
                mvwprintw(win, row, COL_5, "%7" PRIu64, pItem->totalPktCount);
                mvwprintw(win, row, COL_6, "%9" PRIu64, pItem->totalByteCount);
                mvwprintw(win, row, COL_7, "%9" PRIu32, pItem->bps);
                row++;

                if(pItem->ethHdr.ethType == ETH_TYPE_IPV4)
                {
                    setcolor(win, 1, 0);
                    mvwprintw(win, row, COL_0, "SrcIP: " IP_FORMAT " DstIP: " IP_FORMAT " Proto: %u", 
                        IP_VARS(pItem->ipHdr.dstIpAddress), IP_VARS(pItem->ipHdr.srcIpAddress), pItem->ipHdr.protocol);

                    if(pItem->ipHdr.protocol == IPPROTO_UDP)
                    {
                        setcolor(win, 2, 0);
                        mvwprintw(win, row, COL_4, "UDP Src: %u UDP Dst: %u",
                        (uint16_t)pItem->ipHdr.pPayload[0]<<8 |(uint16_t)pItem->ipHdr.pPayload[1],
                        (uint16_t)pItem->ipHdr.pPayload[2]<<8 |(uint16_t)pItem->ipHdr.pPayload[3]
                        );
                    }
                }
                row++;
            }
            else
            {
                wmove(win, row, COL_0);
                wclrtoeol(win);
                row++;
                wmove(win, row, COL_0);
                wclrtoeol(win);
                row++;
            }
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

            const uint8_t *pPayload;
            uint32_t payloadLen;
            if(EthParseHeader(pPacket, packetLen, &ethHdr, &pPayload, &payloadLen) == STATUS_OK)
            {

                if(ethHdr.ethType == ETH_TYPE_IPV4)
                {
                    IPHdr_t ipHdr = {0};
                    if(STATUS_OK == IPParsePacket(pPayload, payloadLen, &ipHdr))
                    {
                        m_list.AddOrUpdate(&ethHdr, &ipHdr, packetLen);
                    }
                    else
                    {
                        m_list.AddOrUpdate(&ethHdr, NULL, packetLen);
                    }
                }
                else
                {
                    m_list.AddOrUpdate(&ethHdr, NULL, packetLen);
                }
            }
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
