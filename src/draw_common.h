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
#include "common.h"
#include "ipv4_address.h"
#include "mac_address.h"


#define COL_GAP 2

#define COL_S_WIDTH 2
#define COL_S 0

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

#define SET_MENU_COLOR setcolor(m_pWin, COLOR_BRIGHT_WHITE, COLOR_CYAN)
#define SET_MENU_SELECTED_COLOR setcolor(m_pWin, COLOR_BRIGHT_WHITE, COLOR_BLACK)

#define SET_SELECTED_COLOR setcolor(m_pWin, COLOR_BLACK, COLOR_CYAN)
#define SET_HEADER_COLOR setcolor(m_pWin, COLOR_WHITE, COLOR_BLUE)
#define SET_NORMAL_COLOR setcolor(m_pWin, COLOR_BRIGHT_WHITE, COLOR_BLUE)
#define SET_ACTIVE_COLOR setcolor(m_pWin, COLOR_BRIGHT_GREEN, COLOR_BLUE)
#define SET_INACTIVE_COLOR setcolor(m_pWin, COLOR_BRIGHT_RED, COLOR_BLUE)

#define HEADER_ROW_START 1

#define PAGE_INPUT_ROW LINES-1
#define PAGE_INPUT_COL COL_S

#define ctrl(x)           ((x) & 0x1f)


void init_colorpairs(void);
void setcolor(WINDOW *win, int fg, int bg);

void setbackground(WINDOW *win, int fg, int bg);


Status_t InputStr(WINDOW *pWin, char * str, uint32_t maxLen);
Status_t InputMACAddress(WINDOW *pWin, MACAddress & mac);
Status_t InputIPv4Address(WINDOW *pWin, IPv4Address & ip);
Status_t InputS32(WINDOW *pWin, int32_t *pNum);
Status_t InputU32(WINDOW *pWin, uint32_t *pNum);
Status_t InputU8(WINDOW *pWin, uint8_t *pNum);
Status_t InputU16(WINDOW *pWin, uint16_t *pNum);

#endif