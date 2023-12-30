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

PageBase::PageBase(WINDOW *pWin, Data & data, const char * title) : 
    TableDef(data.Config, LINES-5, COLS), m_pWin(pWin), m_data(data), m_title(title)
{
}

void PageBase::DrawPage()
{
    DrawHeaders();
    DrawData();
}

void PageBase::DrawHeaders()
{
    TableDef::DrawHeaders(m_pWin);
}


void PageBase::ErrorMsg(const char * msg)
{
    SetColor(THEME_COLOR_ERROR_FG, THEME_COLOR_PRIMARY_BG);
    EraseRow(m_pWin, PAGE_INPUT_ROW);
    wprintw(m_pWin, msg);
    wrefresh(m_pWin);
    sleep(2);
}

void PageBase::NoticeMsg(const char * msg)
{
    SetColor(THEME_COLOR_NORMAL_FG, THEME_COLOR_PRIMARY_BG);
    EraseRow(m_pWin, PAGE_INPUT_ROW);
    wprintw(m_pWin, msg);
    wrefresh(m_pWin);
    sleep(2);
}

void PageBase::SetColor(ThemeColor fg, ThemeColor bg)
{
    setcolor(m_pWin, 
        GetConfig().GetThemeColor(fg), 
        GetConfig().GetThemeColor(bg));
}

