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

PageL3::PageL3(WINDOW *pWin, NetDataList *pList) : PageBase(pWin, "L3", NET_DATA_MAX_COUNT)
{
    m_pList = pList;
}

void PageL3::DrawHeaders()
{
    int row = HEADER_ROW_START;
    setcolor(m_pWin, COLOR_CYAN, COLOR_BLACK);
    mvwprintw(m_pWin, row, COL_S, "%*s", COL_S_WIDTH, "Idx");
	mvwprintw(m_pWin, row, COL_0, "%s", "Dst IP");
    mvwprintw(m_pWin, row+1, COL_0, "%s", "Src IP");   

    mvwprintw(m_pWin, row, COL_1, "%*s", COL_1_WIDTH, "DPort");
    mvwprintw(m_pWin, row+1, COL_1, "%*s", COL_1_WIDTH, "SPort");

    mvwprintw(m_pWin, row, COL_2, "%*s", COL_2_WIDTH, "Prot");
    mvwprintw(m_pWin, row, COL_3, "%*s", COL_3_WIDTH, "Total");
    mvwprintw(m_pWin, row+1, COL_3, "%*s", COL_3_WIDTH, "Pkts");
    mvwprintw(m_pWin, row, COL_4, "%*s", COL_4_WIDTH, "Total");
    mvwprintw(m_pWin, row+1, COL_4, "%*s", COL_4_WIDTH, "Bytes");
    mvwprintw(m_pWin, row, COL_5, "%*s", COL_5_WIDTH, "bps");
    mvwprintw(m_pWin, row+1, COL_5, "%*s", COL_5_WIDTH, "peak");
    row+=2;
    mvwhline(m_pWin, row, COL_S, '-', COLS);
}


void PageL3::DrawData(uint32_t startDataIdx)
{
    int row = DATA_ROW_START;

    char tmpStr[32];
    
    FOREACHDISPLAYEDITEMONPAGE(i)
    {
        struct NetDataItem *pItem = m_pList->GetItem(i);

        setcolor(m_pWin, COLOR_CYAN, COLOR_BLACK);
        mvwprintw(m_pWin, row, COL_S, "%u", i);
        
        if(pItem->IsInUse())
        {
            bool isL3 = false;

            pItem->UpdateBandwidth(3000);
            PktParser pkt = pItem->ParsedPkt();

            int bright = 0;
            //If new entry, make brighter
            if(pItem->AgeMS() <= ENTRY_EXPIRE_MS/2)
            {
                bright = COLOR_BRIGHT;
            }
            
            setcolor(m_pWin, COLOR_WHITE | bright, COLOR_BLACK);

            if(pkt.ipHdr.isValid)
            {
                isL3 = true;
                if(IsIPv4Me(pkt.ipHdr.dstAddress))
                {
                    setcolor(m_pWin, COLOR_YELLOW | bright, COLOR_BLACK);
                }
                else
                {
                    setcolor(m_pWin, COLOR_WHITE | bright, COLOR_BLACK);
                }

                pkt.ipHdr.dstAddress.ToString(tmpStr);
                mvwprintw(m_pWin, row, COL_0, "%-*s", COL_0_WIDTH, tmpStr);

                if(IsIPv4Me(pkt.ipHdr.srcAddress))
                {
                    setcolor(m_pWin, COLOR_YELLOW | bright, COLOR_BLACK);
                }
                else
                {
                    setcolor(m_pWin, COLOR_WHITE | bright, COLOR_BLACK);
                }

                pkt.ipHdr.srcAddress.ToString(tmpStr);
                mvwprintw(m_pWin, row+1, COL_0,"%-*s", COL_0_WIDTH, tmpStr);

                setcolor(m_pWin, COLOR_WHITE | bright, COLOR_BLACK);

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
                mvwprintw(m_pWin, row, COL_3, "%*" PRIu64, COL_3_WIDTH, pItem->TotalPkts());

                Base10ToSIStr(pItem->TotalBytes(), tmpStr);
                mvwprintw(m_pWin, row, COL_4, "%*s", COL_4_WIDTH, tmpStr);

                Base10ToSIStr(pItem->Bandwidth(), tmpStr);
                mvwprintw(m_pWin, row, COL_5, "%*s", COL_5_WIDTH, tmpStr);

                Base10ToSIStr(pItem->PeakBandwidth(), tmpStr);
                mvwprintw(m_pWin, row+1, COL_5, "%*s", COL_5_WIDTH, tmpStr);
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
    }
}