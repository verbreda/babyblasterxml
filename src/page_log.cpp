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
#include "page_log.h"
#include "loglist.h"
#include "data.h"


#define COL_IDX_NO 0
#define COL_IDX_TIME 1
#define COL_IDX_SRC 2
#define COL_IDX_DST 3
#define COL_IDX_PROTO 4
#define COL_IDX_LEN 5

PageLog::PageLog(WINDOW *pWin, LogList *pList) : PageBase(pWin, "Log")
{
    SetColumn(COL_IDX_NO, "No.", 5, AlignRight);
    SetColumn(COL_IDX_TIME, "Time", 17, AlignLeft);
    SetColumn(COL_IDX_SRC, "Source", MAC_ADDRESS_STR_LEN, AlignLeft);
    SetColumn(COL_IDX_DST, "Destination", MAC_ADDRESS_STR_LEN, AlignLeft);
    SetColumn(COL_IDX_PROTO, "Proto", 4, AlignLeft);
    SetColumn(COL_IDX_LEN, "Length", 9, AlignRight);

    m_pList = pList;
}

int
timeval_subtract (struct timeval *result, struct timeval *x, struct timeval *y)
{
  /* Perform the carry for the later subtraction by updating y. */
  if (x->tv_usec < y->tv_usec) {
    int nsec = (y->tv_usec - x->tv_usec) / 1000000 + 1;
    y->tv_usec -= 1000000 * nsec;
    y->tv_sec += nsec;
  }
  if (x->tv_usec - y->tv_usec > 1000000) {
    int nsec = (x->tv_usec - y->tv_usec) / 1000000;
    y->tv_usec += 1000000 * nsec;
    y->tv_sec -= nsec;
  }

  /* Compute the time remaining to wait.
     tv_usec is certainly positive. */
  result->tv_sec = x->tv_sec - y->tv_sec;
  result->tv_usec = x->tv_usec - y->tv_usec;

  /* Return 1 if result is negative. */
  return x->tv_sec < y->tv_sec;
}

void PageLog::DrawData()
{
    uint32_t row = 0;

    char tmpStr[64];

    uint32_t rowCnt = RowCount()-3;

    ClearData();

    m_pList->LockList();

    while(rowCnt >0)
    {
        struct LogEntry *pEntry = m_pList->GetItemFromTail(rowCnt);
        if(pEntry != NULL)
        {
            SetData(row, COL_IDX_NO, std::to_string(pEntry->pktNo));

            sprintf(tmpStr, "%ld.%06ld", pEntry->ts.tv_sec, pEntry->ts.tv_usec);

            SetData(row, COL_IDX_TIME, std::string(tmpStr));
            
            pEntry->pkt.ethHdr.srcMac.ToString(tmpStr);
            SetData(row, COL_IDX_SRC, std::string(tmpStr));
            pEntry->pkt.ethHdr.dstMac.ToString(tmpStr);
            SetData(row, COL_IDX_DST, std::string(tmpStr));

            if(pEntry->pkt.ethHdr.ethType == ETH_TYPE_IPV4)
            {
                IPProtoToStr(pEntry->pkt.ipHdr.protocol, tmpStr);
            }
            else
            {
                EthTypeToStr(pEntry->pkt.ethHdr.ethType, tmpStr);
            }
            
            SetData(row, COL_IDX_PROTO, std::string(tmpStr));
            SetData(row, COL_IDX_LEN, std::to_string(pEntry->pkt.pktLenB));
        }

        rowCnt--;
        row++;
    }

    // for(uint32_t i = m_pList->SelectedIdx(); i < STREAM_MAX_COUNT; i++)
    // {
    //     struct StreamItem *pItem = m_pList->GetItem(i);

    //     if(row >= RowCount()-1)
    //     {
    //         break;
    //     }
    // }

    m_pList->UnlockList();

    PageBase::TableDef::DrawData(m_pWin);

    mvwprintw(m_pWin, PAGE_INPUT_ROW, PAGE_INPUT_COL, "[C]lear");

}



bool PageLog::OnKeyPress(int ch) 
{
    switch(ch)
    {
        case KEY_PPAGE:
        m_pList->PageUp();
        return true;
        break;

        case KEY_NPAGE:
        m_pList->PageDown();
        return true;
        break;

        case KEY_UP:
        m_pList->LineUp();
        return true;
        break;

        case KEY_DOWN:
        m_pList->LineDown();
        return true;
        break;

        case 'C':
        m_pList->Clear();
        return true;
        break;

        default:
        break;
    }
    
    return false;
}
