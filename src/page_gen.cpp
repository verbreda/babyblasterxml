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
#include "port_list.h"


#define COL_IDX_ID 0
#define COL_IDX_NAME 1
#define COL_IDX_TX_STATUS 2
#define COL_IDX_TX_PKT 3
#define COL_IDX_PKTS 4

#define COL_WIDTH_ID 2
#define COL_WIDTH_NAME IFNAMSIZ
#define COL_WIDTH_TX_STATUS 9
#define COL_WIDTH_TX_PKT 20
#define COL_WIDTH_PKTS 20

PageGen::PageGen(WINDOW *pWin, Data &data) : PageBase(pWin, data, "Gen")
{
    SetColumn(COL_IDX_ID, "Id", COL_WIDTH_ID, AlignRight);
    SetColumn(COL_IDX_NAME, "Interface", COL_WIDTH_NAME, AlignLeft);
    SetColumn(COL_IDX_TX_STATUS, "TX Status", COL_WIDTH_TX_STATUS, AlignLeft);
    SetColumn(COL_IDX_TX_PKT, "TX Pkt", COL_WIDTH_TX_PKT, AlignLeft);
    SetColumn(COL_IDX_PKTS, "Definitions", COL_WIDTH_PKTS, AlignLeft);
}


void PageGen::DrawData()
{
   uint32_t row = 0;

    for(uint32_t i = 0; i < GetData().Ports.size(); i++)
    {
        PortPCAP *pEntry = GetData().Ports.at(i);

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

        SetData(row, COL_IDX_TX_PKT, pEntry->TxPacket().name);

        row++;
    }

    row = 0;

    char ch = 'a';
    char tmpStr[32];

    for(uint32_t idx = 0; idx < GetConfig().PacketDefs.size(); idx++)
    {
        PktDef def = GetConfig().PacketDefs.at(idx);
        sprintf(tmpStr, "%c. %-s", ch, def.name.c_str());

        SetData(row, COL_IDX_PKTS, std::string(tmpStr));
        row++;
        ch++;
    }


    PageBase::TableDef::DrawData(m_pWin);

    SetColor(THEME_COLOR_HEADER_FG, THEME_COLOR_PRIMARY_BG);
    mvwprintw(m_pWin, PAGE_INPUT_ROW, PAGE_INPUT_COL, "[Space] to toggle transmit on interface");
    
    
}

bool PageGen::OnKeyPress(int ch) 
{
    uint32_t selectedPort = GetData().Ports.SelectedIdx();


    if((ch >= 'a') && (ch < ('a' + (int)GetConfig().PacketDefs.size())))
    {
        int pktDefIdx = ch - 'a';
        if(selectedPort < GetData().Ports.size())
        {
            GetData().Ports.at(selectedPort)->SetTxPacket(GetConfig().PacketDefs[pktDefIdx]);
            return true;
        }
    }
    else
    {
        switch(ch)
        {
            case ' ':
            if(!GetData().Ports[selectedPort]->isActive)
            {
                GetData().Ports[selectedPort]->PortOpen();
            }

            if(!GetData().Ports[selectedPort]->isTxActive)
            {
                if(GetData().Ports[selectedPort]->TxPacket().name == "undefined")
                {
                    ErrorMsg("ERROR: need to assign packet definition to interface");
                }
                else if(GetData().Ports[selectedPort]->StartTransmit() != STATUS_OK)
                {
                    ErrorMsg("ERROR: unable to start transmit");
                }
            }
            else
            {
                GetData().Ports[selectedPort]->StopTransmit();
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

            default:
            break;
        };
    }

    return false;

}