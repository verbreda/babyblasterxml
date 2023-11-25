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
#include "data.h"
#include <unistd.h>
#include <ncurses.h>
#include <ctype.h>
#include <stdlib.h>
#include <limits.h>

void init_colorpairs(void)
{
    for (int bg = 0; bg <= 7; bg++) 
    {
        for (int fg = 0; fg <= 7; fg++) 
        {
            int fgbg = (fg<<4) | bg;
            init_pair(fgbg, fg, bg);
        }
    }
}

void setbackground(WINDOW *win, int fg, int bg)
{
    int fgbg = ((fg & 0x7) << 4) | (bg & 0x7);

    wbkgd(win, COLOR_PAIR(fgbg));
    wattron(win, COLOR_PAIR(fgbg));
    if (fg & COLOR_BRIGHT) 
    {
        wattron(win, A_BOLD);
    }
    else
    {
        wattroff(win, A_BOLD);
    }
}

void setcolor(WINDOW *win, int fg, int bg)
{
    int fgbg = ((fg & 0x7) << 4) | (bg & 0x7);

    wattron(win, COLOR_PAIR(fgbg));
    if (fg & COLOR_BRIGHT) 
    {
        wattron(win, A_BOLD);
    }
    else
    {
        wattroff(win, A_BOLD);
    }
}

Status_t InputMACAddress(WINDOW *pWin, MACAddress & mac)
{
    char str[MAC_ADDRESS_STR_LEN]={0};

    if(STATUS_OK == InputStr(pWin, str, MAC_ADDRESS_STR_LEN))
    {
        if(STATUS_OK == mac.FromString(str))
        {
            return STATUS_OK;
        }
    }
    return STATUS_ERROR;
}

static bool IsValidChar(int ch)
{
    if((ch < 0) || (ch > 255))
    {
        return false;
    }

    if((ch >= 'a' && ch <= 'z') || 
    (ch >= 'A' && ch <= 'Z') ||
    (ch >= '0' && ch <= '9') ||
    (ch == '_') ||
    (ch == ':') ||
    (ch == '-') ||
    (ch == '.') ||
    (ch == '=') ||
    (ch == ' '))
    {
        return true;
    }
    else
    {
        return false;
    }
}

Status_t InputStr(WINDOW *pWin, char * str, uint32_t maxLen)
{
    int n=0;

    for(;;)
    {
        int ch = wgetch(pWin);
        if(ch == '\n')
        {
            return STATUS_OK;
        }
        else if(ch == 0x8) //backspace
        {
            if(n > 0)
            {
                n--;
                str[n]=0;

                int x,y;
                getyx(stdscr,y,x);
                wmove(pWin, y, x-1);
                wdelch(pWin);
            }
        }
        else if(ch == 0x1b) //escape
        {
            return STATUS_ERROR;
        }
        else if(IsValidChar(ch))
        {
            if(n < (int)maxLen-1)
            {
                waddch(pWin, ch);
                str[n++]=(char)ch;
                str[n]=0;
            }
        }
    }
    return STATUS_ERROR;
}

Status_t InputIPv4Address(WINDOW *pWin, IPv4Address & ip)
{
    char str[IPV4_MAX_STR_LEN]={0};

    if(STATUS_OK == InputStr(pWin, str, IPV4_MAX_STR_LEN))
    {
        if(STATUS_OK == ip.FromString(str))
        {
            return STATUS_OK;
        }
    }
    return STATUS_ERROR;
}

Status_t InputS32(WINDOW *pWin, int32_t *pNum)
{
    char str[10]={0};
    if(STATUS_OK == InputStr(pWin, str, 10))
    {
        long val = strtol(str, NULL, 0);
        if((val != LONG_MIN) && (val != LONG_MAX))
        {
            *pNum = (int32_t) val;
            return STATUS_OK;
        }
    }

    return STATUS_ERROR;
}

Status_t InputU32(WINDOW *pWin, uint32_t *pNum)
{
    int32_t val =0;
    if(STATUS_OK == InputS32(pWin, &val))
    {
        *pNum = (uint32_t)val;
        return STATUS_OK;
    }
    return STATUS_ERROR;
}

Status_t InputU8(WINDOW *pWin, uint8_t *pNum)
{
    int32_t val =0;
    if(STATUS_OK == InputS32(pWin, &val))
    {
        *pNum = (uint8_t)val;
        return STATUS_OK;
    }
    return STATUS_ERROR;
}

Status_t InputU16(WINDOW *pWin, uint16_t *pNum)
{
    int32_t val =0;
    if(STATUS_OK == InputS32(pWin, &val))
    {
        *pNum = (uint16_t)val;
        return STATUS_OK;
    }
    return STATUS_ERROR;
}

void EraseRow(WINDOW *pWin, int row)
{
    wmove(pWin, row, 0);
    wclrtoeol(pWin);
    wmove(pWin, row, 0);
}


void WaitForKey(WINDOW *pWin)
{
    while(wgetch(pWin)== -1)
    {
        usleep(12500);
    }
}

void ErrorMsg(WINDOW *pWin, const char * msg)
{
    setcolor(pWin, ERROR_FG_COLOR, ERROR_BG_COLOR);
    EraseRow(pWin, PAGE_INPUT_ROW);
    wprintw(pWin, msg);
    WaitForKey(pWin);
}