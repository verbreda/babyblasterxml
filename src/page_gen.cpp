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
#define PAGE_GEN_COL_0 (PAGE_GEN_COL_S + COL_S_WIDTH + COL_GAP)
#define PAGE_GEN_COL_0_WIDTH 16

#define PAGE_GEN_COL_1 (PAGE_GEN_COL_0 + PAGE_GEN_COL_0_WIDTH + COL_GAP)
#define PAGE_GEN_COL_1_WIDTH 16


#define PAGE_GEN_COL_2 (PAGE_GEN_COL_1 + PAGE_GEN_COL_1_WIDTH + COL_GAP)
#define PAGE_GEN_COL_2_WIDTH 16

#define PAGE_GEN_COL_3 (PAGE_GEN_COL_2 + PAGE_GEN_COL_2_WIDTH + COL_GAP)
#define PAGE_GEN_COL_3_WIDTH 16

#define PAGE_GEN_INPUT_ROW 20

#define DATA_ROW_START 3


PageGen::PageGen(WINDOW *pWin, PortList *pPorts, PktDefs *pPkts) : PageBase(pWin, "Gen")
{
    m_pPorts = pPorts;
    m_pPkts = pPkts;
}


void PageGen::DrawHeaders()
{
    int row = HEADER_ROW_START;

    setcolor(m_pWin, HEADER_FG_COLOR, HEADER_BG_COLOR);
    mvwprintw(m_pWin, row, PAGE_GEN_COL_0, "%-*s", PAGE_GEN_COL_0_WIDTH, "Interface");
    mvwprintw(m_pWin, row, PAGE_GEN_COL_1, "%-*s", PAGE_GEN_COL_1_WIDTH, "TX Status");
    mvwprintw(m_pWin, row, PAGE_GEN_COL_2, "%-*s", PAGE_GEN_COL_2_WIDTH, "TX Pkt");
    mvwprintw(m_pWin, row, PAGE_GEN_COL_3, "%-*s", PAGE_GEN_COL_3_WIDTH, "Definitions");
    row++;
    mvwhline(m_pWin, row, COL_S, 0, COLS);
}


void PageGen::DrawData()
{
   uint32_t row = DATA_ROW_START;

    for(uint32_t idx = 0; idx < m_pPorts->size(); idx++)
    {
        setcolor(m_pWin, HEADER_FG_COLOR, HEADER_BG_COLOR);
        mvwprintw(m_pWin, row, COL_S, "%u", idx);

        if(idx == m_pPorts->SelectedIdx())
        {
            setcolor(m_pWin, SELECTED_FG_COLOR, SELECTED_BG_COLOR);
        }
        else
        {
            setcolor(m_pWin, NORMAL_FG_COLOR, NORMAL_BG_COLOR);
        }

        if(idx < m_pPorts->size())
        {
            PortPCAP *pEntry = m_pPorts->at(idx);
            mvwprintw(m_pWin, row, PAGE_GEN_COL_0, "%-*s", PAGE_GEN_COL_0_WIDTH, pEntry->ifName);

            if(pEntry->isTxActive)
            {
                setcolor(m_pWin, ACTIVE_FG_COLOR, ACTIVE_BG_COLOR);
                mvwprintw(m_pWin, row, PAGE_GEN_COL_1, "%-*s", PAGE_GEN_COL_1_WIDTH, "Active");
            }
            else
            {
                setcolor(m_pWin, INACTIVE_FG_COLOR, INACTIVE_BG_COLOR);
                mvwprintw(m_pWin, row, PAGE_GEN_COL_1, "%-*s", PAGE_GEN_COL_1_WIDTH, "Inactive");
            }
            setcolor(m_pWin, NORMAL_FG_COLOR, NORMAL_BG_COLOR);
            mvwprintw(m_pWin, row, PAGE_GEN_COL_2, "%-*s", PAGE_GEN_COL_2_WIDTH, pEntry->TxPacket().name.c_str());
        }

        row++;
    }


    setcolor(m_pWin, HEADER_FG_COLOR, HEADER_BG_COLOR);
    mvwprintw(m_pWin, LINES-1, 0, "Toggle [T]ransmit on interface]");
    
    row = DATA_ROW_START;

    char ch = 'a';

    for(uint32_t idx = 0; idx < m_pPkts->size(); idx++)
    {
        PktDef def = m_pPkts->at(idx);
        mvwprintw(m_pWin, row, PAGE_GEN_COL_3, "%c. %-*s", ch, PAGE_GEN_COL_3_WIDTH, def.name.c_str());
        row++;
        ch++;
    }
}

bool PageGen::OnKeyPress(int ch) 
{
    uint32_t selectedPort = m_pPorts->SelectedIdx();


    if((ch >= 'a') && (ch < ('a' + (int)m_pPkts->size())))
    {
        int pktDefIdx = ch - 'a';
        if(selectedPort < m_pPorts->size())
        {
            m_pPorts->at(selectedPort)->SetTxPacket(m_pPkts->at(pktDefIdx));
            return true;
        }
    }
    else
    {
        switch(ch)
        {
            case 'T':
            if(!m_pPorts->at(selectedPort)->isActive)
            {
                m_pPorts->at(selectedPort)->PortOpen();
            }

            if(!m_pPorts->at(selectedPort)->isTxActive)
            {
                m_pPorts->at(selectedPort)->StartTransmit();
            }
            else
            {
                m_pPorts->at(selectedPort)->StopTransmit();
            }

            return true;
            break;

            case KEY_UP:
            m_pPorts->LineUp();
            return true;
            break;

            case KEY_DOWN:
            m_pPorts->LineDown();
            return true;
            break;

            default:
            break;
        };
    }

    return false;

}