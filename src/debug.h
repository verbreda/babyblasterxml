/*
The MIT License (MIT)

Copyright (c) 2019 David Verbree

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


/**
 * @file debug.h
 * @brief Routines and constants for debug purposes
 * 
 */

#ifndef _DEBUG_H_
#define _DEBUG_H_

#include "common.h"
#include "ncurses.h"

/** ANSI color codes for pretty printing output */
#define ANSI_COLOR_BLACK   "\x1b[30m"
#define ANSI_COLOR_DARK_RED     "\x1b[31m"
#define ANSI_COLOR_DARK_GREEN   "\x1b[32m"
#define ANSI_COLOR_DARK_YELLOW  "\x1b[33m"
#define ANSI_COLOR_DARK_BLUE    "\x1b[34m"
#define ANSI_COLOR_DARK_MAGENTA "\x1b[35m"
#define ANSI_COLOR_DARK_CYAN    "\x1b[36m"
#define ANSI_COLOR_LIGHT_GRAY   "\x1b[37m"

#define ANSI_COLOR_GRAY   "\x1b[30;1m"
#define ANSI_COLOR_BRIGHT_RED     "\x1b[31;1m"
#define ANSI_COLOR_BRIGHT_GREEN   "\x1b[32;1m"
#define ANSI_COLOR_BRIGHT_YELLOW  "\x1b[33;1m"
#define ANSI_COLOR_BRIGHT_BLUE    "\x1b[34;1m"
#define ANSI_COLOR_BRIGHT_MAGENTA "\x1b[35;1m"
#define ANSI_COLOR_BRIGHT_CYAN    "\x1b[36;1m"
#define ANSI_COLOR_BRIGHT_WHITE   "\x1b[37;1m"

#define ANSI_COLOR_DARK_GRAY   "\x1b[30;1m"
#define ANSI_COLOR_RED     "\x1b[31;1m"
#define ANSI_COLOR_GREEN   "\x1b[32;1m"
#define ANSI_COLOR_YELLOW  "\x1b[33;1m"
#define ANSI_COLOR_BLUE    "\x1b[34;1m"
#define ANSI_COLOR_MAGENTA "\x1b[35;1m"
#define ANSI_COLOR_CYAN    "\x1b[36;1m"
#define ANSI_COLOR_WHITE   "\x1b[37;1m"

#define ANSI_COLOR_RESET   "\x1b[0m"


/**
 *  @brief Print a nicely formatted hex+ASCII dump of memory
 *
 *  @param [in] addr Pointer to buffer to dump
 *  @param [in] len Number of bytes to dump
 */
void DebugPrintMem(WINDOW *win, int startCol, const void * const addr, uint32_t len);


#endif
