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
#include "port.h"

#define PAGE_PKTS_COL_LIST_START (COL_S + COL_S_WIDTH + COL_GAP)

#define PAGE_PKTS_COL_LIST_WIDTH 36

#define PAGE_PKTS_COL_FIELD_START PAGE_PKTS_COL_LIST_START + PAGE_PKTS_COL_LIST_WIDTH + COL_GAP
#define PAGE_PKTS_COL_FIELD_WIDTH 18
#define PAGE_PKTS_COL_VALUE_START PAGE_PKTS_COL_FIELD_START + PAGE_PKTS_COL_FIELD_WIDTH + COL_GAP
#define PAGE_PKTS_COL_VALUE_WIDTH 18

#define PAGE_PKT_INPUT_ROW LINES-1
#define PAGE_PKT_INPUT_COL COL_S

#define DATA_ROW_START 3

PagePkts::PagePkts(WINDOW *pWin, PktDefs *pPkts) : PageBase(pWin, "Pkts")
{
    m_pPkts = pPkts;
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

    uint32_t selectedIdx = m_pPkts->SelectedIdx();

    for(uint32_t i = 0; i < m_pPkts->size(); i++)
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
        
        strcpy(tmpStr, m_pPkts->at(i).name.c_str());
        
        mvwprintw(m_pWin, row, PAGE_PKTS_COL_LIST_START, "%-*s", PAGE_PKTS_COL_LIST_WIDTH,
                tmpStr);
    
        row++;
    }

    row = DATA_ROW_START;
    
    if(selectedIdx < m_pPkts->size())
    {
        PktDef &pkt = m_pPkts->at(selectedIdx);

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
    mvwprintw(m_pWin, LINES-1, COL_S, "[N]ew pkt def; [R]ead from file; [S]ave to file");
}

bool PagePkts::OnKeyPress(int ch) 
{
    char tmpStr[32];
    PktDef d;

    uint32_t selectedIdx = m_pPkts->SelectedIdx();
    if(selectedIdx < m_pPkts->size())
    {
        wdeleteln(m_pWin);
        switch(ch)
        {
            case 'D':
            m_pPkts->erase(std::next(m_pPkts->begin(), selectedIdx));
            return true;
            break;

            case 'a':
                setcolor(m_pWin, NORMAL_FG_COLOR, NORMAL_BG_COLOR);
                mvwprintw(m_pWin, PAGE_PKT_INPUT_ROW, PAGE_PKT_INPUT_COL, "Dst MAC address: ");
                InputMACAddress(m_pWin, m_pPkts->at(selectedIdx).def.ethHdr.dstMac);
                wdeleteln(m_pWin);
                return true;
                break;
            case 'b':
                setcolor(m_pWin, NORMAL_FG_COLOR, NORMAL_BG_COLOR);
                mvwprintw(m_pWin, PAGE_PKT_INPUT_ROW, PAGE_PKT_INPUT_COL, "Src MAC address: ");
                InputMACAddress(m_pWin, m_pPkts->at(selectedIdx).def.ethHdr.srcMac);
                wdeleteln(m_pWin);
                return true;
                break;
            case 'c':
                m_pPkts->at(selectedIdx).def.ethHdr.isTagged = 
                ! m_pPkts->at(selectedIdx).def.ethHdr.isTagged;
                return true;
                break;
            case 'd':
                setcolor(m_pWin, NORMAL_FG_COLOR, NORMAL_BG_COLOR);
                mvwprintw(m_pWin, PAGE_PKT_INPUT_ROW, PAGE_PKT_INPUT_COL, "Enter VID: ");
                InputU16(m_pWin, &m_pPkts->at(selectedIdx).def.ethHdr.vid);
                wdeleteln(m_pWin);
                return true;
                break;
            case 'e':
                setcolor(m_pWin, NORMAL_FG_COLOR, NORMAL_BG_COLOR);
                mvwprintw(m_pWin, PAGE_PKT_INPUT_ROW, PAGE_PKT_INPUT_COL, "Enter PCP: ");
                InputU8(m_pWin, &m_pPkts->at(selectedIdx).def.ethHdr.pcp);
                wdeleteln(m_pWin);
                return true;
                break;
            case 'f':
                setcolor(m_pWin, NORMAL_FG_COLOR, NORMAL_BG_COLOR);
                mvwprintw(m_pWin, PAGE_PKT_INPUT_ROW, PAGE_PKT_INPUT_COL, "Dst IPv4 address: ");
                InputIPv4Address(m_pWin, m_pPkts->at(selectedIdx).def.ipHdr.dstAddress);
                wdeleteln(m_pWin);
                return true;
                break;
            case 'g':
                setcolor(m_pWin, NORMAL_FG_COLOR, NORMAL_BG_COLOR);
                mvwprintw(m_pWin, PAGE_PKT_INPUT_ROW, PAGE_PKT_INPUT_COL, "Src IPv4 address: ");
                InputIPv4Address(m_pWin, m_pPkts->at(selectedIdx).def.ipHdr.srcAddress);
                wdeleteln(m_pWin);
                return true;
                break;
            case 'h':
                setcolor(m_pWin, NORMAL_FG_COLOR, NORMAL_BG_COLOR);
                mvwprintw(m_pWin, PAGE_PKT_INPUT_ROW, PAGE_PKT_INPUT_COL, "Dst UDP port: ");
                InputU16(m_pWin, &m_pPkts->at(selectedIdx).def.udpHdr.dstPort);
                wdeleteln(m_pWin);
                return true;
                break;
            case 'i':
                setcolor(m_pWin, NORMAL_FG_COLOR, NORMAL_BG_COLOR);
                mvwprintw(m_pWin, PAGE_PKT_INPUT_ROW, PAGE_PKT_INPUT_COL, "Src UDP port: ");
                InputU16(m_pWin, &m_pPkts->at(selectedIdx).def.udpHdr.srcPort);
                wdeleteln(m_pWin);
                return true;
                break;
            case 'j':
                setcolor(m_pWin, NORMAL_FG_COLOR, NORMAL_BG_COLOR);
                mvwprintw(m_pWin, PAGE_PKT_INPUT_ROW, PAGE_PKT_INPUT_COL, "Pkt len (B): ");
                InputU32(m_pWin, &m_pPkts->at(selectedIdx).def.pktLenB);
                wdeleteln(m_pWin);
                return true;
                break;
            case 'k':
                setcolor(m_pWin, NORMAL_FG_COLOR, NORMAL_BG_COLOR);
                mvwprintw(m_pWin, PAGE_PKT_INPUT_ROW, PAGE_PKT_INPUT_COL, "Period (us): ");
                InputU32(m_pWin, &m_pPkts->at(selectedIdx).periodUS);
                wdeleteln(m_pWin);
                return true;
                break;
            case 'l':
                setcolor(m_pWin, NORMAL_FG_COLOR, NORMAL_BG_COLOR);
                mvwprintw(m_pWin, PAGE_PKT_INPUT_ROW, PAGE_PKT_INPUT_COL, "Rename pkt def: ");
                if(STATUS_OK == InputStr(m_pWin, tmpStr, 32))
                {
                    m_pPkts->at(selectedIdx).name = std::string(tmpStr);
                }
                wdeleteln(m_pWin);
                return true;
                break;
            default:
            break;
        };
    }

    switch(ch)
    {
        case KEY_UP:
        m_pPkts->LineUp();
        return true;
        break;

        case KEY_DOWN:
        m_pPkts->LineDown();
        return true;
        break;

        case 'N':
        setcolor(m_pWin, NORMAL_FG_COLOR, NORMAL_BG_COLOR);
        wdeleteln(m_pWin);
        mvwprintw(m_pWin, PAGE_PKT_INPUT_ROW, PAGE_PKT_INPUT_COL, "New pkt def description: ");
        if(STATUS_OK == InputStr(m_pWin, tmpStr, 32))
        {
            d.name = std::string(tmpStr);
            m_pPkts->push_back(d);
        }
        wdeleteln(m_pWin);
        return true;
        break;

        case 'R':
        m_pPkts->LoadFromXml();
        return true;
        break;

        case 'S':
        m_pPkts->SaveToXml();
        return true;
        break;

        default:
        break;
    };


    return false;

}