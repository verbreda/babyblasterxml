#include "draw_common.h"
#include "draw_l2.h"
#include "netdatalist.h"


void DrawL2Headers(WINDOW * win, int startDataIdx)
{
    int row = HEADER_ROW_START;       
    setcolor(win, COLOR_CYAN, COLOR_BLACK);
    mvwprintw(win, row, COL_S, "%*s", COL_S_WIDTH, "Idx");
	mvwprintw(win, row, COL_0, "%s", "Dst MAC");
    mvwprintw(win, row+1, COL_0, "%s", "Src MAC");
    mvwprintw(win, row, COL_1, "%s", "Type");
    mvwprintw(win, row, COL_2, "%*s", COL_2_WIDTH, "VID");
    mvwprintw(win, row+1, COL_2, "%*s", COL_2_WIDTH, "PCP");
    mvwprintw(win, row, COL_3, "%*s", COL_3_WIDTH, "Total");
    mvwprintw(win, row+1, COL_3, "%*s", COL_3_WIDTH, "Pkts");
    mvwprintw(win, row, COL_4, "%*s", COL_4_WIDTH, "Total");
    mvwprintw(win, row+1, COL_4, "%*s", COL_4_WIDTH, "Bytes");
    mvwprintw(win, row, COL_5, "%*s", COL_5_WIDTH, "bps");
    mvwprintw(win, row+1, COL_5, "%*s", COL_5_WIDTH, "peak");
    row+=2;
    mvwhline(win, row, COL_S, '-', COLS);

    setcolor(win, COLOR_CYAN, COLOR_BLACK);
    
    row = DATA_ROW_START;
    FOREACHNETDISPLAYEDDATAITEM(i)
    {
        mvwprintw(win, row, COL_S, "%u", i);
        row+=2;
    }
}


void DrawL2Data(WINDOW *win, int startDataIdx, 
    NetDataList & list)
{
    int row = DATA_ROW_START;

    char tmpStr[32];

    FOREACHNETDISPLAYEDDATAITEM(i)
    {
        struct NetDataItem *pItem = list.GetItem(i);

        if(pItem->IsInUse())
        {
            pItem->UpdateBandwidth(3000);
            PktParser pkt = pItem->ParsedPkt();

            //If new entry, make brighter
            if(pItem->AgeMS() <= ENTRY_EXPIRE_MS/2)
            {
                setcolor(win, COLOR_BRIGHT_WHITE, COLOR_BLACK);
            }
            else
            {
                setcolor(win, COLOR_WHITE, COLOR_BLACK);
            }

            if(pkt.ethHdr.dstMac == MACGet())
            {
                setcolor(win, COLOR_BRIGHT_YELLOW, COLOR_BLACK);
            }

            pkt.ethHdr.dstMac.ToString(tmpStr);
            mvwprintw(win, row, COL_0, "%*s", COL_0_WIDTH, tmpStr);

            if(pItem->AgeMS() <= ENTRY_EXPIRE_MS/2)
            {
                setcolor(win, COLOR_BRIGHT_WHITE, COLOR_BLACK);
            }
            else
            {
                setcolor(win, COLOR_WHITE, COLOR_BLACK);
            }
            
            EthTypeToStr(pkt.ethHdr.ethType, tmpStr);
            mvwprintw(win, row, COL_1, "%s", tmpStr);
            mvwprintw(win, row, COL_2, "%4u", pkt.ethHdr.vid);
            mvwprintw(win, row+1, COL_2, "%4u", pkt.ethHdr.pcp);

            mvwprintw(win, row, COL_3, "%*u", COL_3_WIDTH, pItem->TotalPkts());

            Base10ToSIStr(pItem->TotalBytes(), tmpStr);
            mvwprintw(win, row, COL_4, "%*s", COL_4_WIDTH, tmpStr);

            Base10ToSIStr(pItem->Bandwidth(), tmpStr);
            mvwprintw(win, row, COL_5, "%*s", COL_5_WIDTH, tmpStr);

            Base10ToSIStr(pItem->PeakBandwidth(), tmpStr);
            mvwprintw(win, row+1, COL_5, "%*s", COL_5_WIDTH, tmpStr);
            row++;


            if(pkt.ethHdr.srcMac == MACGet())
            {
                setcolor(win, COLOR_BRIGHT_YELLOW, COLOR_BLACK);
            }

            pkt.ethHdr.srcMac.ToString(tmpStr);
            mvwprintw(win, row, COL_0, "%*s", COL_0_WIDTH, tmpStr);

            if(pItem->AgeMS() <= ENTRY_EXPIRE_MS/2)
            {
                setcolor(win, COLOR_BRIGHT_WHITE, COLOR_BLACK);
            }
            else
            {
                setcolor(win, COLOR_WHITE, COLOR_BLACK);
            }
            row++;
        }
        else
        {
            wmove(win, row, COL_0);
            wclrtoeol(win);
            row++;
            wmove(win, row, COL_0);
            wclrtoeol(win);
            row++;
        }
    }

}