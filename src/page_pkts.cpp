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

#define PAGE_PKTS_COL_LIST_START COL_0

#define PAGE_PKTS_COL_LIST_WIDTH 36

#define PAGE_PKTS_COL_FIELD_START PAGE_PKTS_COL_LIST_START + PAGE_PKTS_COL_LIST_WIDTH + COL_GAP
#define PAGE_PKTS_COL_FIELD_WIDTH 18
#define PAGE_PKTS_COL_VALUE_START PAGE_PKTS_COL_FIELD_START + PAGE_PKTS_COL_FIELD_WIDTH + COL_GAP
#define PAGE_PKTS_COL_VALUE_WIDTH 18

#define PAGE_PKT_LIST_MAX_ITEMS 15
#define PAGE_PKT_INPUT_ROW LINES-1
#define PAGE_PKT_INPUT_COL COL_S

PagePkts::PagePkts(WINDOW *pWin, PktDefs *pPkts) : PageBase(pWin, "Pkt Defs", PAGE_PKT_LIST_MAX_ITEMS)
{
    m_pPkts = pPkts;
}


void PagePkts::DrawHeaders()
{
    int row = HEADER_ROW_START;

    setcolor(m_pWin, COLOR_CYAN, COLOR_BLACK);

    mvwprintw(m_pWin, row, PAGE_PKTS_COL_LIST_START, "%-*s", PAGE_PKTS_COL_LIST_WIDTH, "Packet List");
    mvwhline(m_pWin, row+1, PAGE_PKTS_COL_LIST_START, '-', PAGE_PKTS_COL_LIST_WIDTH);
    mvwprintw(m_pWin, row, PAGE_PKTS_COL_FIELD_START, "%-*s", PAGE_PKTS_COL_FIELD_WIDTH, "Fields");
    mvwhline(m_pWin, row+1, PAGE_PKTS_COL_FIELD_START, '-', PAGE_PKTS_COL_FIELD_WIDTH);
    mvwprintw(m_pWin, row, PAGE_PKTS_COL_VALUE_START, "%-*s", PAGE_PKTS_COL_VALUE_WIDTH, "Values");
    mvwhline(m_pWin, row+1, PAGE_PKTS_COL_VALUE_START, '-', PAGE_PKTS_COL_VALUE_WIDTH);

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


void PagePkts::DrawData(uint32_t startDataIdx)
{
    char tmpStr[32];

    uint32_t i = startDataIdx;
    for(uint32_t row = DATA_ROW_START; row < (uint32_t)LINES-1; row++, i++)
    {
        if(i < PAGE_PKT_LIST_MAX_ITEMS)
        {
            setcolor(m_pWin, COLOR_CYAN, COLOR_BLACK);
            mvwprintw(m_pWin, row, COL_S, "%u", i);

            if(i == startDataIdx)
            {
                setcolor(m_pWin, COLOR_BLACK, COLOR_BRIGHT_WHITE);
            }
            else
            {
                setcolor(m_pWin, COLOR_WHITE, COLOR_BLACK);
            }
            
            if(i < m_pPkts->size())
            {
                strcpy(tmpStr, m_pPkts->at(i).name.c_str());
            }
            else
            {
                strcpy(tmpStr, "                 ");
            }
            mvwprintw(m_pWin, row, PAGE_PKTS_COL_LIST_START, "%-*s", PAGE_PKTS_COL_LIST_WIDTH,
                    tmpStr);
        }
        else
        {
            setcolor(m_pWin, COLOR_BRIGHT_WHITE, COLOR_BLACK);
            strcpy(tmpStr, "                 ");
            
            mvwprintw(m_pWin, row, COL_S, "%-*s", PAGE_PKTS_COL_LIST_WIDTH+PAGE_PKTS_COL_LIST_START,
                    tmpStr);
        }
    }

    uint32_t row = DATA_ROW_START;
    
    if(startDataIdx < m_pPkts->size())
    {
        m_selectedPktIdx = startDataIdx;

        PktDef &pkt = m_pPkts->at(m_selectedPktIdx);

        setcolor(m_pWin, COLOR_BRIGHT_WHITE, COLOR_BLACK);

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
    else
    {
        //Indicates invalid
        m_selectedPktIdx = m_pPkts->size();
    }
    
    
}

bool PagePkts::OnKeyPress(int ch) 
{
    char tmpStr[32];
    PktDef d;

    if(m_selectedPktIdx < m_pPkts->size())
    {
        switch(ch)
        {
            case 'A':
                setcolor(m_pWin, COLOR_BRIGHT_MAGENTA, COLOR_BLACK);
                mvwprintw(m_pWin, PAGE_PKT_INPUT_ROW, PAGE_PKT_INPUT_COL, "New destination MAC address: ");
                InputMACAddress(m_pWin, m_pPkts->at(m_selectedPktIdx).def.ethHdr.dstMac);
                wdeleteln(m_pWin);
                return true;
                break;
            case 'B':
                setcolor(m_pWin, COLOR_BRIGHT_MAGENTA, COLOR_BLACK);
                mvwprintw(m_pWin, PAGE_PKT_INPUT_ROW, PAGE_PKT_INPUT_COL, "New source MAC address: ");
                InputMACAddress(m_pWin, m_pPkts->at(m_selectedPktIdx).def.ethHdr.srcMac);
                wdeleteln(m_pWin);
                return true;
                break;
            case 'C':
                m_pPkts->at(m_selectedPktIdx).def.ethHdr.isTagged = 
                ! m_pPkts->at(m_selectedPktIdx).def.ethHdr.isTagged;
                return true;
                break;
            case 'D':
                setcolor(m_pWin, COLOR_BRIGHT_MAGENTA, COLOR_BLACK);
                mvwprintw(m_pWin, PAGE_PKT_INPUT_ROW, PAGE_PKT_INPUT_COL, "Enter VID: ");
                InputU16(m_pWin, &m_pPkts->at(m_selectedPktIdx).def.ethHdr.vid);
                wdeleteln(m_pWin);
                return true;
                break;
            case 'E':
                setcolor(m_pWin, COLOR_BRIGHT_MAGENTA, COLOR_BLACK);
                mvwprintw(m_pWin, PAGE_PKT_INPUT_ROW, PAGE_PKT_INPUT_COL, "Enter PCP: ");
                InputU8(m_pWin, &m_pPkts->at(m_selectedPktIdx).def.ethHdr.pcp);
                wdeleteln(m_pWin);
                return true;
                break;
            case 'F':
                setcolor(m_pWin, COLOR_BRIGHT_MAGENTA, COLOR_BLACK);
                mvwprintw(m_pWin, PAGE_PKT_INPUT_ROW, PAGE_PKT_INPUT_COL, "New destination IPv4 address: ");
                InputIPv4Address(m_pWin, m_pPkts->at(m_selectedPktIdx).def.ipHdr.dstAddress);
                wdeleteln(m_pWin);
                return true;
                break;
            case 'G':
                setcolor(m_pWin, COLOR_BRIGHT_MAGENTA, COLOR_BLACK);
                mvwprintw(m_pWin, PAGE_PKT_INPUT_ROW, PAGE_PKT_INPUT_COL, "New source IPv4 address: ");
                InputIPv4Address(m_pWin, m_pPkts->at(m_selectedPktIdx).def.ipHdr.srcAddress);
                wdeleteln(m_pWin);
                return true;
                break;
            case 'H':
                setcolor(m_pWin, COLOR_BRIGHT_MAGENTA, COLOR_BLACK);
                mvwprintw(m_pWin, PAGE_PKT_INPUT_ROW, PAGE_PKT_INPUT_COL, "Dst UDP port: ");
                InputU16(m_pWin, &m_pPkts->at(m_selectedPktIdx).def.udpHdr.dstPort);
                wdeleteln(m_pWin);
                return true;
                break;
            case 'I':
                setcolor(m_pWin, COLOR_BRIGHT_MAGENTA, COLOR_BLACK);
                mvwprintw(m_pWin, PAGE_PKT_INPUT_ROW, PAGE_PKT_INPUT_COL, "Src UDP port: ");
                InputU16(m_pWin, &m_pPkts->at(m_selectedPktIdx).def.udpHdr.srcPort);
                wdeleteln(m_pWin);
                return true;
                break;
            case 'J':
                setcolor(m_pWin, COLOR_BRIGHT_MAGENTA, COLOR_BLACK);
                mvwprintw(m_pWin, PAGE_PKT_INPUT_ROW, PAGE_PKT_INPUT_COL, "Pkt len (B): ");
                InputU32(m_pWin, &m_pPkts->at(m_selectedPktIdx).def.pktLenB);
                wdeleteln(m_pWin);
                return true;
                break;
            case 'K':
                setcolor(m_pWin, COLOR_BRIGHT_MAGENTA, COLOR_BLACK);
                mvwprintw(m_pWin, PAGE_PKT_INPUT_ROW, PAGE_PKT_INPUT_COL, "Period (us): ");
                InputU32(m_pWin, &m_pPkts->at(m_selectedPktIdx).periodUS);
                wdeleteln(m_pWin);
                return true;
                break;
            case 'L':
                setcolor(m_pWin, COLOR_BRIGHT_MAGENTA, COLOR_BLACK);
                mvwprintw(m_pWin, PAGE_PKT_INPUT_ROW, PAGE_PKT_INPUT_COL, "Rename pkt def description: ");
                if(STATUS_OK == InputStr(m_pWin, tmpStr))
                {
                    m_pPkts->at(m_selectedPktIdx).name = std::string(tmpStr);
                }
                wdeleteln(m_pWin);
                return true;
                break;
            default:
            break;
        };
    }
    else if(ch == 'N')
    {
        setcolor(m_pWin, COLOR_BRIGHT_MAGENTA, COLOR_BLACK);
        mvwprintw(m_pWin, PAGE_PKT_INPUT_ROW, PAGE_PKT_INPUT_COL, "New pkt def description: ");
        if(STATUS_OK == InputStr(m_pWin, tmpStr))
        {
            d.name = std::string(tmpStr);
            m_pPkts->push_back(d);
        }
        wdeleteln(m_pWin);
        return true;
    }

    //DrawPage(0);

    return false;

}