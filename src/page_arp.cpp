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
#include "page_arp.h"
#include "page_arp.h"
#include "netdatalist.h"


#define COL_0_WIDTH IPV4_MAX_STR_LEN
#define COL_1_WIDTH MAC_ADDRESS_STR_LEN
#define COL_2_WIDTH 9         
#define COL_3_WIDTH 9
#define COL_4_WIDTH 9

#define COL_0 (COL_S + COL_S_WIDTH + COL_GAP)
#define COL_1 (COL_0 + COL_0_WIDTH + COL_GAP)
#define COL_2 (COL_1 + COL_1_WIDTH + COL_GAP)
#define COL_3 (COL_2 + COL_2_WIDTH + COL_GAP)
#define COL_4 (COL_3 + COL_3_WIDTH + COL_GAP)

#define DATA_ROW_START 4

PageARP::PageARP(WINDOW *pWin, ARPData *pARPData) : PageBase(pWin, "ARP", NET_DATA_MAX_COUNT)
{
    m_pARPData = pARPData;
}

void PageARP::DrawHeaders()
{
    int row = HEADER_ROW_START;

    SET_HEADER_COLOR;
    mvwprintw(m_pWin, row, COL_0, "%-*s", COL_0_WIDTH, "Requested IP");
    mvwprintw(m_pWin, row+1, COL_0, "%-*s", COL_0_WIDTH, "Requester IP");
    mvwprintw(m_pWin, row, COL_1, "%-*s", COL_1_WIDTH, "Response MAC");
    mvwprintw(m_pWin, row, COL_2, "%*s", COL_2_WIDTH, "Request");
    mvwprintw(m_pWin, row+1, COL_2, "%*s", COL_2_WIDTH, "Count");
    mvwprintw(m_pWin, row, COL_3, "%*s", COL_3_WIDTH, "Response");
    mvwprintw(m_pWin, row+1, COL_3, "%*s", COL_3_WIDTH, "Count");
    mvwprintw(m_pWin, row, COL_4, "%*s", COL_4_WIDTH, "Req Age (s)");
    mvwprintw(m_pWin, row+1, COL_4, "%*s", COL_4_WIDTH, "Resp Age (s)");

    row+=2;
    mvwhline(m_pWin, row, COL_S, 0, COLS);
}


void PageARP::DrawData()
{
    m_pARPData->Lock();

    int row = DATA_ROW_START;
    
    wmove(m_pWin, row, COL_S);
    wclrtobot(m_pWin);


    char tmpStr[32];

    for(uint32_t i = m_pARPData->SelectedIdx(); i < m_pARPData->size(); i++)
    {
        SET_HEADER_COLOR;
        mvwprintw(m_pWin, row, COL_S, "%u", i);
    
        ARPEntry arpEntry = m_pARPData->at(i);

        uint64_t nowUS = getTimeUS();
        uint32_t requestAgeS  = (arpEntry.lastRequestTimeUS == 0) ? 0:
            (nowUS - arpEntry.lastRequestTimeUS) /1000000ull;

        uint32_t responseAgeS  = (arpEntry.lastResponseTimeUS == 0) ? 0:
            (nowUS - arpEntry.lastResponseTimeUS) /1000000ull;

        if(requestAgeS > 5)
        {
            setcolor(m_pWin, COLOR_WHITE, COLOR_BLUE);
        }
        else
        {
            setcolor(m_pWin, COLOR_BRIGHT_WHITE, COLOR_BLUE);
        }

        arpEntry.requestedIP.ToString(tmpStr);
        mvwprintw(m_pWin, row, COL_0, "%-*s", COL_0_WIDTH, tmpStr);

        Base10ToSIStr(arpEntry.requestCount, tmpStr);
        mvwprintw(m_pWin, row, COL_3, "%*s", COL_3_WIDTH, tmpStr);

        mvwprintw(m_pWin, row, COL_4, "%*u", COL_4_WIDTH, requestAgeS);

        SET_NORMAL_COLOR;
        arpEntry.requesterIP.ToString(tmpStr);
        mvwprintw(m_pWin, row+1, COL_0, "%-*s", COL_0_WIDTH, tmpStr);

        if(responseAgeS > 5)
        {
            setcolor(m_pWin, COLOR_WHITE, COLOR_BLUE);
        }
        else
        {
            setcolor(m_pWin, COLOR_BRIGHT_WHITE, COLOR_BLUE);
        }

        if(arpEntry.responseValid)
        {
            arpEntry.responseMAC.ToString(tmpStr);
            mvwprintw(m_pWin, row, COL_1, "%-*s", COL_1_WIDTH, tmpStr);

            Base10ToSIStr(arpEntry.responseCount, tmpStr);
            mvwprintw(m_pWin, row, COL_3, "%*s", COL_3_WIDTH, tmpStr);

            mvwprintw(m_pWin, row+1, COL_4, "%*u", COL_4_WIDTH, responseAgeS);
        }
        
        row+=2;
        if(row >= LINES-1)
        {
            break;
        }
        
    }

    mvwprintw(m_pWin, PAGE_INPUT_ROW, PAGE_INPUT_COL, "[C]lear data");

    m_pARPData->Unlock();
}



bool PageARP::OnKeyPress(int ch) 
{
    switch(ch)
    {
        case KEY_PPAGE:
        m_pARPData->PageUp();
        DrawPage();
        return true;
        break;

        case KEY_NPAGE:
        m_pARPData->PageDown();
        DrawPage();
        return true;
        break;

        case KEY_UP:
        m_pARPData->LineUp();
        DrawPage();
        return true;
        break;

        case KEY_DOWN:
        m_pARPData->LineDown();
        DrawPage();
        return true;
        break;

        case 'c':
        case 'C':
        m_pARPData->clear();
        DrawPage();
        return true;
        break;

        default:
        break;
    }
    
    return false;
}
