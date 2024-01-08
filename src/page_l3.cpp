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
#include "page_l3.h"
#include "data.h"


#define COL_IDX_ID 0
#define COL_IDX_IP 1
#define COL_IDX_PROTO 2
#define COL_IDX_PORT 3
#define COL_IDX_PKTS 4
#define COL_IDX_BYTES 5
#define COL_IDX_BW 6
#define COL_IDX_PEAK_BW 7


#define COL_WIDTH_ID 2
#define COL_WIDTH_IP (IPV6_MAX_STR_LEN-1)
#define COL_WIDTH_PROTO 4
#define COL_WIDTH_PORT 6
#define COL_WIDTH_PKTS 7
#define COL_WIDTH_BYTES 10
#define COL_WIDTH_BW 8
#define COL_WIDTH_PEAK_BW 8


static const std::string g_colWireHeaders1[] =
{
    "",
    "Dst IP",
    "",
    "DPort",
    "Packets",
    "Wire",
    "BW",
    "Peak BW"
};

static const std::string g_colDataHeaders1[] =
{
    "",
    "Dst IP",
    "",
    "DPort",
    "Packets",
    "Data",
    "BW",
    "Peak BW"
};


static const std::string  g_colHeaders2[] =
{
    "Id",
    "Src IP",
    "Proto",
    "SPort",
    "no.",
    "Bytes",
    "bps",
    "bps"
};

static const uint32_t g_colWidths[] =
{
    COL_WIDTH_ID,
    COL_WIDTH_IP,
    COL_WIDTH_PROTO,
    COL_WIDTH_PORT,
    COL_WIDTH_PKTS,
    COL_WIDTH_BYTES ,
    COL_WIDTH_BW,
    COL_WIDTH_PEAK_BW
};

static const Align g_colAlign[] =
{
    AlignRight,
    AlignLeft,
    AlignLeft,
    AlignRight,
    AlignRight,
    AlignRight,
    AlignRight,
    AlignRight
};

PageL3::PageL3(WINDOW *pWin, Data &data) : PageBase(pWin, data, "L3"), TableDef(data.Config, LINES-5, COLS)
{
}


uint32_t PageL3::GetColumnWidth(uint32_t colIdx)
{
    return g_colWidths[colIdx];
}

Align PageL3::GetColumnAlignment(uint32_t colIdx)
{
    return g_colAlign[colIdx];
}

std::string PageL3::GetColumnHeader1(uint32_t colIdx)
{
    if(GetData().IsWireStats())
    {
        return g_colWireHeaders1[colIdx];
    }
    else
    {
        return g_colDataHeaders1[colIdx];
    }
}

void PageL3::DrawHeaders()
{
    GetData().Streams.LockList();
    TableDef::DrawHeaders(m_pWin);
    GetData().Streams.UnlockList();
}

std::string PageL3::GetColumnHeader2(uint32_t colIdx)
{
    return g_colHeaders2[colIdx];
}

uint32_t PageL3::GetColumnCount(void)
{
    return 8;
}

uint32_t PageL3::GetRowCount(void)
{
    return STREAM_MAX_COUNT;
}

uint32_t PageL3::GetHeaderCount(void)
{
    return 2;
}


uint32_t PageL3::GetRowsPerEntry(void)
{
    return 2;
}



std::string PageL3::GetCellStringData(uint32_t entryIdx, uint32_t line, uint32_t col)
{
    std::string str = "";
    char tmpStr[32];
    
    struct StreamItem *pItem = GetData().Streams.GetItem(entryIdx);

    if(pItem == NULL)
    {
        str = "";
    }
    else if(pItem->IsInUse())
    {
        PktParser pkt = pItem->ParsedPkt();

        if(pkt.ipHdr.isValid)
        {
            if(line == 0)
            {
                switch(col)
                {
                    case COL_IDX_ID:
                    str = std::to_string(entryIdx);
                    break;
                    case COL_IDX_IP:
                    pkt.ipHdr.dstAddress.ToString(tmpStr);
                    str = std::string(tmpStr);
                    break;
                    case COL_IDX_PROTO:
                    IPProtoToStr(pkt.ipHdr.protocol, tmpStr);
                    str = std::string(tmpStr);
                    break;
                    case COL_IDX_PORT:
                    if(pkt.udpHdr.isValid)
                    {
                        if(GetData().IsPortNamesEnabled())
                        {
                            UDPPortToStr(pkt.udpHdr.dstPort, tmpStr);
                            str = std::string(tmpStr);
                        }
                        else
                        {
                            str = std::to_string(pkt.udpHdr.dstPort);
                        }
                    }
                    else if(pkt.tcpHdr.isValid)
                    {
                        if(GetData().IsPortNamesEnabled())
                        {
                            UDPPortToStr(pkt.tcpHdr.dstPort, tmpStr);
                            str = std::string(tmpStr);
                        }
                        else
                        {
                            str = std::to_string(pkt.tcpHdr.dstPort);
                        }
                    }
                    else
                    {
                        str ="not UDP";
                    }
                    break;
                    case COL_IDX_PKTS:
                    str = std::to_string(pItem->TotalPkts());
                    break;
                    case COL_IDX_BYTES:
                    if(GetData().IsWireStats())
                    {
                        Base10ToSIStr(pItem->TotalWireBytes(), tmpStr);
                        str = std::string(tmpStr);
                    }
                    else
                    {
                        Base10ToSIStr(pItem->TotalDataBytes(), tmpStr);
                        str = std::string(tmpStr);
                    }
                    break;
                    case COL_IDX_BW:
                    if(GetData().IsWireStats())
                    {
                        Base10ToSIStr(pItem->WireBandwidth(), tmpStr);
                        str = std::string(tmpStr);
                    }
                    else
                    {
                        Base10ToSIStr(pItem->DataBandwidth(), tmpStr);
                        str = std::string(tmpStr);
                    }
                    break;
                    case COL_IDX_PEAK_BW:
                    if(GetData().IsWireStats())
                    {
                        Base10ToSIStr(pItem->PeakWireBandwidth(), tmpStr);
                        str = std::string(tmpStr);
                    }
                    else
                    {
                        Base10ToSIStr(pItem->PeakDataBandwidth(), tmpStr);
                        str = std::string(tmpStr);
                    }
                    break;
                    
                    default:
                    break;
                }
            }
            else
            {
                switch(col)
                {
                    case COL_IDX_IP:
                    pkt.ipHdr.srcAddress.ToString(tmpStr);
                    str = std::string(tmpStr);
                    break;
                    case COL_IDX_PORT:
                    if(pkt.udpHdr.isValid)
                    {
                        if(GetData().IsPortNamesEnabled())
                        {
                            UDPPortToStr(pkt.udpHdr.srcPort, tmpStr);
                            str = std::string(tmpStr);
                        }
                        else
                        {
                            str = std::to_string(pkt.udpHdr.srcPort);
                        }
                    }
                    else if(pkt.tcpHdr.isValid)
                    {
                        if(GetData().IsPortNamesEnabled())
                        {
                            UDPPortToStr(pkt.tcpHdr.srcPort, tmpStr);
                            str = std::string(tmpStr);
                        }
                        else
                        {
                            str = std::to_string(pkt.tcpHdr.srcPort);
                        }
                    }
                    else
                    {
                        str ="or TCP";
                    }
                    default:
                    break;
                };
            }
        }
        else if(line == 0)
        {
            switch(col)
            {
                case COL_IDX_IP:
                str = "(not layer 3)";
                break;
                case COL_IDX_ID:
                str = std::to_string(entryIdx);
                break;
                default:
                break;
            };
        }
    }
    else if(line == 0)
    {
        switch(col)
        {
            case COL_IDX_IP:
            str = "(slot empty)";
            break;
            case COL_IDX_ID:
            str = std::to_string(entryIdx);
            break;
            default:
            break;
        };
    }

    return str;
}



ThemeColor PageL3::GetCellForeColor(uint32_t entryIdx, uint32_t line, uint32_t col)
{
    if(col == 0)
    {
        return THEME_COLOR_HEADER_FG;
    }
    else
    {
        struct StreamItem *pItem = GetData().Streams.GetItem(entryIdx);

        if(pItem && pItem->IsInUse())
        {
            PktParser pkt = pItem->ParsedPkt();

            bool old = (pItem->AgeMS() > ENTRY_EXPIRE_MS/2);

            if(!pkt.ipHdr.isValid)
            {
                return THEME_COLOR_HEADER_FG;
            }
            else if(old)
            {
                return THEME_COLOR_OLD_FG;
            }
            else if((col == COL_IDX_IP) && (line == 0) && 
                GetData().IsIPv4Me(pkt.ipHdr.dstAddress))
            {
                return THEME_COLOR_HIGHLIGHTED_FG;
            }
            else if((col == COL_IDX_IP) && (line == 1) && 
                GetData().IsIPv4Me(pkt.ipHdr.srcAddress))
            {
                return THEME_COLOR_HIGHLIGHTED_FG;
            }
            else
            {
                return THEME_COLOR_NORMAL_FG;
            }
        }
        else
        {
            return THEME_COLOR_HEADER_FG;
        }
    }
}


void PageL3::DrawData()
{
    GetData().Streams.LockList();
    TableDef::DrawData(m_pWin);
    GetData().Streams.UnlockList();

    SetColor(THEME_COLOR_HEADER_FG, THEME_COLOR_PRIMARY_BG);
    mvwprintw(m_pWin, PAGE_INPUT_ROW, PAGE_INPUT_COL, "[C]lear all; Clear [S]tats; Sort [B]W, dst [I]P; Toggle [W]ire stats, port [N]ames");
}


bool PageL3::OnKeyPress(int ch) 
{
    switch(ch)
    {
        case KEY_HOME:
        GetData().Streams.Home();
        return true;
        break;

        case KEY_END:
        GetData().Streams.End();
        return true;
        break;

        case KEY_PPAGE:
        GetData().Streams.PageUp();
        return true;
        break;

        case KEY_NPAGE:
        GetData().Streams.PageDown();
        return true;
        break;

        case KEY_UP:
        GetData().Streams.LineUp();
        return true;
        break;

        case KEY_DOWN:
        GetData().Streams.LineDown();
        return true;
        break;

        case 'B':
        GetData().Streams.Sort(SORT_BANDWIDTH);
        return true;
        break;

        case 'I':
        GetData().Streams.Sort(SORT_DST_IP);
        return true;
        break;

        case 'P':
        GetData().Streams.Sort(SORT_DST_PORT);
        return true;
        break;

        case 'C':
        GetData().Streams.Clear();
        return true;
        break;

        case 'S':
        GetData().Streams.ClearStats();
        return true;
        break;

        case 'W':
        if(GetData().IsWireStats())
        {
            GetData().SetDataStats();

        }
        else
        {
            GetData().SetWireStats();
        }

        case 'N':
        if(GetData().IsPortNamesEnabled())
        {
            GetData().SetPortNames(false);
        }
        else
        {
            GetData().SetPortNames(true);
        }
        return true;
        break;

        default:
        break;
    }
    
    return false;
}


int32_t PageL3::GetSelectedIdx(void)
{
    return (int32_t)GetData().Streams.SelectedIdx();
}
