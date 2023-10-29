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
#include "page_l2.h"
#include "netdatalist.h"
#include "data.h"

PageL2::PageL2(WINDOW *pWin, NetDataList *pList) : PageBase(pWin, "L2", NET_DATA_MAX_COUNT)
{
    m_pList = pList;
}

void PageL2::DrawHeaders()
{
    int row = HEADER_ROW_START;
    wmove(m_pWin, row, COL_S);
    wclrtobot(m_pWin);
    setcolor(m_pWin, COLOR_CYAN, COLOR_BLACK);
    mvwprintw(m_pWin, row, COL_S, "%*s", COL_S_WIDTH, "Idx");
	mvwprintw(m_pWin, row, COL_0, "%s", "Dst MAC");
    mvwprintw(m_pWin, row+1, COL_0, "%s", "Src MAC");
    mvwprintw(m_pWin, row, COL_1, "%s", "Type");
    mvwprintw(m_pWin, row, COL_2, "%*s", COL_2_WIDTH, "VID");
    mvwprintw(m_pWin, row+1, COL_2, "%*s", COL_2_WIDTH, "PCP");
    mvwprintw(m_pWin, row, COL_3, "%*s", COL_3_WIDTH, "Total");
    mvwprintw(m_pWin, row+1, COL_3, "%*s", COL_3_WIDTH, "Pkts");
    mvwprintw(m_pWin, row, COL_4, "%*s", COL_4_WIDTH, "Total");
    mvwprintw(m_pWin, row+1, COL_4, "%*s", COL_4_WIDTH, "Bytes");
    mvwprintw(m_pWin, row, COL_5, "%*s", COL_5_WIDTH, "bps");
    mvwprintw(m_pWin, row+1, COL_5, "%*s", COL_5_WIDTH, "peak");
    row+=2;
    mvwhline(m_pWin, row, COL_S, '-', COLS);
}


void PageL2::DrawData(uint32_t startDataIdx)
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
            pItem->UpdateBandwidth(3000);
            PktParser pkt = pItem->ParsedPkt();

            int bright = 0;
            //If new entry, make brighter
            if(pItem->AgeMS() <= ENTRY_EXPIRE_MS/2)
            {
                bright = COLOR_BRIGHT;
            }

            if(IsMACMe(pkt.ethHdr.dstMac))
            {
                setcolor(m_pWin, COLOR_YELLOW | bright, COLOR_BLACK);
            }
            else
            {
                setcolor(m_pWin, COLOR_WHITE | bright, COLOR_BLACK);
            }

            pkt.ethHdr.dstMac.ToString(tmpStr);
            mvwprintw(m_pWin, row, COL_0, "%*s", COL_0_WIDTH, tmpStr);

            setcolor(m_pWin, COLOR_WHITE | bright, COLOR_BLACK);
            
            EthTypeToStr(pkt.ethHdr.ethType, tmpStr);
            mvwprintw(m_pWin, row, COL_1, "%s", tmpStr);
            mvwprintw(m_pWin, row, COL_2, "%4u", pkt.ethHdr.vid);
            mvwprintw(m_pWin, row+1, COL_2, "%4u", pkt.ethHdr.pcp);

            mvwprintw(m_pWin, row, COL_3, "%*" PRIu64, COL_3_WIDTH, pItem->TotalPkts());

            Base10ToSIStr(pItem->TotalBytes(), tmpStr);
            mvwprintw(m_pWin, row, COL_4, "%*s", COL_4_WIDTH, tmpStr);

            Base10ToSIStr(pItem->Bandwidth(), tmpStr);
            mvwprintw(m_pWin, row, COL_5, "%*s", COL_5_WIDTH, tmpStr);

            Base10ToSIStr(pItem->PeakBandwidth(), tmpStr);
            mvwprintw(m_pWin, row+1, COL_5, "%*s", COL_5_WIDTH, tmpStr);
            row++;


            if(IsMACMe(pkt.ethHdr.srcMac))
            {
                setcolor(m_pWin, COLOR_YELLOW | bright, COLOR_BLACK);
            }
            else
            {
                setcolor(m_pWin, COLOR_WHITE | bright, COLOR_BLACK);
            }

            pkt.ethHdr.srcMac.ToString(tmpStr);
            mvwprintw(m_pWin, row, COL_0, "%*s", COL_0_WIDTH, tmpStr);

            setcolor(m_pWin, COLOR_WHITE | bright, COLOR_BLACK);
            
            row++;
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