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

#ifndef PAGE_BASE_H
#define PAGE_BASE_H

#include <ncurses.h>
#include "table.h"
#include "data.h"
#include "config.h"


class PageBase
{
protected:

    WINDOW * m_pWin;
    Data & m_data;
    const char *m_title;

    uint32_t m_maxItems = 0;
    
public:

    PageBase(WINDOW *pWin, Data &data, const char * title);
    virtual ~PageBase(){}

    const char * Title() { return m_title; }

    virtual void DrawHeaders() {};
    virtual void DrawData() = 0;

    virtual bool OnKeyPress(int ch) {return false;}

    Data & GetData() { return m_data; }
    ConfigData & GetConfig() { return m_data.Config; }


    void ErrorMsg(const char *fmt, ...);
    void NoticeMsg(const char *fmt, ...);

    void SetThemeColor(ThemeColor fg, ThemeColor bg);

    void DrawPacketHexView(PktParser & pkt, uint32_t startRow, uint32_t rowCount, uint32_t dataRowStartOffset);
    void DrawPacketDecodeView(PktParser & pkt, uint32_t startRow, uint32_t rowCount);
};


#endif