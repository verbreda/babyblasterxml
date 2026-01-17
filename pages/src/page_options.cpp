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
#include "page_options.h"


PageOptions::PageOptions(WINDOW *pWin, uint32_t rows, uint32_t cols, Data &data) : 
    PageBase(pWin, rows, cols, data, PAGE_NAME_OPTIONS)
{
}


void PageOptions::DrawData()
{
    int row = HEADER_ROW_START;

    SetThemeColor(THEME_COLOR_HEADER_FG, THEME_COLOR_PRIMARY_BG);
    mvwprintw(m_pWin, row++, 0, "Themes");
    mvwhline(m_pWin, row++, 0, 0, 32);

    for(uint32_t i = 0; i < GetConfig().GetThemes().GetCount(); i++)
    {
        Theme th = GetConfig().GetThemes().GetByIndex(i);
        if(th.name == GetConfig().GetSelectedThemeName())
        {
            SetThemeColor(THEME_COLOR_SELECTED_FG, THEME_COLOR_SELECTED_BG);
        }
        else
        {
            SetThemeColor(THEME_COLOR_NORMAL_FG, THEME_COLOR_PRIMARY_BG);
        }

        mvwprintw(m_pWin, row++, 0, "%-*s", 32, th.name.c_str());
    }
}

bool PageOptions::OnKeyPress(int ch) 
{
    uint32_t selectedIdx = GetConfig().GetSelectedThemeIndex();
    switch(ch)
    {
        case KEY_UP:
        if(selectedIdx > 0)
        {
            GetConfig().SetSelectedThemeIndex(selectedIdx-1);
        }
        return true;
        break;
        case KEY_DOWN:
        if(selectedIdx+1 < GetConfig().GetThemes().GetCount())
        {
            GetConfig().SetSelectedThemeIndex(selectedIdx+1);
        }
        return true;
        break;

        default:
        break;
    };

    return false;

}