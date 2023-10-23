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

#ifndef PAGES_H
#define PAGES_H

#include "common.h"

//#include "draw_common.h"
#include <ncurses.h>

// #include "page_l2.h"
// #include "page_l3.h"
// #include "page_raw.h"
// #include "page_arp.h"
// #include "page_stats.h"
// #include "page_help.h"
// #include "page_ifaces.h"

class PageIfaces;
class PageL2;
class PageL3;
class PageRaw;
class PageARP;
class PageStats;
class PageHelp;
class PageBase;

#define PAGE_SCROLL_DEFAULT_COUNT (10)


enum Mode_e
{
    MODE_IFACES = 0,
    MODE_L2,
    MODE_L3,
    MODE_RAW,
    MODE_STATS,
    MODE_ARP,
    MODE_HELP,
    MODE_COUNT
};

inline Mode_e& operator++(Mode_e& eDOW, int)
{
   const int i = static_cast<int>(eDOW);
   if(i < MODE_COUNT)
   {
        eDOW = static_cast<Mode_e>(i+1);
   }
   return eDOW;
}

inline Mode_e& operator--(Mode_e& eDOW, int)
{
   const int i = static_cast<int>(eDOW);
   if(i > 0)
   {
        eDOW = static_cast<Mode_e>(i-1);
   }
   return eDOW;
}


class Pages
{
    WINDOW *m_pWin;
    uint32_t m_startDataIdx;
    bool m_pause;
    Mode_e m_mode;
    PageIfaces * m_pPageIfaces;
    PageL2 * m_pPageL2;
    PageL3 * m_pPageL3;
    PageRaw * m_pPageRaw;
    PageARP * m_pPageARP;
    PageStats * m_pPageStats;
    PageHelp * m_pPageHelp;

    PageBase *m_pCurrentPage;

public:
    Pages();
    ~Pages();

    void DrawModeBar(void);
    void ChangeMode(Mode_e newmode);
    void GuiThread(void);

};

#endif