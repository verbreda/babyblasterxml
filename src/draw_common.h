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

#ifndef DRAW_COMMON_H
#define DRAW_COMMON_H

#include <ncurses.h>
#include "mac_address.h"


#define COL_GAP 2

#define COL_S_WIDTH 3
#define COL_0_WIDTH MAC_ADDRESS_STR_LEN //mac/ip
#define COL_1_WIDTH 6           //ethtype/ports
#define COL_2_WIDTH 4           //vid/pcp
#define COL_3_WIDTH 7 //pkt count
#define COL_4_WIDTH 9 //byte count
#define COL_5_WIDTH 9 //bandwidth bps

#define COL_S 0
#define COL_0 (COL_S + COL_S_WIDTH + COL_GAP)
#define COL_1 (COL_0 + COL_0_WIDTH + COL_GAP)
#define COL_2 (COL_1 + COL_1_WIDTH + COL_GAP)
#define COL_3 (COL_2 + COL_2_WIDTH + COL_GAP)
#define COL_4 (COL_3 + COL_3_WIDTH + COL_GAP)
#define COL_5 (COL_4 + COL_4_WIDTH + COL_GAP)


#define COLOR_BRIGHT 0x8

/* colors */
#define COLOR_BRIGHT_BLACK    (COLOR_BLACK  | COLOR_BRIGHT)
#define COLOR_BRIGHT_RED	  (COLOR_RED	| COLOR_BRIGHT)
#define COLOR_BRIGHT_GREEN	  (COLOR_GREEN	| COLOR_BRIGHT)
#define COLOR_BRIGHT_YELLOW   (COLOR_YELLOW | COLOR_BRIGHT)
#define COLOR_BRIGHT_BLUE	  (COLOR_BLUE	| COLOR_BRIGHT)
#define COLOR_BRIGHT_MAGENTA  (COLOR_MAGENTA| COLOR_BRIGHT)
#define COLOR_BRIGHT_CYAN	  (COLOR_CYAN	| COLOR_BRIGHT)
#define COLOR_BRIGHT_WHITE	  (COLOR_WHITE	| COLOR_BRIGHT)

#define MODE_ROW 0
#define HEADER_ROW_START 2
#define DATA_ROW_START 5



enum Mode_e
{
    MODE_L2 = 0,
    MODE_L3,
    MODE_RAW,
    MODE_STATS,
    MODE_ARP,
    MODE_HELP,
    MODE_COUNT
};

inline Mode_e& operator++(Mode_e& eDOW, int)  // <--- note -- must be a reference
{
   const int i = static_cast<int>(eDOW);
   if(i < MODE_COUNT)
   {
        eDOW = static_cast<Mode_e>(i+1);
   }
   return eDOW;
}

inline Mode_e& operator--(Mode_e& eDOW, int)  // <--- note -- must be a reference
{
   const int i = static_cast<int>(eDOW);
   if(i > 0)
   {
        eDOW = static_cast<Mode_e>(i-1);
   }
   return eDOW;
}


void init_colorpairs(void);
void setcolor(WINDOW *win, int fg, int bg);
void DrawModeBar(WINDOW *win, int mode);

void MACSet(MACAddress mac);
MACAddress MACGet(void);

void IPv4Set(IPv4Address ipv4);
IPv4Address IPv4Get(void);

#endif