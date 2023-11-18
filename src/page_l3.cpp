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
#include "page_l3.h"
#include "netdatalist.h"
#include "data.h"


#define COL_0_WIDTH MAC_ADDRESS_STR_LEN //mac/ip
#define COL_1_WIDTH 6           //ethtype/ports
#define COL_2_WIDTH 4           //vid/pcp
#define COL_3_WIDTH 7 //pkt count
#define COL_4_WIDTH 9 //byte count
#define COL_5_WIDTH 9 //bandwidth bps
#define COL_6_WIDTH 9 //bandwidth bps

#define COL_0 (COL_S + COL_S_WIDTH + COL_GAP)
#define COL_1 (COL_0 + COL_0_WIDTH + COL_GAP)
#define COL_2 (COL_1 + COL_1_WIDTH + COL_GAP)
#define COL_3 (COL_2 + COL_2_WIDTH + COL_GAP)
#define COL_4 (COL_3 + COL_3_WIDTH + COL_GAP)
#define COL_5 (COL_4 + COL_4_WIDTH + COL_GAP)
#define COL_6 (COL_5 + COL_5_WIDTH + COL_GAP)

#define DATA_ROW_START 4

PageL3::PageL3(WINDOW *pWin, NetDataList *pList) : PageBase(pWin, "L3", NET_DATA_MAX_COUNT)
{
    m_pList = pList;
}

void PageL3::DrawHeaders()
{
    int row = HEADER_ROW_START;
    SET_HEADER_COLOR;
    
	mvwprintw(m_pWin, row, COL_0, "%s", "Dst IP");
    mvwprintw(m_pWin, row+1, COL_0, "%s", "Src IP");   
    mvwhline(m_pWin, row+2, COL_0, 0, COL_0_WIDTH);

    mvwprintw(m_pWin, row, COL_1, "%*s", COL_1_WIDTH, "DPort");
    mvwprintw(m_pWin, row+1, COL_1, "%*s", COL_1_WIDTH, "SPort");
    mvwhline(m_pWin, row+2, COL_1, 0, COL_1_WIDTH);

    mvwprintw(m_pWin, row, COL_2, "%*s", COL_2_WIDTH, "Prot");
    mvwhline(m_pWin, row+2, COL_2, 0, COL_2_WIDTH);

    mvwprintw(m_pWin, row, COL_3, "%*s", COL_3_WIDTH, "Total");
    mvwprintw(m_pWin, row+1, COL_3, "%*s", COL_3_WIDTH, "Pkts");
    mvwhline(m_pWin, row+2, COL_3, 0, COL_3_WIDTH);

    mvwprintw(m_pWin, row, COL_4, "%*s", COL_4_WIDTH, "Data Bytes");
    mvwprintw(m_pWin, row+1, COL_4, "%*s", COL_4_WIDTH, "Wire Bytes");
    mvwhline(m_pWin, row+2, COL_4, 0, COL_4_WIDTH);

    mvwprintw(m_pWin, row, COL_5, "%*s", COL_5_WIDTH, "data bps");
    mvwprintw(m_pWin, row+1, COL_5, "%*s", COL_5_WIDTH, "wire bps");
    mvwhline(m_pWin, row+2, COL_5, 0, COL_5_WIDTH);

    mvwprintw(m_pWin, row, COL_6, "%*s", COL_6_WIDTH, "peak bps");
    mvwprintw(m_pWin, row+1, COL_6, "%*s", COL_6_WIDTH, "peak bps");
    mvwhline(m_pWin, row+2, COL_6, 0, COL_6_WIDTH);
    
}


void PageL3::DrawData()
{
    int row = DATA_ROW_START;

    char tmpStr[32];
    
    for(uint32_t i = m_pList->SelectedIdx(); i < NET_DATA_MAX_COUNT; i++)
    {
        struct NetDataItem *pItem = m_pList->GetItem(i);

        SET_HEADER_COLOR;
        mvwprintw(m_pWin, row, COL_S, "%u", i);
        
        if(pItem->IsInUse())
        {
            bool isL3 = false;
            PktParser pkt = pItem->ParsedPkt();

            int bright = 0;
            //If new entry, make brighter
            if(pItem->AgeMS() <= ENTRY_EXPIRE_MS/2)
            {
                bright = COLOR_BRIGHT;
            }
            
            setcolor(m_pWin, COLOR_WHITE | bright, COLOR_BLUE);

            if(pkt.ipHdr.isValid)
            {
                isL3 = true;
                if(IsIPv4Me(pkt.ipHdr.dstAddress))
                {
                    setcolor(m_pWin, COLOR_YELLOW | bright, COLOR_BLUE);
                }
                else
                {
                    setcolor(m_pWin, COLOR_WHITE | bright, COLOR_BLUE);
                }

                pkt.ipHdr.dstAddress.ToString(tmpStr);
                mvwprintw(m_pWin, row, COL_0, "%-*s", COL_0_WIDTH, tmpStr);

                if(IsIPv4Me(pkt.ipHdr.srcAddress))
                {
                    setcolor(m_pWin, COLOR_YELLOW | bright, COLOR_BLUE);
                }
                else
                {
                    setcolor(m_pWin, COLOR_WHITE | bright, COLOR_BLUE);
                }

                pkt.ipHdr.srcAddress.ToString(tmpStr);
                mvwprintw(m_pWin, row+1, COL_0,"%-*s", COL_0_WIDTH, tmpStr);

                setcolor(m_pWin, COLOR_WHITE | bright, COLOR_BLUE);

                IPProtoToStr(pkt.ipv6Hdr.protocol, tmpStr);
                mvwprintw(m_pWin, row, COL_2, "%-*s", COL_2_WIDTH,
                    tmpStr);
            }
            else if(pkt.ipv6Hdr.isValid)
            {
                isL3 = true;
                mvwprintw(m_pWin, row, COL_0, IPV6_FORMAT, 
                    IPV6_VARS(pkt.ipv6Hdr.dstAddress));
                mvwprintw(m_pWin, row+1, COL_0, IPV6_FORMAT,
                    IPV6_VARS(pkt.ipv6Hdr.srcAddress));

                IPProtoToStr(pkt.ipv6Hdr.protocol, tmpStr);
                mvwprintw(m_pWin, row, COL_2, "%-*s", COL_2_WIDTH,
                    tmpStr);
            }

            if(pkt.udpHdr.isValid)
            {                
                UDPPortToStr(pkt.udpHdr.dstPort, tmpStr);
                mvwprintw(m_pWin, row, COL_1, "%*s", COL_1_WIDTH, tmpStr);
                
                UDPPortToStr(pkt.udpHdr.srcPort, tmpStr);
                mvwprintw(m_pWin, row+1, COL_1, "%*s", COL_1_WIDTH, tmpStr);
            }
            else if(pkt.tcpHdr.isValid)
            {
                TCPPortToStr(pkt.tcpHdr.dstPort, tmpStr);
                mvwprintw(m_pWin, row, COL_1, "%*s", COL_1_WIDTH, tmpStr);

                TCPPortToStr(pkt.tcpHdr.srcPort, tmpStr);
                mvwprintw(m_pWin, row+1, COL_1, "%*s", COL_1_WIDTH, tmpStr);
            }

            if(isL3)
            {
                Base10ToSIStr(pItem->DataBandwidth(), tmpStr);
                mvwprintw(m_pWin, row, COL_5, "%*s", COL_5_WIDTH, tmpStr);

                Base10ToSIStr(pItem->WireBandwidth(), tmpStr);
                mvwprintw(m_pWin, row+1, COL_5, "%*s", COL_5_WIDTH, tmpStr);

                Base10ToSIStr(pItem->PeakDataBandwidth(), tmpStr);
                mvwprintw(m_pWin, row, COL_6, "%*s", COL_6_WIDTH, tmpStr);

                Base10ToSIStr(pItem->PeakWireBandwidth(), tmpStr);
                mvwprintw(m_pWin, row+1, COL_6, "%*s", COL_6_WIDTH, tmpStr);
            }

            row+=2;
        }
        else
        {
            wmove(m_pWin, row, COL_0);
            wclrtoeol(m_pWin);
            row++;
            wmove(m_pWin, row, COL_0);
            wclrtoeol(m_pWin);
            row++;
        }

        if(row >= LINES-2)
        {
            break;
        }
    }

    mvwprintw(m_pWin, PAGE_INPUT_ROW, PAGE_INPUT_COL, "Sort [B]andwidth, dst [I]P, dst [U]DP port");
}


bool PageL3::OnKeyPress(int ch) 
{
    switch(ch)
    {
        case KEY_PPAGE:
        m_pList->PageUp();
        DrawPage();
        return true;
        break;

        case KEY_NPAGE:
        m_pList->PageDown();
        DrawPage();
        return true;
        break;

        case KEY_UP:
        m_pList->LineUp();
        DrawPage();
        return true;
        break;

        case KEY_DOWN:
        m_pList->LineDown();
        DrawPage();
        return true;
        break;

        case 'B':
        m_pList->Sort(SORT_BANDWIDTH);
        return true;
        break;

        case 'I':
        m_pList->Sort(SORT_DST_IP);
        return true;
        break;

        case 'U':
        m_pList->Sort(SORT_UDP_DST_PORT);
        return true;
        break;

        default:
        break;
    }
    
    return false;
}
