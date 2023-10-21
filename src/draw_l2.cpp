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
#include "draw_l2.h"
#include "netdatalist.h"


void DrawL2Headers(WINDOW * win, int startDataIdx)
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
        if(row >= LINES)
        {
            break;
        }
    }
}


void DrawL2Data(WINDOW *win, int startDataIdx, 
    NetDataList & list)
{
    int row = DATA_ROW_START;

    char tmpStr[32];

    FOREACHNETDISPLAYEDDATAITEM(i)
    {
        struct NetDataItem *pItem = list.GetItem(i);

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

            if(pkt.ethHdr.dstMac == MACGet())
            {
                setcolor(win, COLOR_YELLOW | bright, COLOR_BLACK);
            }
            else
            {
                setcolor(win, COLOR_WHITE | bright, COLOR_BLACK);
            }

            pkt.ethHdr.dstMac.ToString(tmpStr);
            mvwprintw(win, row, COL_0, "%*s", COL_0_WIDTH, tmpStr);

            setcolor(win, COLOR_WHITE | bright, COLOR_BLACK);
            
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


            if(pkt.ethHdr.srcMac == MACGet())
            {
                setcolor(win, COLOR_YELLOW | bright, COLOR_BLACK);
            }
            else
            {
                setcolor(win, COLOR_WHITE | bright, COLOR_BLACK);
            }

            pkt.ethHdr.srcMac.ToString(tmpStr);
            mvwprintw(win, row, COL_0, "%*s", COL_0_WIDTH, tmpStr);

            setcolor(win, COLOR_WHITE | bright, COLOR_BLACK);
            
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