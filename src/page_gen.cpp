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


PageGen::PageGen(WINDOW *pWin, PortList *pPorts, PktDefs *pPkts) : PageBase(pWin, "Gen", pPorts->size())
{
    m_pPorts = pPorts;
    m_pPkts = pPkts;
    m_selectedPort = 0;

}


void PageGen::DrawHeaders()
{
    int row = HEADER_ROW_START;

    SET_HEADER_COLOR;
    mvwprintw(m_pWin, row, PAGE_GEN_COL_0, "%-*s", PAGE_GEN_COL_0_WIDTH, "Interface");
    mvwprintw(m_pWin, row, PAGE_GEN_COL_1, "%-*s", PAGE_GEN_COL_1_WIDTH, "TX Status");
    mvwprintw(m_pWin, row, PAGE_GEN_COL_2, "%-*s", PAGE_GEN_COL_2_WIDTH, "TX Pkt Def");
    row++;
    mvwhline(m_pWin, row, COL_S, 0, COLS);
}


void PageGen::DrawData(uint32_t startDataIdx)
{
    m_selectedPort = startDataIdx;

    uint32_t row = DATA_ROW_START;

    for(uint32_t idx = 0; idx < m_pPorts->size(); idx++)
    {
        SET_HEADER_COLOR;
        mvwprintw(m_pWin, row, COL_S, "%u", idx);

        if(idx == startDataIdx)
        {
            SET_SELECTED_COLOR;
        }
        else
        {
            SET_NORMAL_COLOR;
        }

        if(idx < m_pPorts->size())
        {
            PortPCAP *pEntry = m_pPorts->at(idx);
            mvwprintw(m_pWin, row, PAGE_GEN_COL_0, "%-*s", PAGE_GEN_COL_0_WIDTH, pEntry->ifName);

            if(pEntry->isTxActive)
            {
                SET_ACTIVE_COLOR;
                mvwprintw(m_pWin, row, PAGE_GEN_COL_1, "%-*s", PAGE_GEN_COL_1_WIDTH, "Active");
            }
            else
            {
                SET_INACTIVE_COLOR;
                mvwprintw(m_pWin, row, PAGE_GEN_COL_1, "%-*s", PAGE_GEN_COL_1_WIDTH, "Inactive");
            }

            if(pEntry->TxPacket() != NULL)
            {
                SET_NORMAL_COLOR;
                mvwprintw(m_pWin, row, PAGE_GEN_COL_2, "%-*s", PAGE_GEN_COL_2_WIDTH, pEntry->TxPacket()->name.c_str());
            }
        }

        row++;
    }


    row++;

    SET_HEADER_COLOR;
    mvwprintw(m_pWin, LINES-1, 0, "[Press T to start/stop transmit on selected interface]");
    
    row = DATA_ROW_START;

    if(m_selectedPort < m_pPorts->size())
    {
        PortPCAP *pEntry = m_pPorts->at(m_selectedPort);

        for(uint32_t idx = 0; idx < m_pPkts->size(); idx++)
        {
            if(&m_pPkts->at(idx) == pEntry->TxPacket())
            {
                setcolor(m_pWin, COLOR_BRIGHT_BLACK, COLOR_WHITE);
            }
            else
            {
                setcolor(m_pWin, COLOR_BRIGHT_WHITE, COLOR_BLACK);
            }


            PktDef def = m_pPkts->at(idx);
            mvwprintw(m_pWin, row, PAGE_GEN_COL_2, "%-*s", PAGE_GEN_COL_2_WIDTH, def.name.c_str());
            row++;
        }
    }

}

bool PageGen::OnKeyPress(int ch) 
{
    if(m_selectedPort < m_pPorts->size())
    {
        switch(ch)
        {
            case 'T':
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
            break;

            default:
            break;
        };

        if(ch =='K')
        {
            WINDOW *local_win;

            local_win = newwin(50, 50, 8, 8);
            box(local_win, 0 , 0);		/* 0, 0 gives default characters 
                            * for the vertical and horizontal
                            * lines			*/
            wrefresh(local_win);		
        }
    }

    DrawPage(0);

    return false;

}