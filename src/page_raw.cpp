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
#include "page_raw.h"
#include "data.h"




#define COL_0_WIDTH (MAC_ADDRESS_STR_LEN-1) //mac/ip
#define COL_1_WIDTH 9

#define COL_0 (COL_S + COL_S_WIDTH + COL_GAP)
#define COL_1 (COL_0 + COL_0_WIDTH + COL_GAP)

#define DATA_ROW_START 4

PageRaw::PageRaw(WINDOW *pWin, Data &data) : PageBase(pWin, data, "Raw")
{
}

void PageRaw::DrawHeaders()
{
    uint32_t row = HEADER_ROW_START;

    SetColor(THEME_COLOR_HEADER_FG, THEME_COLOR_PRIMARY_BG);
    mvwprintw(m_pWin, row+1, COL_S, "%s", "Id");
    mvwhline(m_pWin, row+2, COL_S, 0, COL_S_WIDTH);
    mvwprintw(m_pWin, row, COL_0, "%s", "Dst MAC");
    mvwprintw(m_pWin, row+1, COL_0, "%s", "Src MAC");
    mvwhline(m_pWin, row+2, COL_0, 0, COL_0_WIDTH);

    mvwprintw(m_pWin, row, COL_1, "%s", "PktLen (B)");
    mvwhline(m_pWin, row+2, COL_1, 0, COL_1_WIDTH);
}


void PageRaw::DrawData()
{
    char tmpStr[32];

    int row = DATA_ROW_START;

    wmove(m_pWin, row, COL_S);
    wclrtobot(m_pWin);

    row = HEADER_ROW_START;
    setcolor(m_pWin, COLOR_BRIGHT_RED, GetConfig().GetThemeColor(THEME_COLOR_PRIMARY_BG));
    mvwprintw(m_pWin, row++, COLS-30, "%s", "Layer 2 / Ether Frame");
    setcolor(m_pWin, COLOR_BRIGHT_YELLOW, GetConfig().GetThemeColor(THEME_COLOR_PRIMARY_BG));
    mvwprintw(m_pWin, row++, COLS-30, "%s", "Layer 3 / IPv4");
    setcolor(m_pWin, COLOR_BRIGHT_GREEN, GetConfig().GetThemeColor(THEME_COLOR_PRIMARY_BG));
    mvwprintw(m_pWin, row++, COLS-30, "%s", "Layer 4 / UDP");
    setcolor(m_pWin, COLOR_BRIGHT_MAGENTA, GetConfig().GetThemeColor(THEME_COLOR_PRIMARY_BG));
    mvwprintw(m_pWin, row++, COLS-30, "%s", "Layer 4 / TCP");
    setcolor(m_pWin, COLOR_BRIGHT_WHITE, GetConfig().GetThemeColor(THEME_COLOR_PRIMARY_BG));
    mvwprintw(m_pWin, row++, COLS-30, "%s", "Payload");

    row = DATA_ROW_START;

    GetData().Streams.LockList();

    for(uint32_t i = GetData().Streams.SelectedIdx(); i < STREAM_MAX_COUNT; i++)
    {
        struct StreamItem *pItem = GetData().Streams.GetItem(i);

        SetColor(THEME_COLOR_HEADER_FG, THEME_COLOR_PRIMARY_BG);
        mvwprintw(m_pWin, row, COL_S, "%u", i);
        
        if(pItem->IsInUse())
        {          
            PktParser pkt = pItem->ParsedPkt();
        
            //If new entry, make brighter
            if(pItem->AgeMS() <= ENTRY_EXPIRE_MS/2)
            {
                SetColor(THEME_COLOR_NORMAL_FG, THEME_COLOR_PRIMARY_BG);
            }
            else
            {
                SetColor(THEME_COLOR_OLD_FG, THEME_COLOR_PRIMARY_BG);
            }

            pkt.ethHdr.dstMac.ToString(tmpStr);
            mvwprintw(m_pWin, row, COL_0, "%*s", COL_0_WIDTH, tmpStr);
            
            pkt.ethHdr.srcMac.ToString(tmpStr);
            mvwprintw(m_pWin, row+1, COL_0, "%*s", COL_0_WIDTH, tmpStr);

            mvwprintw(m_pWin, row, COL_1, "%*u", COL_1_WIDTH, pkt.pktLenB);
            row+=2;

            uint8_t hdrColors[64];
            memset(hdrColors, COLOR_BRIGHT_WHITE, 64);

            uint32_t hdrOffset = 0;

            if(pkt.ethHdr.isTagged)
            {
                memset(&hdrColors[hdrOffset], COLOR_BRIGHT_RED,  ETH_MAX_HDR_LEN_B);
                hdrOffset += ETH_MAX_HDR_LEN_B;
            }
            else
            {
                memset(&hdrColors[hdrOffset], COLOR_BRIGHT_RED, ETH_MIN_HDR_LEN_B);
                hdrOffset += ETH_MIN_HDR_LEN_B;
            }

            if(pkt.ipHdr.isValid)
            {
                memset(&hdrColors[hdrOffset], COLOR_BRIGHT_YELLOW, pkt.ipHdr.IHL*4);
                hdrOffset += pkt.ipHdr.IHL*4;
            }
            
            if(pkt.udpHdr.isValid)
            {
                memset(&hdrColors[hdrOffset], COLOR_BRIGHT_GREEN, 8);
                hdrOffset += 8;
            }

            if(pkt.tcpHdr.isValid)
            {
                memset(&hdrColors[hdrOffset], COLOR_BRIGHT_MAGENTA, pkt.tcpHdr.dataOffset);
                hdrOffset += pkt.tcpHdr.dataOffset;
            }

            uint8_t *pPtr = pkt.lastPacket;
            
            int col = 4;
            uint32_t copyLen = MIN(pkt.pktLenB, ETH_MAX_PKT_LEN_B);
            for(uint32_t b = 0; b < copyLen; b++)
            {
                if(b % 16 == 0)
                {
                    row++;
                    col = 2;
                    SetColor(THEME_COLOR_HEADER_FG, THEME_COLOR_PRIMARY_BG);
                    mvwprintw(m_pWin, row, col, "%4u ", b);
                    col+=6;
                }
                if(b % 8 == 0)
                {
                    col+=3;
                }
                
                if(b < 64)
                {
                    setcolor(m_pWin, hdrColors[b], THEME_COLOR_PRIMARY_BG);
                }
                else
                {
                    SetColor(THEME_COLOR_NORMAL_FG, THEME_COLOR_PRIMARY_BG);
                }

                mvwprintw(m_pWin, row, col, "%02x ", *pPtr);
                col+=3;
                pPtr++;  
            }
        }
        else
        {
            mvwprintw(m_pWin, row, COL_0, "(slot empty)");
        }
        break;
    }

    GetData().Streams.UnlockList();

}


bool PageRaw::OnKeyPress(int ch) 
{
    switch(ch)
    {
        case KEY_PPAGE:
        GetData().Streams.PageUp();
        return true;
        break;

        case KEY_NPAGE:
        GetData().Streams.PageDown();
        return true;
        break;

        case KEY_UP:
        GetData().Streams.LineUp();
        return true;
        break;

        case KEY_DOWN:
        GetData().Streams.LineDown();
        return true;
        break;

        default:
        break;
    }
    
    return false;
}
