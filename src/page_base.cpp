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

#include "page_base.h"
#include "data.h"
#include <unistd.h>
#include <stdio.h>
#include <stdarg.h>

PageBase::PageBase(WINDOW *pWin, uint32_t rows, uint32_t cols, Data & data, const char * title) : 
    m_pWin(pWin), m_pageRows(rows), m_pageCols(cols), m_data(data), m_title(title)
{
}


void PageBase::ErrorMsg(const char *fmt, ...)
{
    char buf[m_pageCols+1];
    SetThemeColor(THEME_COLOR_ERROR_FG, THEME_COLOR_PRIMARY_BG);
    EraseRow(m_pWin, GetInputRow());

    va_list args;
    va_start(args, fmt);
    vsnprintf(buf, m_pageCols, fmt, args);
    va_end(args);

    wprintw(m_pWin, "%s", buf);
    
    wrefresh(m_pWin);
    sleep(2);
}

void PageBase::NoticeMsg(const char *fmt, ...)
{
    char buf[m_pageCols+1];
    SetThemeColor(THEME_COLOR_NORMAL_FG, THEME_COLOR_PRIMARY_BG);
    EraseRow(m_pWin, GetInputRow());

    va_list args;
    va_start(args, fmt);
    vsnprintf(buf, m_pageCols, fmt, args);
    va_end(args);

    wprintw(m_pWin, "%s", buf);
    
    wrefresh(m_pWin);
    sleep(2);
}

void PageBase::SetThemeColor(ThemeColor fg, ThemeColor bg)
{
    if(has_colors())
    {
        setcolor(m_pWin, 
            GetConfig().GetThemeColor(fg), 
            GetConfig().GetThemeColor(bg));
    }
    else
    {
        switch(fg)
        {
            case THEME_COLOR_MENU_SELECTED_FG:
            case THEME_COLOR_SELECTED_FG:
            wattron(m_pWin, A_STANDOUT);
            break;

            default:
            wattroff(m_pWin, A_STANDOUT);
            break;
        };
    }
}

void PageBase::DrawPacketHexView(PktParser & pkt, uint32_t startRow, uint32_t rowCount, uint32_t dataRowStartOffset)
{
    uint8_t hdrColors[64];
    memset(hdrColors, COLOR_BRIGHT_WHITE, 64);

    uint32_t row = startRow;
    uint32_t lastRow = startRow + rowCount;

    uint32_t hdrOffset = 0;

    if(pkt.ethHdr.isTagged)
    {
        memset(&hdrColors[hdrOffset], COLOR_BRIGHT_CYAN,  ETH_MAX_HDR_LEN_B);
        hdrOffset += ETH_MAX_HDR_LEN_B;
    }
    else
    {
        memset(&hdrColors[hdrOffset], COLOR_BRIGHT_CYAN, ETH_MIN_HDR_LEN_B);
        hdrOffset += ETH_MIN_HDR_LEN_B;
    }

    if(pkt.ipHdr.isValid)
    {
        memset(&hdrColors[hdrOffset], COLOR_BRIGHT_YELLOW, pkt.ipHdr.IHL*4);
        hdrOffset += pkt.ipHdr.IHL*4;
    }
    if(pkt.ipv6Hdr.isValid)
    {
        memset(&hdrColors[hdrOffset], COLOR_BRIGHT_YELLOW, 40);
        hdrOffset += 40;
    }
    
    if(pkt.udpHdr.isValid)
    {
        memset(&hdrColors[hdrOffset], COLOR_BRIGHT_GREEN, 8);
        hdrOffset += 8;
    }

    if(pkt.tcpHdr.isValid)
    {
        memset(&hdrColors[hdrOffset], COLOR_BRIGHT_MAGENTA, pkt.tcpHdr.dataOffset*4);
        hdrOffset += pkt.tcpHdr.dataOffset*4;
    }

    uint8_t *pPtr = pkt.lastPacket;
    
    int col = 0;
    uint32_t copyLen = MIN(pkt.pktLenB, ETH_MAX_PKT_LEN_B);

    //for each row
    for(uint32_t b = dataRowStartOffset * 16; b < ETH_MAX_PKT_LEN_B; b += 16)
    {
        //Print offset
        col = 0;
        wmove(m_pWin, row, col);
        SetThemeColor(THEME_COLOR_HEADER_FG, THEME_COLOR_PRIMARY_BG);
        mvwprintw(m_pWin, row, col, "%4u ", b);

        //Print hex data
        for(uint32_t i = 0; i < 16; i++)
        {
            if(b + i >= copyLen)
            {
                break;
            }

            if(b + i < 64)
            {
                setcolor(m_pWin, hdrColors[b+i], 
                    GetConfig().GetThemeColor(THEME_COLOR_PRIMARY_BG));
            }
            else
            {
                SetThemeColor(THEME_COLOR_NORMAL_FG, THEME_COLOR_PRIMARY_BG);
            }

            wprintw(m_pWin, "%02x ", pPtr[b+i]);

            //Add gap
            if(i == 7)
            {
                wprintw(m_pWin, "  ");
            }
        }

        col=56;
        wmove(m_pWin, row, col);


        setcolor(m_pWin, COLOR_WHITE, 
            GetConfig().GetThemeColor(THEME_COLOR_PRIMARY_BG));

        //Print ascii data
        for(uint32_t i = 0; i < 16; i++)
        {
            if(b + i >= copyLen)
            {
                break;
            }


            char ch = (char)pPtr[b+i];
            if((ch <= 31) || (ch == 127))
            {
                ch = '.';
            }

            waddch(m_pWin, ch);

            //Add gap
            if(i == 7)
            {
                wprintw(m_pWin, "  ");
            }
        }

        row++;

        if(row > lastRow)
        {
            break;
        }
    }
}

void PageBase::DrawPacketDecodeView(PktParser & pkt, uint32_t startRow, uint32_t rowCount)
{
    char tmpStr[32];
    uint32_t col = 0;

    uint32_t row = startRow;
    wmove(m_pWin, row, col);

    setcolor(m_pWin, COLOR_BRIGHT_CYAN, 
        GetConfig().GetThemeColor(THEME_COLOR_PRIMARY_BG));

    pkt.ethHdr.srcMac.ToString(tmpStr);
    wprintw(m_pWin, "%s => ", tmpStr);

    pkt.ethHdr.dstMac.ToString(tmpStr);   
    wprintw(m_pWin, "%s", tmpStr);
    

    row++;
    wmove(m_pWin, row, col);

    EthTypeToStr(pkt.ethHdr.ethType, tmpStr);
    wprintw(m_pWin, "EthType: %s\tVID: %u\tPCP: %u\tDEI: %u", 
        tmpStr, pkt.ethHdr.vid, pkt.ethHdr.pcp, pkt.ethHdr.dei);

    row++;
    wmove(m_pWin, row, col);

    if(pkt.ipHdr.isValid)
    {
        setcolor(m_pWin, COLOR_BRIGHT_YELLOW, 
            GetConfig().GetThemeColor(THEME_COLOR_PRIMARY_BG));
        
        pkt.ipHdr.srcAddress.ToString(tmpStr);
        wprintw(m_pWin, "%s => ", tmpStr);

        pkt.ipHdr.dstAddress.ToString(tmpStr);
        wprintw(m_pWin, "%s", tmpStr);

        if(pkt.ipHdr.dstAddress.IsMulticast())
        {
            wprintw(m_pWin, " %s", IGMPGroupIPToStr(pkt.ipHdr.dstAddress).c_str());
        }

        row++;
        wmove(m_pWin, row, col);

        wprintw(m_pWin, "Len: %hu", pkt.ipHdr.totalLength);
        wprintw(m_pWin, "\tId: %hu", pkt.ipHdr.identification);
        wprintw(m_pWin, "\tFragOff: %hu", pkt.ipHdr.fragmentOffset);
        
        row++;
        wmove(m_pWin, row, col);
        wprintw(m_pWin, "TTL: %hhu", pkt.ipHdr.timeToLive);

        IPProtoToStr(pkt.ipHdr.protocol, tmpStr);
        wprintw(m_pWin, "\tProto: %s", tmpStr);

        row++;
        wmove(m_pWin, row, col);
    }
    else if(pkt.ipv6Hdr.isValid)
    {
        setcolor(m_pWin, COLOR_BRIGHT_YELLOW, 
            GetConfig().GetThemeColor(THEME_COLOR_PRIMARY_BG));

        pkt.ipv6Hdr.srcAddress.ToString(tmpStr);
        wprintw(m_pWin, "Src IP: %s", tmpStr);

        pkt.ipv6Hdr.dstAddress.ToString(tmpStr);
        wprintw(m_pWin, "\tDst IP: %s", tmpStr);

        row++;
        wmove(m_pWin, row, col);

        IPProtoToStr(pkt.ipv6Hdr.protocol, tmpStr);
        wprintw(m_pWin, "Proto: %s", tmpStr);

        row++;
        wmove(m_pWin, row, col);
    }

    if(pkt.udpHdr.isValid)
    {
        setcolor(m_pWin, COLOR_BRIGHT_GREEN, 
            GetConfig().GetThemeColor(THEME_COLOR_PRIMARY_BG));

        UDPPortToStr(pkt.udpHdr.srcPort, tmpStr);
        wprintw(m_pWin, "Src port: %s", tmpStr);
        
        UDPPortToStr(pkt.udpHdr.dstPort, tmpStr);
        wprintw(m_pWin, "\tDst port: %s", tmpStr);
        wprintw(m_pWin, "\tLen: %hu", pkt.udpHdr.length);
        
        row++;
        wmove(m_pWin, row, col);
        
    }
    else if(pkt.tcpHdr.isValid)
    {
        setcolor(m_pWin, COLOR_BRIGHT_MAGENTA, 
            GetConfig().GetThemeColor(THEME_COLOR_PRIMARY_BG));

        TCPPortToStr(pkt.tcpHdr.srcPort, tmpStr);
        wprintw(m_pWin, "Src port: %s", tmpStr);
        
        TCPPortToStr(pkt.tcpHdr.dstPort, tmpStr);
        wprintw(m_pWin, "\tDst port: %s", tmpStr);
        wprintw(m_pWin, "\tDataOff: %hhu", pkt.tcpHdr.dataOffset);
        
        row++;
        wmove(m_pWin, row, col);
    }

    if(pkt.arpHdr.isValid)
    {
        setcolor(m_pWin, COLOR_BRIGHT_RED, 
            GetConfig().GetThemeColor(THEME_COLOR_PRIMARY_BG));
    }
    else if(pkt.igmpHdr.isValid)
    {

    }
}

void PageBase::Resize(uint32_t rows, uint32_t cols)
{
    m_pageRows = rows;
    m_pageCols = cols;
}