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


#define FOREACHDISPLAYEDITEMONPAGE(x) for(uint32_t x = startDataIdx; (x) < m_maxItems; (x)++)

class PageBase
{
protected:
    WINDOW * m_pWin;
    uint32_t m_maxItems = 0;
    const char *m_title;

public:
    PageBase(WINDOW *pWin, const char * title, uint32_t maxItems);
    virtual ~PageBase(){}

    const char * Title() { return m_title; }

    void DrawPage(uint32_t startDataIdx);
    uint32_t PageMaxItems(void);

    virtual void DrawHeaders() = 0;
    virtual void DrawData(uint32_t startDataIdx) = 0;

    virtual bool OnKeyPress(int ch) {return false;}

};


#endif