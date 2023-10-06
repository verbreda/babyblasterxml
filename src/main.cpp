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


static NetDataList m_list;


#define COL_GAP 1

#define COL_S_WIDTH 1
#define COL_0_WIDTH MAC_STR_LEN //dst mac
#define COL_1_WIDTH MAC_STR_LEN //src mac
#define COL_2_WIDTH 4 //ethtype
#define COL_3_WIDTH 4 //vid
#define COL_4_WIDTH 3 //pcp
#define COL_5_WIDTH 7 //pkt count
#define COL_6_WIDTH 9 //byte count
#define COL_7_WIDTH 9 //bandwidth bps

#define COL_S 0
#define COL_0 (COL_S + COL_S_WIDTH + COL_GAP)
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
    mvwprintw(win, row, COL_S, "%s", "L");
	mvwprintw(win, row, COL_0, "%s", "Dst");
    mvwprintw(win, row, COL_1, "%s", "Src");
    mvwprintw(win, row, COL_2, "%s", "Type");
    mvwprintw(win, row, COL_3, "%s", "VID");
    mvwprintw(win, row, COL_4, "%s", "PCP");
    mvwprintw(win, row, COL_5, "%s", "Pkts");
    mvwprintw(win, row, COL_6, "%s", "Bytes");
    mvwprintw(win, row, COL_7, "%s", "BPS");
    unsetcolor(win, 3, 0);

    row++;

    while(1)
    {
        int row =2;

        uint64_t nowUS = getTimeUS();
        m_list.Lock();

        FOREACHNETDATAITEM(i)
        {
            struct NetDataItem *pItem = m_list.GetItem(i);

            if(pItem->isInUse)
            {
                m_list.Update(pItem);
                uint32_t ageUS = nowUS - pItem->lastRxTimeUS;
                
                //If new entry, make brighter
                if(ageUS <= ENTRY_EXPIRE_US/2)
                {
                    setcolor(win, 15, 0);
                }
                else
                {
                    setcolor(win, 7, 0);
                    //setcolor(win, 8, 0);
                }
                
                mvwprintw(win, row, COL_S, "2");
                mvwprintw(win, row, COL_0, MAC_FORMAT, MAC_VARS(pItem->parsedPkt.ethHdr.dstMac));
                mvwprintw(win, row, COL_1, MAC_FORMAT, MAC_VARS(pItem->parsedPkt.ethHdr.srcMac));
                char ethTypeStr[10];
                EthTypeToStr(pItem->parsedPkt.ethHdr.ethType, ethTypeStr);
                mvwprintw(win, row, COL_2, "%s", ethTypeStr);
                mvwprintw(win, row, COL_3, "%4u", pItem->parsedPkt.ethHdr.vid);
                mvwprintw(win, row, COL_4, "%3u", pItem->parsedPkt.ethHdr.pcp);
                mvwprintw(win, row, COL_5, "%7" PRIu64, pItem->totalPktCount);
                mvwprintw(win, row, COL_6, "%9" PRIu64, pItem->totalByteCount);
                mvwprintw(win, row, COL_7, "%9" PRIu32, pItem->bps);
                row++;

                if(pItem->parsedPkt.ipHdr.isValid)
                {
                    //If new entry, make brighter
                    if(ageUS <= ENTRY_EXPIRE_US/2)
                    {
                        setcolor(win, 10, 0);
                    }
                    else
                    {
                        setcolor(win, 2, 0);
                    }

                    mvwprintw(win, row, COL_S, "3");
                    mvwprintw(win, row, COL_0, IP_FORMAT, 
                        IP_VARS(pItem->parsedPkt.ipHdr.dstIpAddress));
                    mvwprintw(win, row, COL_1, IP_FORMAT,
                        IP_VARS(pItem->parsedPkt.ipHdr.srcIpAddress));
                    mvwprintw(win, row, COL_2, "%u",
                        pItem->parsedPkt.ipHdr.protocol);
                }
                row++;

                if(pItem->parsedPkt.udpHdr.isValid)
                {
                    //If new entry, make brighter
                    if(ageUS <= ENTRY_EXPIRE_US/2)
                    {
                        setcolor(win, 11, 0);
                    }
                    else
                    {
                        setcolor(win, 3, 0);
                    }

                    char srcPortStr[10];
                    char dstPortStr[10];
                    UDPPortToStr(pItem->parsedPkt.udpHdr.srcPort, srcPortStr);
                    UDPPortToStr(pItem->parsedPkt.udpHdr.dstPort, dstPortStr);
                    mvwprintw(win, row, COL_S, "4");
                    mvwprintw(win, row, COL_0, "%s", dstPortStr);
                    mvwprintw(win, row, COL_1, "%s",srcPortStr);
                }
                
                row++;
            }
            else
            {
                wmove(win, row, COL_S);
                wclrtoeol(win);
                row++;
                wmove(win, row, COL_S);
                wclrtoeol(win);
                row++;
                wmove(win, row, COL_S);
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
    
    PktParser parser;

    while(1)
    {
        int packetLen = PortRecvRawPacket(&portCaptureHandle, pPacket);
        
        if(packetLen <=0 )
        {
            usleep(12300);
            
        }
        else
        {
            if(parser.Parse(pPacket, packetLen) == STATUS_OK)
            {
                m_list.AddOrUpdate(parser, packetLen);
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
