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
#include "page_ifaces.h"
#include "port.h"

#define PAGE_IFACE_COL_S COL_S
#define PAGE_IFACE_COL_0 COL_0
#define PAGE_IFACE_COL_0_WIDTH IFNAMSIZ

#define PAGE_IFACE_COL_1 (PAGE_IFACE_COL_0 + PAGE_IFACE_COL_0_WIDTH + COL_GAP)
#define PAGE_IFACE_COL_1_WIDTH MAC_ADDRESS_STR_LEN

#define PAGE_IFACE_COL_2 (PAGE_IFACE_COL_1 + PAGE_IFACE_COL_1_WIDTH + COL_GAP)
#define PAGE_IFACE_COL_2_WIDTH IPV4_MAX_STR_LEN

#define PAGE_IFACE_COL_3 (PAGE_IFACE_COL_2 + PAGE_IFACE_COL_2_WIDTH + COL_GAP)
#define PAGE_IFACE_COL_3_WIDTH 9

#define PAGE_IFACE_COL_4 (PAGE_IFACE_COL_3 + PAGE_IFACE_COL_3_WIDTH + COL_GAP)
#define PAGE_IFACE_COL_4_WIDTH 9

PageIfaces::PageIfaces(WINDOW *pWin, PortList *pPorts) : PageBase(pWin, "IFaces", pPorts->size())
{
    m_pPorts = pPorts;
    m_selectedPort = 0;
}


void PageIfaces::DrawHeaders()
{
    int row = HEADER_ROW_START;

    setcolor(m_pWin, COLOR_CYAN, COLOR_BLACK);
    mvwprintw(m_pWin, row, PAGE_IFACE_COL_0, "%-*s", PAGE_IFACE_COL_0_WIDTH, "Interface");
    mvwprintw(m_pWin, row, PAGE_IFACE_COL_1, "%-*s", PAGE_IFACE_COL_1_WIDTH, "MAC address");
    mvwprintw(m_pWin, row, PAGE_IFACE_COL_2, "%-*s", PAGE_IFACE_COL_2_WIDTH, "IPv4 address");
    mvwprintw(m_pWin, row, PAGE_IFACE_COL_3, "%-*s", PAGE_IFACE_COL_3_WIDTH, "RX Status");
    mvwprintw(m_pWin, row, PAGE_IFACE_COL_4, "%-*s", PAGE_IFACE_COL_4_WIDTH, "TX Status");
    
    row+=2;
    mvwhline(m_pWin, row, COL_S, '-', COLS);
    
}


void PageIfaces::DrawData(uint32_t startDataIdx)
{

    char tmpStr[32];

   int row = DATA_ROW_START;
    
    wmove(m_pWin, row, COL_S);
    wclrtobot(m_pWin);
    
    for(uint32_t i = 0; i < m_pPorts->size(); i++)
    {
        PortPCAP *pEntry = m_pPorts->at(i);

        setcolor(m_pWin, COLOR_CYAN, COLOR_BLACK);
        mvwprintw(m_pWin, row, COL_S, "%u", i);

        if(i == m_selectedPort)
        {
            setcolor(m_pWin, COLOR_BLACK, COLOR_CYAN);

        }
        else
        {
            setcolor(m_pWin, COLOR_BRIGHT_WHITE, COLOR_BLACK);
        }

        mvwprintw(m_pWin, row, PAGE_IFACE_COL_0, "%-*s", PAGE_IFACE_COL_0_WIDTH, pEntry->ifName);

        setcolor(m_pWin, COLOR_BRIGHT_WHITE, COLOR_BLACK);

        pEntry->macAddress.ToString(tmpStr);
        mvwprintw(m_pWin, row, PAGE_IFACE_COL_1, "%-*s", PAGE_IFACE_COL_1_WIDTH, tmpStr);

        pEntry->ipAddress.ToString(tmpStr);
        mvwprintw(m_pWin, row, PAGE_IFACE_COL_2, "%-*s", PAGE_IFACE_COL_2_WIDTH, tmpStr);

        if(pEntry->isActive)
        {
            setcolor(m_pWin, COLOR_BRIGHT_GREEN, COLOR_BLACK);
            mvwprintw(m_pWin, row, PAGE_IFACE_COL_3, "%-*s", PAGE_IFACE_COL_3_WIDTH, "Active");
        }
        else
        {
            setcolor(m_pWin, COLOR_BRIGHT_RED, COLOR_BLACK);
            mvwprintw(m_pWin, row, PAGE_IFACE_COL_3, "%-*s", PAGE_IFACE_COL_3_WIDTH, "Inactive");
        }

        if(pEntry->isTxActive)
        {
            setcolor(m_pWin, COLOR_BRIGHT_GREEN, COLOR_BLACK);
            mvwprintw(m_pWin, row, PAGE_IFACE_COL_4, "%-*s", PAGE_IFACE_COL_4_WIDTH, "Active");
        }
        else
        {
            setcolor(m_pWin, COLOR_BRIGHT_RED, COLOR_BLACK);
            mvwprintw(m_pWin, row, PAGE_IFACE_COL_4, "%-*s", PAGE_IFACE_COL_4_WIDTH, "Inactive");
        }

        row++;
    }

    row++;
    setcolor(m_pWin, COLOR_WHITE, COLOR_BLACK);
    mvwprintw(m_pWin, row, 0, "[Press spacebar or R to receive on selected interface]");
    row++;
    mvwprintw(m_pWin, row, 0, "[Press T to start transmit on selected interface]");
}

bool PageIfaces::OnKeyPress(int ch) 
{
    if((ch == ' ')||(ch == 'R'))
    {
        if(m_pPorts->at(m_selectedPort)->isActive)
        {
            m_pPorts->at(m_selectedPort)->PortClose();
        }
        else
        {
            m_pPorts->at(m_selectedPort)->PortOpen();
        }
        return true;
    }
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