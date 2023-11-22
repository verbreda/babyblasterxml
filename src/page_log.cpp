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
#include "netdatalist.h"
#include "data.h"

#define DATA_ROW_START 3


PageLog::PageLog(WINDOW *pWin, NetDataList *pList) : PageBase(pWin, "Log")
{
    SetColumn(0, "No.", 9, AlignRight);
    SetColumn(1, "Time", 9, AlignLeft);
    SetColumn(2, "Source", MAC_ADDRESS_STR_LEN, AlignLeft);
    SetColumn(3, "Destination", MAC_ADDRESS_STR_LEN, AlignLeft);
    SetColumn(4, "Proto", 4, AlignLeft);
    SetColumn(5, "Length", 9, AlignRight);

    m_pList = pList;
}



void PageLog::DrawData()
{
    int row = DATA_ROW_START;

    char tmpStr[32];

    for(uint32_t i = m_pList->SelectedIdx(); i < NET_DATA_MAX_COUNT; i++)
    {
        struct NetDataItem *pItem = m_pList->GetItem(i);

        if(row >= LINES-2)
        {
            break;
        }
    }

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
        //m_pList->Clear();
        return true;
        break;

        default:
        break;
    }
    
    return false;
}
