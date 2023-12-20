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
#include "page_l2.h"
#include "streamlist.h"
#include "data.h"
#include <string>

#define COL_IDX_ID 0
#define COL_IDX_MAC 1
#define COL_IDX_TYPE 2
#define COL_IDX_VID 3
#define COL_IDX_PKTS 4
#define COL_IDX_BYTES 5
#define COL_IDX_BW 6
#define COL_IDX_PEAK_BW 7

#define COL_WIDTH_ID 2
#define COL_WIDTH_MAC (MAC_ADDRESS_STR_LEN - 1)
#define COL_WIDTH_TYPE 6
#define COL_WIDTH_VID 5
#define COL_WIDTH_PKTS 7
#define COL_WIDTH_BYTES 10
#define COL_WIDTH_BW 8
#define COL_WIDTH_PEAK_BW 8


PageL2::PageL2(WINDOW *pWin, Data &data) : PageBase(pWin, data, "L2")
{
    SetColumn(COL_IDX_ID, "", "Id", COL_WIDTH_ID, AlignRight);
    SetColumn(COL_IDX_MAC, "Dst MAC", "Src MAC", COL_WIDTH_MAC, AlignLeft);
    SetColumn(COL_IDX_TYPE, "", "Type", COL_WIDTH_TYPE, AlignLeft);
    SetColumn(COL_IDX_VID, "VID", "PCP", COL_WIDTH_VID, AlignRight);
    SetColumn(COL_IDX_PKTS, "Packets", "no.", COL_WIDTH_PKTS, AlignRight); 
    SetColumn(COL_IDX_BYTES, "Data", "Bytes", COL_WIDTH_BYTES, AlignRight);
    SetColumn(COL_IDX_BW, "BW", "bps", COL_WIDTH_BW, AlignRight);
    SetColumn(COL_IDX_PEAK_BW, "Peak BW", "bps", COL_WIDTH_PEAK_BW, AlignRight);
}



void PageL2::DrawData()
{
    uint32_t row = 0;

    char tmpStr[32];

    ClearData();

    GetData().Streams.LockList();

    for(uint32_t i = GetData().Streams.SelectedIdx(); i < STREAM_MAX_COUNT; i++)
    {
        struct StreamItem *pItem = GetData().Streams.GetItem(i);

        SetCellColor(row, COL_IDX_ID, HEADER_FG_COLOR, HEADER_BG_COLOR);
        SetData(row, COL_IDX_ID, std::to_string(i));

        if(pItem->IsInUse())
        {
            PktParser pkt = pItem->ParsedPkt();

            int bright = 0;
            //If new entry, make brighter
            if(pItem->AgeMS() <= ENTRY_EXPIRE_MS/2)
            {
                bright = COLOR_BRIGHT;
            }

            if(GetData().IsMACMe(pkt.ethHdr.dstMac))
            {
                SetCellColor(row, COL_IDX_MAC, HIGHLIGHTED_FG_COLOR | bright, NORMAL_BG_COLOR);
            }
            else
            {
                SetCellColor(row, COL_IDX_MAC, DIM_FG_COLOR | bright, NORMAL_BG_COLOR);
            }
            pkt.ethHdr.dstMac.ToString(tmpStr);
            SetData(row, COL_IDX_MAC, std::string(tmpStr));
            
            if(GetData().IsMACMe(pkt.ethHdr.srcMac))
            {
                SetCellColor(row+1, COL_IDX_MAC, HIGHLIGHTED_FG_COLOR | bright, NORMAL_BG_COLOR);
            }
            else
            {
                SetCellColor(row+1, COL_IDX_MAC, DIM_FG_COLOR | bright, NORMAL_BG_COLOR);
            }
            pkt.ethHdr.srcMac.ToString(tmpStr);
            SetData(row+1, COL_IDX_MAC, std::string(tmpStr));

            SetCellColor(row, COL_IDX_TYPE, DIM_FG_COLOR | bright, NORMAL_BG_COLOR);
            EthTypeToStr(pkt.ethHdr.ethType, tmpStr);
            SetData(row, COL_IDX_TYPE, std::string(tmpStr));

            SetCellColor(row, COL_IDX_VID, DIM_FG_COLOR | bright, NORMAL_BG_COLOR);
            SetData(row, COL_IDX_VID, std::to_string(pkt.ethHdr.vid));

            SetCellColor(row+1, COL_IDX_VID, DIM_FG_COLOR | bright, NORMAL_BG_COLOR);
            SetData(row+1, COL_IDX_VID, std::to_string(pkt.ethHdr.pcp));

            SetCellColor(row, COL_IDX_PKTS, DIM_FG_COLOR | bright, NORMAL_BG_COLOR);
            SetData(row, COL_IDX_PKTS, std::to_string(pItem->TotalPkts()));

            if(GetData().IsWireStats())
            {

                SetCellColor(row, COL_IDX_BYTES, DIM_FG_COLOR | bright, NORMAL_BG_COLOR);
                SetData(row, COL_IDX_BYTES, std::to_string(pItem->TotalWireBytes()));
            
                SetCellColor(row, COL_IDX_BW, DIM_FG_COLOR | bright, NORMAL_BG_COLOR);
                Base10ToSIStr(pItem->WireBandwidth(), tmpStr);
                SetData(row, COL_IDX_BW, std::string(tmpStr));

                SetCellColor(row, COL_IDX_PEAK_BW, DIM_FG_COLOR | bright, NORMAL_BG_COLOR);
                Base10ToSIStr(pItem->PeakWireBandwidth(), tmpStr);
                SetData(row, COL_IDX_PEAK_BW, std::string(tmpStr));
            }
            else
            {
                SetCellColor(row, COL_IDX_BYTES, DIM_FG_COLOR | bright, NORMAL_BG_COLOR);
                SetData(row, COL_IDX_BYTES, std::to_string(pItem->TotalDataBytes()));

                SetCellColor(row, COL_IDX_BW, DIM_FG_COLOR | bright, NORMAL_BG_COLOR);
                Base10ToSIStr(pItem->DataBandwidth(), tmpStr);
                SetData(row, COL_IDX_BW, std::string(tmpStr));

                 SetCellColor(row, COL_IDX_PEAK_BW, DIM_FG_COLOR | bright, NORMAL_BG_COLOR);
                Base10ToSIStr(pItem->PeakDataBandwidth(), tmpStr);
                SetData(row, COL_IDX_PEAK_BW, std::string(tmpStr));
            }
        }
        
        row+=2;

        if(row >= RowCount()-1)
        {
            break;
        }
    }
    GetData().Streams.UnlockList();

    PageBase::TableDef::DrawData(m_pWin);

    setcolor(m_pWin, HEADER_FG_COLOR, HEADER_BG_COLOR);
    mvwprintw(m_pWin, PAGE_INPUT_ROW, PAGE_INPUT_COL, "[C]lear stats; Sort [B]W, dst [M]AC; Toggle [W]ire stats");

}



bool PageL2::OnKeyPress(int ch) 
{
    switch(ch)
    {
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

        case 'M':
        GetData().Streams.Sort(SORT_DST_MAC);
        return true;
        break;

        case 'C':
        GetData().Streams.ClearStats();
        return true;
        break;

        case 'W':
        if(GetData().IsWireStats())
        {
            GetData().SetDataStats();
            SetColumnLabel(COL_IDX_BYTES, "Data", "Bytes");
        }
        else
        {
            GetData().SetWireStats();
            SetColumnLabel(COL_IDX_BYTES, "Wire", "Bytes");
        }
        return true;
        break;

        default:
        break;
    }
    
    return false;
}
