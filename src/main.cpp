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



#define COL_GAP 2

#define COL_S_WIDTH 3
#define COL_0_WIDTH MAC_STR_LEN //mac/ip
#define COL_1_WIDTH 6           //ethtype/ports
#define COL_2_WIDTH 4           //vid/pcp
#define COL_3_WIDTH 7 //pkt count
#define COL_4_WIDTH 9 //byte count
#define COL_5_WIDTH 9 //bandwidth bps

#define COL_S 0
#define COL_0 (COL_S + COL_S_WIDTH + COL_GAP)
#define COL_1 (COL_0 + COL_0_WIDTH + COL_GAP)
#define COL_2 (COL_1 + COL_1_WIDTH + COL_GAP)
#define COL_3 (COL_2 + COL_2_WIDTH + COL_GAP)
#define COL_4 (COL_3 + COL_3_WIDTH + COL_GAP)
#define COL_5 (COL_4 + COL_4_WIDTH + COL_GAP)


#define COLOR_BRIGHT 0x8

/* colors */
#define COLOR_BRIGHT_BLACK    (COLOR_BLACK  | COLOR_BRIGHT)
#define COLOR_BRIGHT_RED	  (COLOR_RED	| COLOR_BRIGHT)
#define COLOR_BRIGHT_GREEN	  (COLOR_GREEN	| COLOR_BRIGHT)
#define COLOR_BRIGHT_YELLOW   (COLOR_YELLOW | COLOR_BRIGHT)
#define COLOR_BRIGHT_BLUE	  (COLOR_BLUE	| COLOR_BRIGHT)
#define COLOR_BRIGHT_MAGENTA  (COLOR_MAGENTA| COLOR_BRIGHT)
#define COLOR_BRIGHT_CYAN	  (COLOR_CYAN	| COLOR_BRIGHT)
#define COLOR_BRIGHT_WHITE	  (COLOR_WHITE	| COLOR_BRIGHT)

#define MODE_ROW 0
#define HEADER_ROW_START 2
#define DATA_ROW_START 5


static NetDataList m_list;

static PortHandle_t portCaptureHandle;

static bool running = true;
static int startDataIdx = 0;
static int mode = 2;
static bool g_pause = false;

static PktStats m_totalStats;

bool IsMacMe(uint8_t *pMac)
{
    if(memcmp(pMac, portCaptureHandle.myMac, 6) == 0)
    {
        return true;
    }
    else
    {
        return false;
    }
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

    if(mode == 2)
    {
        setcolor(win, COLOR_BLACK, COLOR_CYAN);
    }
    else
    {
        setcolor(win, COLOR_CYAN, COLOR_BLACK);
    }
    mvwprintw(win, row, col, "   L2   ");
    col+=8;

    if(mode == 3)
    {
        setcolor(win, COLOR_BLACK, COLOR_CYAN);
    }
    else
    {
        setcolor(win, COLOR_CYAN, COLOR_BLACK);
    }
    mvwprintw(win, row, col, "   L3   ");
    col+=8;
    
    if(mode == 4)
    {
        setcolor(win, COLOR_BLACK, COLOR_CYAN);
    }
    else
    {
        setcolor(win, COLOR_CYAN, COLOR_BLACK);
    }
    
    mvwprintw(win, row, col, "   HEX   ");
    col+=8;

    if(mode == 5)
    {
        setcolor(win, COLOR_BLACK, COLOR_CYAN);
    }
    else
    {
        setcolor(win, COLOR_CYAN, COLOR_BLACK);
    }
    
    mvwprintw(win, row, col, "  STATS  ");
    col+=8;

    row++;
    
    setcolor(win, COLOR_CYAN, COLOR_BLACK);
    mvwhline(win, row, COL_S, '-', COLS);
}

void DrawL2Headers(WINDOW * win)
{
    int row = HEADER_ROW_START;       
    setcolor(win, COLOR_CYAN, COLOR_BLACK);
    mvwprintw(win, row, COL_S, "%*s", COL_S_WIDTH, "Idx");
	mvwprintw(win, row, COL_0, "%s", "Dst MAC");
    mvwprintw(win, row+1, COL_0, "%s", "Src MAC");
    mvwprintw(win, row, COL_1, "%s", "Type");
    mvwprintw(win, row, COL_2, "%*s", COL_2_WIDTH, "VID");
    mvwprintw(win, row+1, COL_2, "%*s", COL_2_WIDTH, "PCP");
    mvwprintw(win, row, COL_3, "%*s", COL_3_WIDTH, "Total");
    mvwprintw(win, row+1, COL_3, "%*s", COL_3_WIDTH, "Pkts");
    mvwprintw(win, row, COL_4, "%*s", COL_4_WIDTH, "Total");
    mvwprintw(win, row+1, COL_4, "%*s", COL_4_WIDTH, "Bytes");
    mvwprintw(win, row, COL_5, "%*s", COL_5_WIDTH, "bps");
    mvwprintw(win, row+1, COL_5, "%*s", COL_5_WIDTH, "peak");
    row+=2;
    mvwhline(win, row, COL_S, '-', COLS);

    setcolor(win, COLOR_CYAN, COLOR_BLACK);
    
    row = DATA_ROW_START;
    FOREACHNETDISPLAYEDDATAITEM(i)
    {
        mvwprintw(win, row, COL_S, "%u", i);
        row+=2;
    }
}

void DrawL3Headers(WINDOW * win)
{  
    int row = HEADER_ROW_START;
    setcolor(win, COLOR_CYAN, COLOR_BLACK);
    mvwprintw(win, row, COL_S, "%*s", COL_S_WIDTH, "Idx");
	mvwprintw(win, row, COL_0, "%s", "Dst IP");
    mvwprintw(win, row+1, COL_0, "%s", "Src IP");   

    mvwprintw(win, row, COL_1, "%*s", COL_1_WIDTH, "DPort");
    mvwprintw(win, row+1, COL_1, "%*s", COL_1_WIDTH, "SPort");

    mvwprintw(win, row, COL_2, "%*s", COL_2_WIDTH, "Prot");
    mvwprintw(win, row, COL_3, "%*s", COL_3_WIDTH, "Total");
    mvwprintw(win, row+1, COL_3, "%*s", COL_3_WIDTH, "Pkts");
    mvwprintw(win, row, COL_4, "%*s", COL_4_WIDTH, "Total");
    mvwprintw(win, row+1, COL_4, "%*s", COL_4_WIDTH, "Bytes");
    mvwprintw(win, row, COL_5, "%*s", COL_5_WIDTH, "bps");
    mvwprintw(win, row+1, COL_5, "%*s", COL_5_WIDTH, "peak");
    row+=2;
    mvwhline(win, row, COL_S, '-', COLS);

    setcolor(win, COLOR_CYAN, COLOR_BLACK);
    
    row = DATA_ROW_START;
    FOREACHNETDISPLAYEDDATAITEM(i)
    {
        mvwprintw(win, row, COL_S, "%u", i);
        row+=2;
    }
}


void DrawRawHeaders(WINDOW * win)
{
    int row = HEADER_ROW_START;

    setcolor(win, COLOR_CYAN, COLOR_BLACK);
    mvwprintw(win, row, COL_S, "%s", "Idx");
	mvwprintw(win, row, COL_0, "%s", "Dst MAC");
    mvwprintw(win, row+1, COL_0, "%s", "Src MAC");
    mvwprintw(win, row, COL_1, "%s", "PktLen (B)");
    row+=2;
    mvwhline(win, row, COL_S, '-', COLS);
}


void DrawStatsHeaders(WINDOW * win)
{
    int row = HEADER_ROW_START;

    setcolor(win, COLOR_CYAN, COLOR_BLACK);
    mvwprintw(win, row++, COL_S, "%s", "Cummulative Statistics");
    mvwhline(win, row, COL_S, '-', COLS);
}


void DrawL2Data(WINDOW *win)
{
    int row = DATA_ROW_START;

    char tmpStr[10];

    FOREACHNETDISPLAYEDDATAITEM(i)
    {
        struct NetDataItem *pItem = m_list.GetItem(i);

        if(pItem->IsInUse())
        {
            pItem->UpdateBandwidth(3000);
            PktParser pkt = pItem->ParsedPkt();

            //If new entry, make brighter
            if(pItem->AgeMS() <= ENTRY_EXPIRE_MS/2)
            {
                setcolor(win, COLOR_BRIGHT_WHITE, COLOR_BLACK);
            }
            else
            {
                setcolor(win, COLOR_WHITE, COLOR_BLACK);
            }

            if(IsMacMe(pkt.ethHdr.dstMac))
            {
                setcolor(win, COLOR_BRIGHT_YELLOW, COLOR_BLACK);
            }

            mvwprintw(win, row, COL_0, MAC_FORMAT, 
                MAC_VARS(pkt.ethHdr.dstMac));

            if(pItem->AgeMS() <= ENTRY_EXPIRE_MS/2)
            {
                setcolor(win, COLOR_BRIGHT_WHITE, COLOR_BLACK);
            }
            else
            {
                setcolor(win, COLOR_WHITE, COLOR_BLACK);
            }
            
            EthTypeToStr(pkt.ethHdr.ethType, tmpStr);
            mvwprintw(win, row, COL_1, "%s", tmpStr);
            mvwprintw(win, row, COL_2, "%4u", pkt.ethHdr.vid);
            mvwprintw(win, row+1, COL_2, "%4u", pkt.ethHdr.pcp);

            mvwprintw(win, row, COL_3, "%*u", COL_3_WIDTH, pItem->TotalPkts());

            Base10ToSIStr(pItem->TotalBytes(), tmpStr);
            mvwprintw(win, row, COL_4, "%*s", COL_4_WIDTH, tmpStr);

            Base10ToSIStr(pItem->Bandwidth(), tmpStr);
            mvwprintw(win, row, COL_5, "%*s", COL_5_WIDTH, tmpStr);

            Base10ToSIStr(pItem->PeakBandwidth(), tmpStr);
            mvwprintw(win, row+1, COL_5, "%*s", COL_5_WIDTH, tmpStr);
            row++;


            if(IsMacMe(pkt.ethHdr.srcMac))
            {
                setcolor(win, COLOR_BRIGHT_YELLOW, COLOR_BLACK);
            }
            mvwprintw(win, row, COL_0, MAC_FORMAT, MAC_VARS(pkt.ethHdr.srcMac));
            if(pItem->AgeMS() <= ENTRY_EXPIRE_MS/2)
            {
                setcolor(win, COLOR_BRIGHT_WHITE, COLOR_BLACK);
            }
            else
            {
                setcolor(win, COLOR_WHITE, COLOR_BLACK);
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

}

void DrawL3Data(WINDOW *win)
{
    int row = DATA_ROW_START;

    char tmpStr[10];
    
    FOREACHNETDISPLAYEDDATAITEM(i)
    {
        struct NetDataItem *pItem = m_list.GetItem(i);

        if(pItem->IsInUse())
        {
            pItem->UpdateBandwidth(3000);
            PktParser pkt = pItem->ParsedPkt();

            //If new entry, make brighter
            if(pItem->AgeMS() <= ENTRY_EXPIRE_MS/2)
            {
                setcolor(win, COLOR_BRIGHT_WHITE, COLOR_BLACK);
            }
            else
            {
                setcolor(win, COLOR_WHITE, COLOR_BLACK);
            }

            if(pkt.ipHdr.isValid)
            {
                mvwprintw(win, row, COL_0, IP_FORMAT, 
                    IP_VARS(pkt.ipHdr.dstAddress));
                mvwprintw(win, row+1, COL_0, IP_FORMAT,
                    IP_VARS(pkt.ipHdr.srcAddress));
                IPProtoToStr(pkt.ipv6Hdr.protocol, tmpStr);
                mvwprintw(win, row, COL_2, "%*s", COL_2_WIDTH,
                    tmpStr);
            }
            else if(pkt.ipv6Hdr.isValid)
            {
                mvwprintw(win, row, COL_0, IPV6_FORMAT, 
                    IPV6_VARS(pkt.ipv6Hdr.dstAddress));
                mvwprintw(win, row+1, COL_0, IPV6_FORMAT,
                    IPV6_VARS(pkt.ipv6Hdr.srcAddress));

                IPProtoToStr(pkt.ipv6Hdr.protocol, tmpStr);
                mvwprintw(win, row, COL_2, "%*s", COL_2_WIDTH,
                    tmpStr);
            }

            if(pkt.udpHdr.isValid)
            {                
                UDPPortToStr(pkt.udpHdr.dstPort, tmpStr);
                mvwprintw(win, row, COL_1, "%*s", COL_1_WIDTH, tmpStr);
                
                UDPPortToStr(pkt.udpHdr.srcPort, tmpStr);
                mvwprintw(win, row+1, COL_1, "%*s", COL_1_WIDTH, tmpStr);
            }
            else if(pkt.tcpHdr.isValid)
            {
                TCPPortToStr(pkt.tcpHdr.dstPort, tmpStr);
                mvwprintw(win, row, COL_1, "%*s", COL_1_WIDTH, tmpStr);

                TCPPortToStr(pkt.tcpHdr.srcPort, tmpStr);
                mvwprintw(win, row+1, COL_1, "%*s", COL_1_WIDTH, tmpStr);
            }

            mvwprintw(win, row, COL_3, "%*u", COL_3_WIDTH, pItem->TotalPkts());

            Base10ToSIStr(pItem->TotalBytes(), tmpStr);
            mvwprintw(win, row, COL_4, "%*s", COL_4_WIDTH, tmpStr);

            Base10ToSIStr(pItem->Bandwidth(), tmpStr);
            mvwprintw(win, row, COL_5, "%*s", COL_5_WIDTH, tmpStr);

            Base10ToSIStr(pItem->PeakBandwidth(), tmpStr);
            mvwprintw(win, row+1, COL_5, "%*s", COL_5_WIDTH, tmpStr);

            row+=2;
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
}


void DrawRawData(WINDOW *win)
{
    int row = DATA_ROW_START;

    FOREACHNETDISPLAYEDDATAITEM(i)
    {
        struct NetDataItem *pItem = m_list.GetItem(i);
        
        wmove(win, row, COL_S);
        wclrtobot(win);

        setcolor(win, COLOR_CYAN, COLOR_BLACK);
        mvwprintw(win, row, COL_S, "%u", i);

        if(pItem->IsInUse())
        {          
            PktParser pkt = pItem->ParsedPkt();
        
            //If new entry, make brighter
            if(pItem->AgeMS() <= ENTRY_EXPIRE_MS/2)
            {
                setcolor(win, COLOR_BRIGHT_WHITE, COLOR_BLACK);
            }
            else
            {
                setcolor(win, COLOR_WHITE, COLOR_BLACK);
            }
            mvwprintw(win, row, COL_0, MAC_FORMAT, MAC_VARS(pkt.ethHdr.dstMac));
            mvwprintw(win, row+1, COL_0, MAC_FORMAT, MAC_VARS(pkt.ethHdr.srcMac));
            mvwprintw(win, row, COL_2, "%u", pkt.pktLenB);
            row+=2;

            uint8_t *pPtr = (uint8_t *)pkt.lastPacket;
            
            int col = 4;
            int copyLen = MIN(pkt.pktLenB, ETH_MAX_PKT_LEN_B);
            for(uint32_t b = 0; b < copyLen; b++)
            {
                if(b % 16 == 0)
                {
                    setcolor(win, COLOR_BRIGHT_BLUE, COLOR_BLACK);

                    row++;
                    col = 2;
                    mvwprintw(win, row, col, "%4u ", b);
                    col+=6;
                }
                if(b % 8 == 0)
                {
                    col+=3;
                }
                setcolor(win, COLOR_WHITE, COLOR_BLACK);
                mvwprintw(win, row, col, "%02x ", *pPtr);
                col+=3;
                pPtr++;  
            }
        }
        break;
    }

}


void DrawStatsData(WINDOW *win)
{
    int row = 4;

    char tmpStr[10];
    setcolor(win, COLOR_BRIGHT_WHITE, COLOR_BLACK);


    mvwprintw(win, row, COL_0, "%s", "Total pkts");
    mvwprintw(win, row++, COL_5, "%*u", COL_5_WIDTH, m_totalStats.TotalPkts());

	mvwprintw(win, row, COL_0, "%s", "Total bytes");
    Base10ToSIStr(m_totalStats.TotalBytes(), tmpStr);
    mvwprintw(win, row++, COL_5, "%*s", COL_5_WIDTH, tmpStr);

    mvwprintw(win, row, COL_0, "%s", "Current Bandwidth (bps)");
    Base10ToSIStr(m_totalStats.Bandwidth(), tmpStr);
    mvwprintw(win, row++, COL_5, "%*s", COL_5_WIDTH, tmpStr);


    mvwprintw(win, row, COL_0, "%s", "Peak Bandwidth (bps)");
    Base10ToSIStr(m_totalStats.PeakBandwidth(), tmpStr);
    mvwprintw(win, row++, COL_5, "%*s", COL_5_WIDTH, tmpStr);

}


void DrawHeaders(WINDOW *win, int mode)
{
    DrawModeBar(win, mode);

    switch(mode)
    {
        case 2:
        DrawL2Headers(win);
        break;
        case 3:
        DrawL3Headers(win);
        break;
        case 4:
        DrawRawHeaders(win);
        break;
        case 5:
        DrawStatsHeaders(win);
        default:
        break;
    };
}

void DrawData(WINDOW *win, int mode)
{
    m_list.RemoveOld(ENTRY_EXPIRE_MS);
    switch(mode)
    {
        case 2:
        DrawL2Data(win);
        break;
        case 3:
        DrawL3Data(win);
        break;
        case 4:
        DrawRawData(win);
        break;
        case 5:
        DrawStatsData(win);
        default:
        break;
    };
}

void ChangeMode(WINDOW *win, int newmode)
{
    if((newmode >= 2) && (newmode <=5))
    {
        mode = newmode;
        startDataIdx = 0;
        wclear(win);
        DrawHeaders(win, mode);
    }
}

void ChangeScroll(WINDOW *win, int newStartDataIdx)
{
    startDataIdx = newStartDataIdx;
    wclear(win);
    DrawHeaders(win, mode);
}

#define ctrl(x)           ((x) & 0x1f)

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
    
    ChangeMode(win, 2);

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
            ChangeMode(win, 2);
            break;

            case '3':
            ChangeMode(win, 3);
            break;

            case 'R':
            case '4':
            ChangeMode(win, 4);
            break;

            case 'S':
            case '5':
            ChangeMode(win, 5);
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
            ChangeMode(win, mode-1);
            break;

            case KEY_RIGHT:
            ChangeMode(win, mode+1);
            break;

            case 'P':
            g_pause = !g_pause;
            break;

            default:
            break;
        }

        if(!g_pause)
        {
            DrawData(win, mode);
            wrefresh(win);
        }
        usleep(50000);
    }
    endwin();
}


void CaptureThread(const char * iface)
{
    Status_t status = PortInit(&portCaptureHandle, iface);
    if(status != STATUS_OK)
    {
        std::cout << "Port init error" <<std::endl;    
        return;
    }

    uint8_t pPacket[ETH_MAX_PKT_LEN_B];
    
    PktParser parser;

    while(running)
    {
        uint32_t packetLen = PortRecvRawPacket(&portCaptureHandle, pPacket);
        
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

    PortClose(&portCaptureHandle);
}


int main(int argc, char *argv[])
{

    std::thread captureThread(CaptureThread, argv[1]);
    std::thread guiThread(GuiThread);

    captureThread.join();
    guiThread.join();

    return 0;
}
