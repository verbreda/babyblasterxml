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
#include "page_pkts.h"
#include "data.h"

#define PAGE_PKTS_COL_LIST_START (COL_S + COL_S_WIDTH + COL_GAP)

#define PAGE_PKTS_COL_LIST_WIDTH 36

#define PAGE_PKTS_COL_FIELD_START PAGE_PKTS_COL_LIST_START + PAGE_PKTS_COL_LIST_WIDTH + COL_GAP
#define PAGE_PKTS_COL_FIELD_WIDTH 18
#define PAGE_PKTS_COL_VALUE_START PAGE_PKTS_COL_FIELD_START + PAGE_PKTS_COL_FIELD_WIDTH + COL_GAP
#define PAGE_PKTS_COL_VALUE_WIDTH 18

#define DATA_ROW_START 3

PagePkts::PagePkts(WINDOW *pWin, Data &data) : PageBase(pWin, data, "Pkts")
{
}


void PagePkts::DrawHeaders()
{
    int row = HEADER_ROW_START;

    setcolor(m_pWin, HEADER_FG_COLOR, HEADER_BG_COLOR);

    mvwprintw(m_pWin, row, PAGE_PKTS_COL_LIST_START, "%-*s", PAGE_PKTS_COL_LIST_WIDTH, "Packet List");
    mvwhline(m_pWin, row+1, PAGE_PKTS_COL_LIST_START, 0, PAGE_PKTS_COL_LIST_WIDTH);
    mvwprintw(m_pWin, row, PAGE_PKTS_COL_FIELD_START, "%-*s", PAGE_PKTS_COL_FIELD_WIDTH, "Fields");
    mvwhline(m_pWin, row+1, PAGE_PKTS_COL_FIELD_START, 0, PAGE_PKTS_COL_FIELD_WIDTH);
    mvwprintw(m_pWin, row, PAGE_PKTS_COL_VALUE_START, "%-*s", PAGE_PKTS_COL_VALUE_WIDTH, "Values");
    mvwhline(m_pWin, row+1, PAGE_PKTS_COL_VALUE_START, 0, PAGE_PKTS_COL_VALUE_WIDTH);

    row = DATA_ROW_START;

    char itemNo = 'a';

    mvwprintw(m_pWin, row++, PAGE_PKTS_COL_FIELD_START, "%c. %-*s", itemNo++, 
        PAGE_PKTS_COL_FIELD_WIDTH, 
        "Dst MAC");
    mvwprintw(m_pWin, row++, PAGE_PKTS_COL_FIELD_START, "%c. %-*s", itemNo++, 
        PAGE_PKTS_COL_FIELD_WIDTH, 
        "Src MAC");

    mvwprintw(m_pWin, row++, PAGE_PKTS_COL_FIELD_START, "%c. %-*s", itemNo++, 
        PAGE_PKTS_COL_FIELD_WIDTH, 
        "VLAN tagged");
    mvwprintw(m_pWin, row++, PAGE_PKTS_COL_FIELD_START, "%c. %-*s", itemNo++, 
        PAGE_PKTS_COL_FIELD_WIDTH, 
        "VID");
    mvwprintw(m_pWin, row++, PAGE_PKTS_COL_FIELD_START, "%c. %-*s", itemNo++, 
        PAGE_PKTS_COL_FIELD_WIDTH, 
        "PCP");

    mvwprintw(m_pWin, row++, PAGE_PKTS_COL_FIELD_START, "%c. %-*s", itemNo++, 
        PAGE_PKTS_COL_FIELD_WIDTH, 
        "Dst IP");
    mvwprintw(m_pWin, row++, PAGE_PKTS_COL_FIELD_START, "%c. %-*s", itemNo++, 
        PAGE_PKTS_COL_FIELD_WIDTH, 
        "Src IP");

    mvwprintw(m_pWin, row++, PAGE_PKTS_COL_FIELD_START, "%c. %-*s", itemNo++, 
        PAGE_PKTS_COL_FIELD_WIDTH, 
        "Dst UDP Port");
    mvwprintw(m_pWin, row++, PAGE_PKTS_COL_FIELD_START, "%c. %-*s", itemNo++, 
        PAGE_PKTS_COL_FIELD_WIDTH, 
        "Src UDP Port");

    mvwprintw(m_pWin, row++, PAGE_PKTS_COL_FIELD_START, "%c. %-*s", itemNo++, 
        PAGE_PKTS_COL_FIELD_WIDTH, 
        "Pkt len (B)");
    mvwprintw(m_pWin, row++, PAGE_PKTS_COL_FIELD_START, "%c. %-*s", itemNo++, 
        PAGE_PKTS_COL_FIELD_WIDTH, 
        "Period (us)");

    mvwprintw(m_pWin, row++, PAGE_PKTS_COL_FIELD_START, "%c. %-*s", itemNo++, 
        PAGE_PKTS_COL_FIELD_WIDTH, 
        "Name");
}


void PagePkts::DrawData()
{
    char tmpStr[32];

    uint32_t row = DATA_ROW_START;

    uint32_t selectedIdx = GetData().Config.PacketDefs.SelectedIdx();

    for(uint32_t i = 0; i < GetData().Config.PacketDefs.size(); i++)
    {
        setcolor(m_pWin, HEADER_FG_COLOR, HEADER_BG_COLOR);
        mvwprintw(m_pWin, row, COL_S, "%u", i);

        if(i == selectedIdx)
        {
            setcolor(m_pWin, SELECTED_FG_COLOR, SELECTED_BG_COLOR);
        }
        else
        {
            setcolor(m_pWin, NORMAL_FG_COLOR, NORMAL_BG_COLOR);
        }
        
        strcpy(tmpStr, GetData().Config.PacketDefs.at(i).name.c_str());
        
        mvwprintw(m_pWin, row, PAGE_PKTS_COL_LIST_START, "%-*s", PAGE_PKTS_COL_LIST_WIDTH,
                tmpStr);
    
        row++;
    }

    row = DATA_ROW_START;
    
    if(selectedIdx < GetData().Config.PacketDefs.size())
    {
        PktDef &pkt = GetData().Config.PacketDefs.at(selectedIdx);

        setcolor(m_pWin, NORMAL_FG_COLOR, NORMAL_BG_COLOR);

        pkt.def.ethHdr.dstMac.ToString(tmpStr);
        mvwprintw(m_pWin, row++, PAGE_PKTS_COL_VALUE_START, "%-*s", PAGE_PKTS_COL_VALUE_WIDTH, tmpStr);
        pkt.def.ethHdr.srcMac.ToString(tmpStr);
        mvwprintw(m_pWin, row++, PAGE_PKTS_COL_VALUE_START, "%-*s", PAGE_PKTS_COL_VALUE_WIDTH, tmpStr);

        mvwprintw(m_pWin, row++, PAGE_PKTS_COL_VALUE_START, "%-*s", PAGE_PKTS_COL_VALUE_WIDTH, 
            pkt.def.ethHdr.isTagged ? "true": "false");
        mvwprintw(m_pWin, row++, PAGE_PKTS_COL_VALUE_START, "%-*u", PAGE_PKTS_COL_VALUE_WIDTH, 
            pkt.def.ethHdr.vid);
        mvwprintw(m_pWin, row++, PAGE_PKTS_COL_VALUE_START, "%-*u", PAGE_PKTS_COL_VALUE_WIDTH, 
            pkt.def.ethHdr.pcp);
        
        pkt.def.ipHdr.dstAddress.ToString(tmpStr);
        mvwprintw(m_pWin, row++, PAGE_PKTS_COL_VALUE_START, "%-*s", PAGE_PKTS_COL_VALUE_WIDTH, tmpStr);
        pkt.def.ipHdr.srcAddress.ToString(tmpStr);
        mvwprintw(m_pWin, row++, PAGE_PKTS_COL_VALUE_START, "%-*s", PAGE_PKTS_COL_VALUE_WIDTH, tmpStr);


        UDPPortToStr(pkt.def.udpHdr.dstPort, tmpStr);
        mvwprintw(m_pWin, row++, PAGE_PKTS_COL_VALUE_START, "%-*s", PAGE_PKTS_COL_VALUE_WIDTH, tmpStr);
        UDPPortToStr(pkt.def.udpHdr.srcPort, tmpStr);
        mvwprintw(m_pWin, row++, PAGE_PKTS_COL_VALUE_START, "%-*s", PAGE_PKTS_COL_VALUE_WIDTH, tmpStr);

        mvwprintw(m_pWin, row++, PAGE_PKTS_COL_VALUE_START, "%-*u", PAGE_PKTS_COL_VALUE_WIDTH, pkt.def.pktLenB);

        mvwprintw(m_pWin, row++, PAGE_PKTS_COL_VALUE_START, "%-*u", PAGE_PKTS_COL_VALUE_WIDTH, pkt.periodUS);

        mvwprintw(m_pWin, row++, PAGE_PKTS_COL_VALUE_START, "%-*s", PAGE_PKTS_COL_VALUE_WIDTH, pkt.name.c_str());
    }

    setcolor(m_pWin, HEADER_FG_COLOR, HEADER_BG_COLOR);
    mvwprintw(m_pWin, PAGE_INPUT_ROW, PAGE_INPUT_COL, "[N]ew pkt def; [R]ead from file; [S]ave to file");
}

bool PagePkts::OnKeyPress(int ch) 
{
    char tmpStr[32];
    PktDef d;

    uint32_t selectedIdx = GetData().Config.PacketDefs.SelectedIdx();
    if(selectedIdx < GetData().Config.PacketDefs.size())
    {
        setcolor(m_pWin, NORMAL_FG_COLOR, NORMAL_BG_COLOR);
        EraseRow(m_pWin, PAGE_INPUT_ROW);
        switch(ch)
        {
            case 'D':
            GetData().Config.PacketDefs.erase(std::next(GetData().Config.PacketDefs.begin(), selectedIdx));
            return true;
            break;

            case 'a':
                wprintw(m_pWin, "Dst MAC address: ");
                if(STATUS_OK != InputMACAddress(m_pWin, GetData().Config.PacketDefs.at(selectedIdx).def.ethHdr.dstMac))
                {
                    ErrorMsg(m_pWin, "ERROR: invalid MAC address - press key.");
                }
                return true;
                break;
            case 'b':
                wprintw(m_pWin, "Src MAC address: ");
                if(STATUS_OK != InputMACAddress(m_pWin, GetData().Config.PacketDefs.at(selectedIdx).def.ethHdr.srcMac))
                {
                    ErrorMsg(m_pWin, "ERROR: invalid MAC address - press key.");
                }
                return true;
                break;
            case 'c':
                GetData().Config.PacketDefs.at(selectedIdx).def.ethHdr.isTagged = 
                ! GetData().Config.PacketDefs.at(selectedIdx).def.ethHdr.isTagged;
                return true;
                break;
            case 'd':
                wprintw(m_pWin, "Enter VID: ");
                if(STATUS_OK != InputU16(m_pWin, &GetData().Config.PacketDefs.at(selectedIdx).def.ethHdr.vid))
                {
                    ErrorMsg(m_pWin, "ERROR: invalid VID - press key.");
                }
                return true;
                break;
            case 'e':
                wprintw(m_pWin, "Enter PCP: ");
                if(STATUS_OK != InputU8(m_pWin, &GetData().Config.PacketDefs.at(selectedIdx).def.ethHdr.pcp))
                {
                    ErrorMsg(m_pWin, "ERROR: invalid PCP - press key.");
                }
                return true;
                break;
            case 'f':
                wprintw(m_pWin, "Dst IPv4 address: ");
                if(STATUS_OK != InputIPv4Address(m_pWin, GetData().Config.PacketDefs.at(selectedIdx).def.ipHdr.dstAddress))
                {
                    ErrorMsg(m_pWin, "ERROR: invalid IPv4 address - press key.");
                }
                return true;
                break;
            case 'g':
                wprintw(m_pWin, "Src IPv4 address: ");
                if(STATUS_OK != InputIPv4Address(m_pWin, GetData().Config.PacketDefs.at(selectedIdx).def.ipHdr.srcAddress))
                {
                    ErrorMsg(m_pWin, "ERROR: invalid IPv4 address - press key.");
                }
                return true;
                break;
            case 'h':
                wprintw(m_pWin, "Dst UDP port: ");
                if(STATUS_OK != InputU16(m_pWin, &GetData().Config.PacketDefs.at(selectedIdx).def.udpHdr.dstPort))
                {
                    ErrorMsg(m_pWin, "ERROR: invalid UDP port - press key.");
                }
                return true;
                break;
            case 'i':
                wprintw(m_pWin, "Src UDP port: ");
                if(STATUS_OK != InputU16(m_pWin, &GetData().Config.PacketDefs.at(selectedIdx).def.udpHdr.srcPort))
                {
                    ErrorMsg(m_pWin, "ERROR: invalid UDP port - press key.");
                }
                return true;
                break;
            case 'j':
                wprintw(m_pWin, "Pkt len (B): ");
                if(STATUS_OK != InputU32(m_pWin, &GetData().Config.PacketDefs.at(selectedIdx).def.pktLenB))
                {
                    ErrorMsg(m_pWin, "ERROR: invalid pkt len - press key.");
                }
                return true;
                break;
            case 'k':
                wprintw(m_pWin, "Period (us): ");
                if(STATUS_OK != InputU32(m_pWin, &GetData().Config.PacketDefs.at(selectedIdx).periodUS))
                {
                    ErrorMsg(m_pWin, "ERROR: invalid period - press key.");
                }
                return true;
                break;
            case 'l':
                wprintw(m_pWin, "Rename pkt def: ");
                if(STATUS_OK != InputStr(m_pWin, tmpStr, 32))
                {
                    ErrorMsg(m_pWin, "ERROR: invalid name - press key.");
                }
                else
                {
                    GetData().Config.PacketDefs.at(selectedIdx).name = std::string(tmpStr);
                }
                return true;
                break;
            default:
            break;
        };
    }

    switch(ch)
    {
        case KEY_UP:
        GetData().Config.PacketDefs.LineUp();
        return true;
        break;

        case KEY_DOWN:
        GetData().Config.PacketDefs.LineDown();
        return true;
        break;

        case 'N':
        setcolor(m_pWin, NORMAL_FG_COLOR, NORMAL_BG_COLOR);
        EraseRow(m_pWin, PAGE_INPUT_ROW);
        mvwprintw(m_pWin, PAGE_INPUT_ROW, PAGE_INPUT_COL, "New pkt def description: ");
        if(STATUS_OK == InputStr(m_pWin, tmpStr, 32))
        {
            d.name = std::string(tmpStr);
            GetData().Config.PacketDefs.push_back(d);
        }
        else
        {
            ErrorMsg(m_pWin, "Invalid pkt description");
        }
        return true;
        break;

        default:
        break;
    };


    return false;

}