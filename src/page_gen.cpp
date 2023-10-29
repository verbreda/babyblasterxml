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
#include "page_gen.h"
#include "port.h"

#define PAGE_GEN_COL_S COL_S
#define PAGE_GEN_COL_0 COL_0
#define PAGE_GEN_COL_0_WIDTH 16

#define PAGE_GEN_COL_1 (PAGE_GEN_COL_0 + PAGE_GEN_COL_0_WIDTH + COL_GAP)
#define PAGE_GEN_COL_1_WIDTH 16

#define PAGE_GEN_COL_2 (PAGE_GEN_COL_1 + PAGE_GEN_COL_1_WIDTH + COL_GAP)
#define PAGE_GEN_COL_2_WIDTH 16


PageGen::PageGen(WINDOW *pWin, PortList *pPorts) : PageBase(pWin, "Pkt Gen", pPorts->size())
{
    m_pPorts = pPorts;
    m_selectedPort = 0;
}


void PageGen::DrawHeaders()
{
    int row = HEADER_ROW_START;

    setcolor(m_pWin, COLOR_CYAN, COLOR_BLACK);

    PortPCAP *pEntry = m_pPorts->at(m_selectedPort);

    mvwprintw(m_pWin, row, PAGE_GEN_COL_0, "%-*s", PAGE_GEN_COL_0_WIDTH, "Interface");
    mvwprintw(m_pWin, row+1, PAGE_GEN_COL_0, "%-*s", PAGE_GEN_COL_0_WIDTH, "TX Status");


    setcolor(m_pWin, COLOR_BRIGHT_WHITE, COLOR_BLACK);

    mvwprintw(m_pWin, row, PAGE_GEN_COL_1, "%-*s", PAGE_GEN_COL_1_WIDTH, pEntry->ifName);

    if(pEntry->isTxActive)
    {
        setcolor(m_pWin, COLOR_BRIGHT_GREEN, COLOR_BLACK);
        mvwprintw(m_pWin, row+1, PAGE_GEN_COL_1, "%-*s", PAGE_GEN_COL_1_WIDTH, "Active");
    }
    else
    {
        setcolor(m_pWin, COLOR_BRIGHT_RED, COLOR_BLACK);
        mvwprintw(m_pWin, row+1, PAGE_GEN_COL_1, "%-*s", PAGE_GEN_COL_1_WIDTH, "Inactive");
    }

    setcolor(m_pWin, COLOR_CYAN, COLOR_BLACK);
    
    row+=2;
    mvwhline(m_pWin, row, COL_S, '-', COLS);

    row = DATA_ROW_START;
    setcolor(m_pWin, COLOR_CYAN, COLOR_BLACK);
    mvwprintw(m_pWin, row++, COL_S, "%u", m_selectedPort);

    mvwprintw(m_pWin, row++, PAGE_GEN_COL_0, "%-*s", PAGE_GEN_COL_0_WIDTH, "Dst MAC");
    mvwprintw(m_pWin, row++, PAGE_GEN_COL_0, "%-*s", PAGE_GEN_COL_0_WIDTH, "Src MAC");

    mvwprintw(m_pWin, row++, PAGE_GEN_COL_0, "%-*s", PAGE_GEN_COL_0_WIDTH, "Dst IP");
    mvwprintw(m_pWin, row++, PAGE_GEN_COL_0, "%-*s", PAGE_GEN_COL_0_WIDTH, "Src IP");

    mvwprintw(m_pWin, row++, PAGE_GEN_COL_0, "%-*s", PAGE_GEN_COL_0_WIDTH, "Dst UDP Port");
    mvwprintw(m_pWin, row++, PAGE_GEN_COL_0, "%-*s", PAGE_GEN_COL_0_WIDTH, "Src UDP Port");

    mvwprintw(m_pWin, row++, PAGE_GEN_COL_0, "%-*s", PAGE_GEN_COL_0_WIDTH, "Pkt len (B)");
    mvwprintw(m_pWin, row++, PAGE_GEN_COL_0, "%-*s", PAGE_GEN_COL_0_WIDTH, "Period (us)");
}


void PageGen::DrawData(uint32_t startDataIdx)
{

    char tmpStr[32];

   int row = DATA_ROW_START+1;
    
    wmove(m_pWin, row, COL_S);
    
    PortPCAP *pEntry = m_pPorts->at(m_selectedPort);   
    setcolor(m_pWin, COLOR_BRIGHT_WHITE, COLOR_BLACK);

    pEntry->TxPacket().ethHdr.dstMac.ToString(tmpStr);
    mvwprintw(m_pWin, row++, PAGE_GEN_COL_1, "%-*s", PAGE_GEN_COL_1_WIDTH, tmpStr);
    pEntry->TxPacket().ethHdr.srcMac.ToString(tmpStr);
    mvwprintw(m_pWin, row++, PAGE_GEN_COL_1, "%-*s", PAGE_GEN_COL_1_WIDTH, tmpStr);
    

    pEntry->TxPacket().ipHdr.dstAddress.ToString(tmpStr);
    mvwprintw(m_pWin, row++, PAGE_GEN_COL_1, "%-*s", PAGE_GEN_COL_1_WIDTH, tmpStr);
    pEntry->TxPacket().ipHdr.srcAddress.ToString(tmpStr);
    mvwprintw(m_pWin, row++, PAGE_GEN_COL_1, "%-*s", PAGE_GEN_COL_1_WIDTH, tmpStr);


    UDPPortToStr(pEntry->TxPacket().udpHdr.dstPort, tmpStr);
    mvwprintw(m_pWin, row++, PAGE_GEN_COL_1, "%-*s", PAGE_GEN_COL_1_WIDTH, tmpStr);
    UDPPortToStr(pEntry->TxPacket().udpHdr.srcPort, tmpStr);
    mvwprintw(m_pWin, row++, PAGE_GEN_COL_1, "%-*s", PAGE_GEN_COL_1_WIDTH, tmpStr);

    mvwprintw(m_pWin, row++, PAGE_GEN_COL_1, "%-*u", PAGE_GEN_COL_1_WIDTH, pEntry->TxPacket().pktLenB);
    mvwprintw(m_pWin, row++, PAGE_GEN_COL_1, "%-*u", PAGE_GEN_COL_1_WIDTH, pEntry->TxPeriodUS());

    row+=2;

    mvwprintw(m_pWin, row, 0, "[Press T to start/stop transmit on selected interface]");
}

bool PageGen::OnKeyPress(int ch) 
{
    if(ch == 'T')
    {
        if(!m_pPorts->at(m_selectedPort)->isActive)
        {
            m_pPorts->at(m_selectedPort)->PortOpen();
        }

        if(!m_pPorts->at(m_selectedPort)->isTxActive)
        {
            m_pPorts->at(m_selectedPort)->StartTransmit();
        }
        else
        {
            m_pPorts->at(m_selectedPort)->StopTransmit();
        }
        return true;
    }
    else if(ch == KEY_UP)
    {
        if(m_selectedPort>0)
        {
            m_selectedPort --;
        }
        return true;
    }
    else if(ch == KEY_DOWN)
    {   
        if(m_selectedPort < m_pPorts->size() - 1)
        {
            m_selectedPort++;
        }
        return true;
    }

    DrawPage(0);

    return false;

}