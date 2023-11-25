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

#define THEME_MODEARCROOT

#ifdef THEME_MODEARCROOT

#define PRIMARY_BG_COLOR COLOR_BLACK

#define MENU_BG_COLOR COLOR_WHITE
#define MENU_FG_COLOR COLOR_BLACK

#define STATUS_BG_COLOR COLOR_BLACK
#define STATUS_FG_COLOR COLOR_WHITE

#define STATUS_ENABLE_FG_COLOR COLOR_GREEN
#define STATUS_DISABLE_FG_COLOR COLOR_RED

#define MENU_SELECTED_BG_COLOR COLOR_RED
#define MENU_SELECTED_FG_COLOR COLOR_BRIGHT_YELLOW

#define SELECTED_BG_COLOR COLOR_RED
#define SELECTED_FG_COLOR COLOR_BRIGHT_WHITE

#define HEADER_BG_COLOR PRIMARY_BG_COLOR
#define HEADER_FG_COLOR COLOR_YELLOW

#define NORMAL_BG_COLOR PRIMARY_BG_COLOR
#define NORMAL_FG_COLOR COLOR_BRIGHT_WHITE

#define ERROR_BG_COLOR PRIMARY_BG_COLOR
#define ERROR_FG_COLOR COLOR_BRIGHT_RED

#define OLD_BG_COLOR PRIMARY_BG_COLOR
#define OLD_FG_COLOR COLOR_WHITE

#define HIGHLIGHTED_FG_COLOR COLOR_YELLOW
#define DIM_FG_COLOR COLOR_WHITE

#define ACTIVE_BG_COLOR PRIMARY_BG_COLOR
#define ACTIVE_FG_COLOR COLOR_BRIGHT_GREEN

#define INACTIVE_BG_COLOR PRIMARY_BG_COLOR
#define INACTIVE_FG_COLOR COLOR_BRIGHT_RED


#endif

#ifdef THEME_DEFAULT_MIDNIGHT_COMMANDER
#define PRIMARY_BG_COLOR COLOR_BLUE

#define MENU_BG_COLOR COLOR_CYAN
#define MENU_FG_COLOR COLOR_BRIGHT_WHITE

#define MENU_SELECTED_BG_COLOR COLOR_BLACK
#define MENU_SELECTED_FG_COLOR COLOR_BRIGHT_WHITE

#define SELECTED_BG_COLOR COLOR_CYAN
#define SELECTED_FG_COLOR COLOR_BLACK

#define HEADER_BG_COLOR PRIMARY_BG_COLOR
#define HEADER_FG_COLOR COLOR_WHITE

#define NORMAL_BG_COLOR PRIMARY_BG_COLOR
#define NORMAL_FG_COLOR COLOR_BRIGHT_WHITE

#define OLD_BG_COLOR PRIMARY_BG_COLOR
#define OLD_FG_COLOR COLOR_WHITE

#define HIGHLIGHTED_FG_COLOR COLOR_YELLOW
#define DIM_FG_COLOR COLOR_WHITE

#define ACTIVE_BG_COLOR PRIMARY_BG_COLOR
#define ACTIVE_FG_COLOR COLOR_BRIGHT_GREEN

#define INACTIVE_BG_COLOR PRIMARY_BG_COLOR
#define INACTIVE_FG_COLOR COLOR_BRIGHT_RED

#endif

#define HEADER_ROW_START 1

#define PAGE_INPUT_ROW LINES-2
#define PAGE_INPUT_COL COL_S

#define PAGE_STATUS_ROW (LINES-1)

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

void EraseRow(WINDOW *pWin, int row);
void WaitForKey(WINDOW *pWin);

void ErrorMsg(WINDOW *pWin, const char * msg);

#endif