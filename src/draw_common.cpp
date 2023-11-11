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
    int n=0;
    char str[MAC_ADDRESS_STR_LEN]={0};

    for(;;)
    {
        int ch = toupper(wgetch(pWin));
        if(ch == '\n')
        {
            mac.FromString(str);
            return STATUS_OK;
        }
        else if((ch >= 'A' && ch <= 'F' ) || (ch >= '0' && ch <= '9' ) || ch == ':')
        {
            waddch(pWin, ch);
            str[n++]=(char)ch;
            str[n]=0;

        }
        else if(ch != -1)
        {
            wdeleteln(pWin);
            break;
        }
    }
    return STATUS_ERROR;
}

Status_t InputStr(WINDOW *pWin, char * str)
{
    int n=0;

    for(;;)
    {
        int ch = wgetch(pWin);
        if(ch == '\n')
        {
            return STATUS_OK;
        }
        else if(ch != -1)
        {
            waddch(pWin, ch);
            str[n++]=(char)ch;
            str[n]=0;
        }
    }
    return STATUS_ERROR;
}

Status_t InputIPv4Address(WINDOW *pWin, IPv4Address & ip)
{
    int n=0;
    char str[IPV4_MAX_STR_LEN]={0};

    for(;;)
    {
        int ch = toupper(wgetch(pWin));
        if(ch == '\n')
        {
            ip.FromString(str);
            return STATUS_OK;
        }
        else if((ch >= '0' && ch <= '9' ) || ch == '.')
        {
            waddch(pWin, ch);
            str[n++]=(char)ch;
            str[n]=0;

        }
        else if(ch != -1)
        {
            wdeleteln(pWin);
            break;
        }
    }
    return STATUS_ERROR;
}

Status_t InputS32(WINDOW *pWin, int32_t *pNum)
{
    int n=0;
    char str[10]={0};

    for(;;)
    {
        int ch = toupper(wgetch(pWin));
        if(ch == '\n')
        {
            long val = strtol(str, NULL, 0);
            if((val != LONG_MIN) && (val != LONG_MAX))
            {
                *pNum = (int32_t) val;
                return STATUS_OK;
            }
            
        }
        else if(ch >= '0' && ch <= '9' )
        {
            waddch(pWin, ch);
            str[n++]=(char)ch;
            str[n]=0;

        }
        else if(ch != -1)
        {
            wdeleteln(pWin);
            break;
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