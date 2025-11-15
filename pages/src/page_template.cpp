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
#include "page_template.h"
#include "data.h"

PageTemplate::PageTemplate(WINDOW *pWin, uint32_t rows, uint32_t cols, Data &data) : 
    PageBase(pWin, rows, cols, data, "TEMPLATE")
{

}


void PageTemplate::DrawHeaders()
{

    SetThemeColor(THEME_COLOR_HIGHLIGHTED_FG, THEME_COLOR_PRIMARY_BG);
    mvwprintw(m_pWin, 1, m_pageCols-20, "WORK IN PROGRESS");

    SetThemeColor(THEME_COLOR_HEADER_FG, THEME_COLOR_PRIMARY_BG);

    
}


void PageTemplate::Resize(uint32_t rows, uint32_t cols)
{
    PageBase::Resize(rows, cols);
}


void PageTemplate::DrawData()
{
    SetThemeColor(THEME_COLOR_NORMAL_FG, THEME_COLOR_PRIMARY_BG);

    SetThemeColor(THEME_COLOR_HEADER_FG, THEME_COLOR_PRIMARY_BG);
    mvwprintw(m_pWin, GetInputRow(), PAGE_INPUT_COL, "[C]lear data");
}


bool PageTemplate::OnKeyPress(int ch) 
{
    switch(ch)
    {
        default:
        break;
    }
    
    return false;
}

