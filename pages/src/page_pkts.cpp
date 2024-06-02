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

#define PAGE_PKTS_COL_LIST_WIDTH 20

#define PAGE_PKTS_COL_FIELD_START PAGE_PKTS_COL_LIST_START + PAGE_PKTS_COL_LIST_WIDTH + COL_GAP
#define PAGE_PKTS_COL_FIELD_WIDTH 18
#define PAGE_PKTS_COL_VALUE_START PAGE_PKTS_COL_FIELD_START + PAGE_PKTS_COL_FIELD_WIDTH + COL_GAP
#define PAGE_PKTS_COL_VALUE_WIDTH 18

#define DATA_ROW_START 3

#define PKT_VIEW_START (DATA_ROW_START)
#define PKT_VIEW_ROWS (GetInputRow()-PKT_VIEW_START-1)

PagePkts::PagePkts(WINDOW *pWin, uint32_t rows, uint32_t cols, Data &data) :
    PageBase(pWin, rows, cols, data, "Pkts")
{
    m_pktView = PacketViewEdit;
    m_hexViewRowStartOffset = 0;
    m_pktDataRows = 0;
}


void PagePkts::DrawHeaders()
{
    int row = HEADER_ROW_START;

    SetThemeColor(THEME_COLOR_HEADER_FG, THEME_COLOR_PRIMARY_BG);

    mvwprintw(m_pWin, row, PAGE_PKTS_COL_LIST_START, "%-*s", PAGE_PKTS_COL_LIST_WIDTH, "Packet List");
    mvwhline(m_pWin, row+1, PAGE_PKTS_COL_LIST_START, 0, PAGE_PKTS_COL_LIST_WIDTH);

    if(m_pktView == PacketViewEdit)
    {
        mvwprintw(m_pWin, row, PAGE_PKTS_COL_FIELD_START, "%-*s", PAGE_PKTS_COL_FIELD_WIDTH, "Fields");
        mvwhline(m_pWin, row+1, PAGE_PKTS_COL_FIELD_START, 0, PAGE_PKTS_COL_FIELD_WIDTH);
        mvwprintw(m_pWin, row, PAGE_PKTS_COL_VALUE_START, "%-*s", PAGE_PKTS_COL_VALUE_WIDTH, "Values");
        mvwhline(m_pWin, row+1, PAGE_PKTS_COL_VALUE_START, 0, PAGE_PKTS_COL_VALUE_WIDTH);

        row = DATA_ROW_START;

        char itemNo = 'a';

        mvwprintw(m_pWin, row++, PAGE_PKTS_COL_FIELD_START, "%c. %-*s", itemNo++,
            PAGE_PKTS_COL_FIELD_WIDTH,
            "Name");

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
            "Payload len (B)");

        mvwprintw(m_pWin, row++, PAGE_PKTS_COL_FIELD_START, "%c. %-*s", itemNo++,
            PAGE_PKTS_COL_FIELD_WIDTH,
            "Period (us)");

        mvwprintw(m_pWin, row++, PAGE_PKTS_COL_FIELD_START, "%c. %-*s", itemNo++,
            PAGE_PKTS_COL_FIELD_WIDTH,
            "No threads");

        mvwprintw(m_pWin, row++, PAGE_PKTS_COL_FIELD_START, "%c. %-*s", itemNo++,
            PAGE_PKTS_COL_FIELD_WIDTH,
            "R tagged");
    }
    else if(m_pktView == PacketViewHex)
    {

        mvwprintw(m_pWin, row, PAGE_PKTS_COL_FIELD_START, "%-*s",  m_pageCols-PAGE_PKTS_COL_LIST_WIDTH-COL_GAP, "Hex View");
        mvwhline(m_pWin, row+1, PAGE_PKTS_COL_FIELD_START, 0, m_pageCols-PAGE_PKTS_COL_LIST_WIDTH-COL_GAP);
    }
}


void PagePkts::DrawData()
{
    uint32_t row = DATA_ROW_START;

    uint32_t selectedIdx = GetConfig().PacketDefs.SelectedIdx();

    for(uint32_t i = 0; i < GetConfig().PacketDefs.size(); i++)
    {
        SetThemeColor(THEME_COLOR_HEADER_FG, THEME_COLOR_PRIMARY_BG);
        mvwprintw(m_pWin, row, COL_S, "%u", i);

        if(i == selectedIdx)
        {
            SetThemeColor(THEME_COLOR_SELECTED_FG, THEME_COLOR_SELECTED_BG);
        }
        else
        {
            SetThemeColor(THEME_COLOR_NORMAL_FG, THEME_COLOR_PRIMARY_BG);
        }

        mvwprintw(m_pWin, row, PAGE_PKTS_COL_LIST_START, "%-*s", PAGE_PKTS_COL_LIST_WIDTH,
                GetConfig().PacketDefs.at(i).name.c_str());

        row++;
    }

    row = DATA_ROW_START;


    if(selectedIdx < GetConfig().PacketDefs.size())
    {
        PktDef &pkt = GetConfig().PacketDefs.at(selectedIdx);



        if(m_pktView == PacketViewEdit)
        {
            SetThemeColor(THEME_COLOR_NORMAL_FG, THEME_COLOR_PRIMARY_BG);

            mvwprintw(m_pWin, row++, PAGE_PKTS_COL_VALUE_START, "%-*s", PAGE_PKTS_COL_VALUE_WIDTH, pkt.name.c_str());

            mvwprintw(m_pWin, row++, PAGE_PKTS_COL_VALUE_START, "%-*s",
                PAGE_PKTS_COL_VALUE_WIDTH, pkt.def.ethHdr.dstMac.ToString().c_str());
            mvwprintw(m_pWin, row++, PAGE_PKTS_COL_VALUE_START, "%-*s",
                PAGE_PKTS_COL_VALUE_WIDTH, pkt.def.ethHdr.srcMac.ToString().c_str());

            mvwprintw(m_pWin, row++, PAGE_PKTS_COL_VALUE_START, "%-*s", PAGE_PKTS_COL_VALUE_WIDTH,
                pkt.def.ethHdr.isCTagged ? "true": "false");
            mvwprintw(m_pWin, row++, PAGE_PKTS_COL_VALUE_START, "%-*u", PAGE_PKTS_COL_VALUE_WIDTH,
                pkt.def.ethHdr.vid);
            mvwprintw(m_pWin, row++, PAGE_PKTS_COL_VALUE_START, "%-*u", PAGE_PKTS_COL_VALUE_WIDTH,
                pkt.def.ethHdr.pcp);

            mvwprintw(m_pWin, row++, PAGE_PKTS_COL_VALUE_START, "%-*s",
                PAGE_PKTS_COL_VALUE_WIDTH, pkt.def.ipHdr.dstAddress.ToString().c_str());
            mvwprintw(m_pWin, row++, PAGE_PKTS_COL_VALUE_START, "%-*s",
                PAGE_PKTS_COL_VALUE_WIDTH, pkt.def.ipHdr.srcAddress.ToString().c_str());

            mvwprintw(m_pWin, row++, PAGE_PKTS_COL_VALUE_START, "%-*s", PAGE_PKTS_COL_VALUE_WIDTH,
                UDPPortToStr(pkt.def.udpHdr.dstPort).c_str());

            mvwprintw(m_pWin, row++, PAGE_PKTS_COL_VALUE_START, "%-*s", PAGE_PKTS_COL_VALUE_WIDTH,
                UDPPortToStr(pkt.def.udpHdr.srcPort).c_str());

            mvwprintw(m_pWin, row++, PAGE_PKTS_COL_VALUE_START, "%-*u", PAGE_PKTS_COL_VALUE_WIDTH, pkt.def.pktLenB);

            mvwprintw(m_pWin, row++, PAGE_PKTS_COL_VALUE_START, "%-*u", PAGE_PKTS_COL_VALUE_WIDTH, pkt.def.payloadLen);

            mvwprintw(m_pWin, row++, PAGE_PKTS_COL_VALUE_START, "%-*u", PAGE_PKTS_COL_VALUE_WIDTH, pkt.periodUS);

            mvwprintw(m_pWin, row++, PAGE_PKTS_COL_VALUE_START, "%-*u", PAGE_PKTS_COL_VALUE_WIDTH, pkt.noThreads);

            mvwprintw(m_pWin, row++, PAGE_PKTS_COL_VALUE_START, "%-*s", PAGE_PKTS_COL_VALUE_WIDTH,
                pkt.def.ethHdr.isRTagged ? "true": "false");

            SetThemeColor(THEME_COLOR_HEADER_FG, THEME_COLOR_PRIMARY_BG);
            mvwprintw(m_pWin, GetInputRow(), PAGE_INPUT_COL, "[TAB] preview/edit; [N]ew pkt def; [C]opy pkt def; [S]ave config");
        }
        else if(m_pktView == PacketViewHex)
        {
            m_pktDataRows = pkt.def.pktLenB/16;
            pkt.def.payloadLen = pkt.def.pktLenB - 18 - 20 - 8;

            static uint32_t seqNo = 0;
            uint8_t payload[ETH_MAX_PKT_LEN_B];
            UNPACK_U32_ARR(payload, 0, seqNo);

            for(uint32_t i=4; i< pkt.def.payloadLen; i++)
            {
                payload[i] = (uint8_t)(seqNo+i)%255;
            }
            pkt.def.Build(pkt.def.lastPacket, payload,  pkt.def.payloadLen);

            DrawPacketHexView(pkt.def, PKT_VIEW_START, PAGE_PKTS_COL_FIELD_START,
                PKT_VIEW_ROWS,
                m_pageCols - PAGE_PKTS_COL_FIELD_START,
                m_hexViewRowStartOffset, false);
            SetThemeColor(THEME_COLOR_HEADER_FG, THEME_COLOR_PRIMARY_BG);
            mvwprintw(m_pWin, GetInputRow(), PAGE_INPUT_COL, "[TAB] preview/edit; Ctrl+up/down to scroll");
        }
    }


}

bool PagePkts::OnKeyPress(int ch)
{
    char tmpStr[32];
    PktDef d;

    uint32_t selectedIdx = GetConfig().PacketDefs.SelectedIdx();
    if(selectedIdx < GetConfig().PacketDefs.size())
    {
        PktParser *pDef = &GetConfig().PacketDefs.at(selectedIdx).def;

        SetThemeColor(THEME_COLOR_NORMAL_FG, THEME_COLOR_PRIMARY_BG);

        switch(ch)
        {
            case '\t':
            if(m_pktView==PacketViewHex)
            {
                m_pktView = PacketViewEdit;
            }
            else if(m_pktView == PacketViewEdit)
            {
                m_pktView = PacketViewHex;
            }
            else
            {
                m_pktView = PacketViewEdit;
            }
            return true;
            break;

            case 'C':
            SetThemeColor(THEME_COLOR_NORMAL_FG, THEME_COLOR_PRIMARY_BG);
            if(STATUS_OK == InputStr("Copied pkt def description: ", tmpStr, 32))
            {
                d = GetConfig().PacketDefs.at(selectedIdx);
                d.name = std::string(tmpStr);
                GetConfig().PacketDefs.push_back(d);
            }
            else
            {
                ErrorMsg("ERROR: invalid pkt description");
            }
            return true;
            break;

            case 'D':
            GetConfig().PacketDefs.erase(std::next(GetConfig().PacketDefs.begin(), selectedIdx));
            return true;
            break;

            case 'a':
                if(STATUS_OK != InputStr("Rename pkt def: ", tmpStr, 32))
                {
                    ErrorMsg("ERROR: invalid name.");
                }
                else
                {
                    GetConfig().PacketDefs.at(selectedIdx).name = std::string(tmpStr);
                }
                return true;
                break;

            case 'b':
                if(STATUS_OK != InputMACAddress("Dst MAC address: ", pDef->ethHdr.dstMac))
                {
                    ErrorMsg("ERROR: invalid MAC address.");
                }
                return true;
                break;

            case 'c':
                if(STATUS_OK != InputMACAddress("Src MAC address: ", pDef->ethHdr.srcMac))
                {
                    ErrorMsg("ERROR: invalid MAC address.");
                }
                return true;
                break;

            case 'd':
                pDef->ethHdr.isCTagged =
                ! pDef->ethHdr.isCTagged;
                return true;
                break;

            case 'e':
                if(STATUS_OK != InputU16("Enter VID: ", &pDef->ethHdr.vid, 0, 4096))
                {
                    ErrorMsg("ERROR: invalid VID.");
                }
                return true;
                break;

            case 'f':
                if(STATUS_OK != InputU8("Enter PCP: ", &pDef->ethHdr.pcp, 0, 7))
                {
                    ErrorMsg("ERROR: invalid PCP.");
                }
                return true;
                break;

            case 'g':
                if(STATUS_OK != InputIPv4Address("Dst IPv4 address: ", pDef->ipHdr.dstAddress))
                {
                    ErrorMsg("ERROR: invalid IPv4 address.");
                }
                else
                {
                    if(pDef->ipHdr.dstAddress.IsMulticast())
                    {
                        pDef->ethHdr.dstMac = pDef->ipHdr.dstAddress.ToMulticastMac();
                    }
                }
                return true;
                break;

            case 'h':
                if(STATUS_OK != InputIPv4Address("Src IPv4 address: ", pDef->ipHdr.srcAddress))
                {
                    ErrorMsg("ERROR: invalid IPv4 address.");
                }
                return true;
                break;
            case 'i':
                if(STATUS_OK != InputU16("Dst UDP port: ", &pDef->udpHdr.dstPort, 0, UINT16_MAX))
                {
                    ErrorMsg("ERROR: invalid UDP port.");
                }
                return true;
                break;
            case 'j':
                if(STATUS_OK != InputU16("Src UDP port: ", &pDef->udpHdr.srcPort, 0, UINT16_MAX))
                {
                    ErrorMsg("ERROR: invalid UDP port.");
                }
                return true;
                break;

            case 'k':
                sprintf(tmpStr, "Pkt len (B) [%u-%u]: ",
                    pDef->GetPktMinLen(), pDef->GetPktMaxLen());
                if(STATUS_OK != InputU32(tmpStr, &pDef->pktLenB, pDef->GetPktMinLen(), pDef->GetPktMaxLen()))
                {
                    ErrorMsg("ERROR: invalid pkt len.");
                }
                else
                {
                    pDef->PktLenToPayloadLen();
                }
                return true;
                break;

            case 'l':
                sprintf(tmpStr, "Payload len (B) [%u-%u]: ", pDef->GetPayloadMinLen(), pDef->GetPayloadMaxLen());
                if(STATUS_OK != InputU32(tmpStr, &pDef->payloadLen,
                    pDef->GetPayloadMinLen(), pDef->GetPayloadMaxLen()))
                {
                    ErrorMsg("ERROR: invalid pkt len.");
                }
                else
                {
                    pDef->PayloadLenToPktLen();
                }
                return true;
                break;

            case 'm':
                if(STATUS_OK != InputU32("Period (us): ", &GetConfig().PacketDefs.at(selectedIdx).periodUS, 0, 10000000u))
                {
                    ErrorMsg("ERROR: invalid period.");
                }
                return true;
                break;

            case 'n':
                if(STATUS_OK != InputU32("No threads [1-10]: ", &GetConfig().PacketDefs.at(selectedIdx).noThreads, 1, 10))
                {
                    ErrorMsg("ERROR: invalid no of threads.");
                }
                return true;
                break;

            case 'o':
                pDef->ethHdr.isRTagged =
                ! pDef->ethHdr.isRTagged;
                return true;
                break;

            case KEY_CTRL_UP:
            case KEY_CTRL_UP_2:
                CtrlUp();
                return true;
                break;

            case KEY_CTRL_DN:
            case KEY_CTRL_DN_2:
                CtrlDown();
                return true;
                break;

            case KEY_CTRL_HOME:
            case KEY_CTRL_HOME_2:
                CtrlHome();
                return true;
                break;

            case KEY_CTRL_END:
            case KEY_CTRL_END_2:
                CtrlEnd();
                return true;
                break;

            case KEY_CTRL_PGUP:
            case KEY_CTRL_PGUP_2:
                CtrlPageUp();
                return true;
                break;

            case KEY_CTRL_PGDN:
            case KEY_CTRL_PGDN_2:
                CtrlPageDown();
                return true;
                break;

            default:
            break;
        };
    }

    switch(ch)
    {
        case KEY_UP:
        GetConfig().PacketDefs.LineUp();
        return true;
        break;

        case KEY_DOWN:
        GetConfig().PacketDefs.LineDown();
        return true;
        break;

        case 'N':
        SetThemeColor(THEME_COLOR_NORMAL_FG, THEME_COLOR_PRIMARY_BG);
        if(STATUS_OK == InputStr("New pkt def description: ", tmpStr, 32))
        {
            d.name = std::string(tmpStr);
            GetConfig().PacketDefs.push_back(d);
        }
        else
        {
            ErrorMsg("ERROR: invalid pkt description");
        }
        return true;
        break;

        default:
        break;
    };


    return false;

}



void PagePkts::CtrlUp()
{
    if(m_hexViewRowStartOffset > 0)
    {
        m_hexViewRowStartOffset--;
    }
}

void PagePkts::CtrlDown()
{
    if(m_hexViewRowStartOffset+PKT_VIEW_ROWS < m_pktDataRows)
    {
        m_hexViewRowStartOffset++;
    }
}

void PagePkts::CtrlPageUp()
{
    if(m_hexViewRowStartOffset > PKT_VIEW_ROWS)
    {
        m_hexViewRowStartOffset -= PKT_VIEW_ROWS;
    }
    else
    {
        m_hexViewRowStartOffset = 0;
    }
}

void PagePkts::CtrlPageDown()
{
    if(m_hexViewRowStartOffset + PKT_VIEW_ROWS < m_pktDataRows)
    {
        m_hexViewRowStartOffset += PKT_VIEW_ROWS;
    }
}

void PagePkts::CtrlHome()
{
    m_hexViewRowStartOffset = 0;
}

void PagePkts::CtrlEnd()
{
    if(m_pktDataRows >= PKT_VIEW_ROWS)
    {
        m_hexViewRowStartOffset = m_pktDataRows - PKT_VIEW_ROWS;
    }
    else
    {
        m_hexViewRowStartOffset = 0;
    }
}
