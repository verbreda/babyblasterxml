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
#include "draw_raw.h"
#include "netdatalist.h"


void DrawRawHeaders(WINDOW * win, int startDataIdx)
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


void DrawRawData(WINDOW *win, int startDataIdx, 
    NetDataList & list)
{
    int row = DATA_ROW_START;

    char tmpStr[32];

    FOREACHNETDISPLAYEDDATAITEM(i)
    {
        struct NetDataItem *pItem = list.GetItem(i);
        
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

            pkt.ethHdr.dstMac.ToString(tmpStr);
            mvwprintw(win, row, COL_0, "%*s", COL_0_WIDTH, tmpStr);
            
            pkt.ethHdr.srcMac.ToString(tmpStr);
            mvwprintw(win, row+1, COL_0, "%*s", COL_0_WIDTH, tmpStr);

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