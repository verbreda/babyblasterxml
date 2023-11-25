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
#include <unistd.h>

#define PAGE_IFACE_COL_S COL_S
#define PAGE_IFACE_COL_0 (PAGE_IFACE_COL_S + COL_S_WIDTH + COL_GAP)
#define PAGE_IFACE_COL_0_WIDTH IFNAMSIZ

#define PAGE_IFACE_COL_1 (PAGE_IFACE_COL_0 + PAGE_IFACE_COL_0_WIDTH + COL_GAP)
#define PAGE_IFACE_COL_1_WIDTH (MAC_ADDRESS_STR_LEN-1)

#define PAGE_IFACE_COL_2 (PAGE_IFACE_COL_1 + PAGE_IFACE_COL_1_WIDTH + COL_GAP)
#define PAGE_IFACE_COL_2_WIDTH (IPV4_MAX_STR_LEN-1)

#define PAGE_IFACE_COL_3 (PAGE_IFACE_COL_2 + PAGE_IFACE_COL_2_WIDTH + COL_GAP)
#define PAGE_IFACE_COL_3_WIDTH 9

#define PAGE_IFACE_COL_4 (PAGE_IFACE_COL_3 + PAGE_IFACE_COL_3_WIDTH + COL_GAP)
#define PAGE_IFACE_COL_4_WIDTH 9

#define DATA_ROW_START 3


PageIfaces::PageIfaces(WINDOW *pWin, PortList *pPorts) : PageBase(pWin, "IF")
{
    m_pPorts = pPorts;
}


void PageIfaces::DrawHeaders()
{
    int row = HEADER_ROW_START;

    setcolor(m_pWin, HEADER_FG_COLOR, HEADER_BG_COLOR);
    mvwprintw(m_pWin, row, PAGE_IFACE_COL_0, "%-*s", PAGE_IFACE_COL_0_WIDTH, "Interface");
    mvwhline(m_pWin, row+1, PAGE_IFACE_COL_0, 0, PAGE_IFACE_COL_0_WIDTH);
    mvwprintw(m_pWin, row, PAGE_IFACE_COL_1, "%-*s", PAGE_IFACE_COL_1_WIDTH, "MAC address");
    mvwhline(m_pWin, row+1, PAGE_IFACE_COL_1, 0, PAGE_IFACE_COL_1_WIDTH);
    mvwprintw(m_pWin, row, PAGE_IFACE_COL_2, "%-*s", PAGE_IFACE_COL_2_WIDTH, "IPv4 address");
    mvwhline(m_pWin, row+1, PAGE_IFACE_COL_2, 0, PAGE_IFACE_COL_2_WIDTH);
    mvwprintw(m_pWin, row, PAGE_IFACE_COL_3, "%-*s", PAGE_IFACE_COL_3_WIDTH, "RX Status");
    mvwhline(m_pWin, row+1, PAGE_IFACE_COL_3, 0, PAGE_IFACE_COL_3_WIDTH);
    mvwprintw(m_pWin, row, PAGE_IFACE_COL_4, "%-*s", PAGE_IFACE_COL_4_WIDTH, "TX Status");
    mvwhline(m_pWin, row+1, PAGE_IFACE_COL_4, 0, PAGE_IFACE_COL_4_WIDTH);
}


void PageIfaces::DrawData()
{

    char tmpStr[32];

    int row = DATA_ROW_START;
    
    for(uint32_t i = 0; i < m_pPorts->size(); i++)
    {
        PortPCAP *pEntry = m_pPorts->at(i);

        setcolor(m_pWin, HEADER_FG_COLOR, HEADER_BG_COLOR);
        mvwprintw(m_pWin, row, COL_S, "%u", i);

        if(i == m_pPorts->SelectedIdx())
        {
            setcolor(m_pWin, SELECTED_FG_COLOR, SELECTED_BG_COLOR);
        }
        else
        {
            setcolor(m_pWin, NORMAL_FG_COLOR, NORMAL_BG_COLOR);
        }

        mvwprintw(m_pWin, row, PAGE_IFACE_COL_0, "%-*s", PAGE_IFACE_COL_0_WIDTH, pEntry->ifName);

        setcolor(m_pWin, NORMAL_FG_COLOR, NORMAL_BG_COLOR);

        pEntry->macAddress.ToString(tmpStr);
        mvwprintw(m_pWin, row, PAGE_IFACE_COL_1, "%-*s", PAGE_IFACE_COL_1_WIDTH, tmpStr);

        pEntry->ipAddress.ToString(tmpStr);
        mvwprintw(m_pWin, row, PAGE_IFACE_COL_2, "%-*s", PAGE_IFACE_COL_2_WIDTH, tmpStr);

        if(pEntry->isActive)
        {
            setcolor(m_pWin, ACTIVE_FG_COLOR, ACTIVE_BG_COLOR);
            mvwprintw(m_pWin, row, PAGE_IFACE_COL_3, "%-*s", PAGE_IFACE_COL_3_WIDTH, "Active");
        }
        else
        {
            setcolor(m_pWin, INACTIVE_FG_COLOR, INACTIVE_BG_COLOR);
            mvwprintw(m_pWin, row, PAGE_IFACE_COL_3, "%-*s", PAGE_IFACE_COL_3_WIDTH, "Inactive");
        }

        if(pEntry->isTxActive)
        {
            setcolor(m_pWin, ACTIVE_FG_COLOR, ACTIVE_BG_COLOR);
            mvwprintw(m_pWin, row, PAGE_IFACE_COL_4, "%-*s", PAGE_IFACE_COL_4_WIDTH, "Active");
        }
        else
        {
            setcolor(m_pWin, INACTIVE_FG_COLOR, INACTIVE_BG_COLOR);
            mvwprintw(m_pWin, row, PAGE_IFACE_COL_4, "%-*s", PAGE_IFACE_COL_4_WIDTH, "Inactive");
        }

        row++;
    }

    setcolor(m_pWin, HEADER_FG_COLOR, HEADER_BG_COLOR);
    mvwprintw(m_pWin, PAGE_INPUT_ROW, PAGE_INPUT_COL, "[R]eceive on interface; Set capture [F]ilter");
}

bool PageIfaces::OnKeyPress(int ch) 
{
    uint32_t selectedPort = m_pPorts->SelectedIdx();


    char tmpStr[128];

    switch(ch)
    {
    case ' ':
    case 'R':
        if(selectedPort < m_pPorts->size())
        {
            if(m_pPorts->at(selectedPort)->isActive)
            {
                m_pPorts->at(selectedPort)->PortClose();
            }
            else
            {
                m_pPorts->at(selectedPort)->PortOpen();
            }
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

    case 'F':
        if(selectedPort < m_pPorts->size())
        {
            setcolor(m_pWin, NORMAL_FG_COLOR, NORMAL_BG_COLOR);
            EraseRow(m_pWin, PAGE_INPUT_ROW);
            wprintw(m_pWin, "Set capture filter: ");
            if(STATUS_OK == InputStr(m_pWin, tmpStr, 128))
            {
            
                if(m_pPorts->at(selectedPort)->SetCaptureFilter(tmpStr) == STATUS_ERROR)
                {
                    ErrorMsg(m_pWin, "Invalid filter. Press key.");                   
                }
                if(m_pPorts->at(selectedPort)->isActive)
                {
                    m_pPorts->at(selectedPort)->PortClose();
                    m_pPorts->at(selectedPort)->PortOpen();
                }
            }
            else
            {
                ErrorMsg(m_pWin, "Invalid filter -- press key.");
            }
        }
        else
        {
            EraseRow(m_pWin, PAGE_INPUT_ROW);
            ErrorMsg(m_pWin, "Select inteface first -- press key.");
        }
        return true;
        break;

        default:
        break;
    };

    return false;

}
