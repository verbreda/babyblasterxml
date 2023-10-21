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

#define PAGE_IFACE_COL_S COL_S
#define PAGE_IFACE_COL_0 COL_0
#define PAGE_IFACE_COL_0_WIDTH IFNAMSIZ

#define PAGE_IFACE_COL_1 (PAGE_IFACE_COL_0 + PAGE_IFACE_COL_0_WIDTH + COL_GAP)
#define PAGE_IFACE_COL_1_WIDTH MAC_ADDRESS_STR_LEN

#define PAGE_IFACE_COL_2 (PAGE_IFACE_COL_1 + PAGE_IFACE_COL_1_WIDTH + COL_GAP)
#define PAGE_IFACE_COL_2_WIDTH IPV4_MAX_STR_LEN



PageIfaces::PageIfaces(WINDOW *pWin, PortList *pPorts) : PageBase(pWin, NET_DATA_MAX_COUNT)
{
    m_pPorts = pPorts;
}


void PageIfaces::DrawHeaders()
{
    int row = HEADER_ROW_START;

    setcolor(m_pWin, COLOR_CYAN, COLOR_BLACK);
    mvwprintw(m_pWin, row, PAGE_IFACE_COL_0, "%-*s", PAGE_IFACE_COL_0_WIDTH, "Interface");
    mvwprintw(m_pWin, row, PAGE_IFACE_COL_1, "%-*s", PAGE_IFACE_COL_1_WIDTH, "MAC address");
    mvwprintw(m_pWin, row, PAGE_IFACE_COL_2, "%-*s", PAGE_IFACE_COL_2_WIDTH, "IPv4 address");
    
    row+=2;
    mvwhline(m_pWin, row, COL_S, '-', COLS);
    
}


void PageIfaces::DrawData(uint32_t startDataIdx)
{

    char tmpStr[32];

   int row = DATA_ROW_START;
    
    wmove(m_pWin, row, COL_S);
    wclrtobot(m_pWin);
    
    for(int i = 0; i < m_pPorts->size(); i++)
    {
        PortEntry entry = m_pPorts->at(i);

        setcolor(m_pWin, COLOR_CYAN, COLOR_BLACK);
        mvwprintw(m_pWin, row, COL_S, "%u", i);

        setcolor(m_pWin, COLOR_BRIGHT_WHITE, COLOR_BLACK);
        mvwprintw(m_pWin, row, PAGE_IFACE_COL_0, "%-*s", PAGE_IFACE_COL_0_WIDTH, entry.ifName);

        entry.macAddress.ToString(tmpStr);
        mvwprintw(m_pWin, row, PAGE_IFACE_COL_1, "%-*s", PAGE_IFACE_COL_1_WIDTH, tmpStr);

        entry.ipAddress.ToString(tmpStr);
        mvwprintw(m_pWin, row, PAGE_IFACE_COL_2, "%-*s", PAGE_IFACE_COL_2_WIDTH, tmpStr);

        row++;
    }
}