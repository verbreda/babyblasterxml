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
#include <string>

#define COL_IDX_ID 0
#define COL_IDX_NAME 1
#define COL_IDX_MAC 2
#define COL_IDX_IP 3
#define COL_IDX_RX_STATUS 4
#define COL_IDX_TX_STATUS 5

#define COL_WIDTH_ID 2
#define COL_WIDTH_NAME IFNAMSIZ
#define COL_WIDTH_MAC (MAC_ADDRESS_STR_LEN-1)
#define COL_WIDTH_IP  (IPV4_MAX_STR_LEN-1)
#define COL_WIDTH_RX_STATUS 9
#define COL_WIDTH_TX_STATUS 9



PageIfaces::PageIfaces(WINDOW *pWin, Data &data) : PageBase(pWin, data, "IF")
{
    SetColumn(COL_IDX_ID, "Id", COL_WIDTH_ID, AlignRight);
    SetColumn(COL_IDX_NAME, "Interface", COL_WIDTH_NAME, AlignLeft);
    SetColumn(COL_IDX_MAC, "MAC Address", COL_WIDTH_MAC, AlignLeft);
    SetColumn(COL_IDX_IP, "IPv4 Address", COL_WIDTH_IP, AlignLeft);
    SetColumn(COL_IDX_RX_STATUS, "RX Status", COL_WIDTH_RX_STATUS, AlignLeft);
    SetColumn(COL_IDX_TX_STATUS, "TX Status", COL_WIDTH_TX_STATUS, AlignLeft);
}


void PageIfaces::DrawData()
{

    char tmpStr[32];

    int row = 0;
    
    for(uint32_t i = 0; i < GetData().Ports.size(); i++)
    {
        PortPCAP *pEntry =GetData().Ports[i];

        SetCellColor(row, COL_IDX_ID, THEME_COLOR_HEADER_FG, THEME_COLOR_PRIMARY_BG);
        SetData(row, COL_IDX_ID, std::to_string(i));

        if(i == GetData().Ports.SelectedIdx())
        {
            SetCellColor(row, COL_IDX_NAME, THEME_COLOR_SELECTED_FG, THEME_COLOR_SELECTED_BG);
        }
        else
        {
            SetCellColor(row, COL_IDX_NAME, THEME_COLOR_NORMAL_FG, THEME_COLOR_PRIMARY_BG);
        }

        SetData(row, COL_IDX_NAME, std::string(pEntry->ifName));

        pEntry->macAddress.ToString(tmpStr);
        SetData(row, COL_IDX_MAC, std::string(tmpStr));


        pEntry->ipAddress.ToString(tmpStr);
        SetData(row, COL_IDX_IP, std::string(tmpStr));

        if(pEntry->isActive)
        {
            SetCellColor(row, COL_IDX_RX_STATUS, THEME_COLOR_ACTIVE_FG, THEME_COLOR_PRIMARY_BG);
            SetData(row, COL_IDX_RX_STATUS, "Active");
        }
        else
        {
            SetCellColor(row, COL_IDX_RX_STATUS, THEME_COLOR_INACTIVE_FG, THEME_COLOR_PRIMARY_BG);
            SetData(row, COL_IDX_RX_STATUS, "Inactive");
        }

        if(pEntry->isTxActive)
        {
            SetCellColor(row, COL_IDX_TX_STATUS, THEME_COLOR_ACTIVE_FG, THEME_COLOR_PRIMARY_BG);
            SetData(row, COL_IDX_TX_STATUS, "Active");
        }
        else
        {
            SetCellColor(row, COL_IDX_TX_STATUS, THEME_COLOR_INACTIVE_FG, THEME_COLOR_PRIMARY_BG);
            SetData(row, COL_IDX_TX_STATUS, "Inactive");
        }

        row++;
    }

    PageBase::TableDef::DrawData(m_pWin);

    SetColor(THEME_COLOR_HEADER_FG, THEME_COLOR_PRIMARY_BG);
    mvwprintw(m_pWin, PAGE_INPUT_ROW, PAGE_INPUT_COL, "[R]eceive on interface; Set capture [F]ilter");
}

bool PageIfaces::OnKeyPress(int ch) 
{
    uint32_t selectedPort = GetData().Ports.SelectedIdx();


    char tmpStr[128];

    switch(ch)
    {
    case ' ':
    case 'R':
        if(selectedPort < GetData().Ports.size())
        {
            if(GetData().Ports.at(selectedPort)->isActive)
            {
                GetData().Ports.at(selectedPort)->PortClose();
            }
            else
            {
                GetData().Ports.at(selectedPort)->PortOpen();
            }
        }
        return true;
        break;

    case KEY_UP:
        GetData().Ports.LineUp();
        return true;
        break;
    
    case KEY_DOWN:
        GetData().Ports.LineDown();
        return true;
        break;

    case 'F':
        if(selectedPort < GetData().Ports.size())
        {
            SetColor(THEME_COLOR_NORMAL_FG, THEME_COLOR_PRIMARY_BG);
            EraseRow(m_pWin, PAGE_INPUT_ROW);
            wprintw(m_pWin, "Set capture filter: ");
            if(STATUS_OK == InputStr(m_pWin, tmpStr, 128))
            {
            
                if(GetData().Ports.at(selectedPort)->SetCaptureFilter(tmpStr) == STATUS_ERROR)
                {
                    ErrorMsg("Invalid filter. Press key.");                   
                }
                if(GetData().Ports.at(selectedPort)->isActive)
                {
                    GetData().Ports.at(selectedPort)->PortClose();
                    GetData().Ports.at(selectedPort)->PortOpen();
                }
            }
            else
            {
                ErrorMsg("Invalid filter -- press key.");
            }
        }
        else
        {
            EraseRow(m_pWin, PAGE_INPUT_ROW);
            ErrorMsg("Select inteface first -- press key.");
        }
        return true;
        break;

        default:
        break;
    };

    return false;

}
