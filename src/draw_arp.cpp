#include "draw_common.h"
#include "draw_arp.h"
#include "arpdata.h"
#include "netdatalist.h"


void DrawARPHeaders(WINDOW * win, int startDataIdx)
{
    int row = HEADER_ROW_START;

    setcolor(win, COLOR_CYAN, COLOR_BLACK);
    mvwprintw(win, row, COL_0, "%-*s", COL_0_WIDTH, "Requested IP");
    mvwprintw(win, row+1, COL_0, "%-*s", COL_0_WIDTH, "Requester IP");
    mvwprintw(win, row, COL_1, "%-*s", COL_1_WIDTH, "Response MAC");
    mvwprintw(win, row, COL_3, "%*s", COL_3_WIDTH, "Request");
    mvwprintw(win, row+1, COL_3, "%*s", COL_3_WIDTH, "Count");
    mvwprintw(win, row, COL_4, "%*s", COL_4_WIDTH, "Response");
    mvwprintw(win, row+1, COL_4, "%*s", COL_4_WIDTH, "Count");
    mvwprintw(win, row, COL_5, "%*s", COL_5_WIDTH, "Req Age (s)");
    mvwprintw(win, row+1, COL_5, "%*s", COL_5_WIDTH, "Resp Age (s)");

    row+=2;
    mvwhline(win, row, COL_S, '-', COLS);

    row = DATA_ROW_START;

    for(int i = startDataIdx; i < COLS/2; i++)
    {
        mvwprintw(win, row, COL_S, "%u", i);
        row+=2;
        if(row >= LINES)
        {
            break;
        }
    }
}


void DrawARPData(WINDOW *win, int startDataIdx, ARPData & arpData)
{
    arpData.Lock();

    int row = DATA_ROW_START;

    char tmpStr[32];

    int idx=0;
    for(auto it = arpData.begin(); it != arpData.end(); it++)
    {
        if(idx >= startDataIdx)
        {
            wmove(win, row, COL_0);
            wclrtoeol(win);
            wmove(win, row+1, COL_0);
            wclrtoeol(win);


            uint64_t nowUS = getTimeUS();
            uint32_t requestAgeS  = (it->lastRequestTimeUS == 0) ? 0:
                (nowUS - it->lastRequestTimeUS) /1000000ull;

            uint32_t responseAgeS  = (it->lastResponseTimeUS == 0) ? 0:
                (nowUS - it->lastResponseTimeUS) /1000000ull;

            if(requestAgeS > 5)
            {
                setcolor(win, COLOR_WHITE, COLOR_BLACK);
            }
            else
            {
                setcolor(win, COLOR_BRIGHT_WHITE, COLOR_BLACK);
            }

            it->requestedIP.ToString(tmpStr);
            mvwprintw(win, row, COL_0, "%-*s", COL_0_WIDTH, tmpStr);

            Base10ToSIStr(it->requestCount, tmpStr);
            mvwprintw(win, row, COL_3, "%*s", COL_3_WIDTH, tmpStr);

            mvwprintw(win, row, COL_5, "%*u", COL_5_WIDTH, requestAgeS);

            setcolor(win, COLOR_CYAN, COLOR_BLACK);
            it->requesterIP.ToString(tmpStr);
            mvwprintw(win, row+1, COL_0, "%-*s", COL_0_WIDTH, tmpStr);

            if(responseAgeS > 5)
            {
                setcolor(win, COLOR_WHITE, COLOR_BLACK);
            }
            else
            {
                setcolor(win, COLOR_BRIGHT_WHITE, COLOR_BLACK);
            }

            if(it->responseValid)
            {
                it->responseMAC.ToString(tmpStr);
                mvwprintw(win, row, COL_1, "%-*s", COL_1_WIDTH, tmpStr);

                Base10ToSIStr(it->responseCount, tmpStr);
                mvwprintw(win, row, COL_4, "%*s", COL_4_WIDTH, tmpStr);

                mvwprintw(win, row+1, COL_5, "%*u", COL_5_WIDTH, responseAgeS);
            }

            
            //mvwprintw(win, row, COL_5, "%u s / %u s", requestAgeS, responseAgeS);
            
            row+=2;
        }
        idx++;
    }

    arpData.Unlock();
}
