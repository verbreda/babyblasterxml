/*
The MIT License (MIT)

Copyright (c) 2026 David Verbree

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

#ifndef COLORS_H
#define COLORS_H

#include <string>

#include <ncurses.h>

#define COLOR_BRIGHT         (1 << 3)

/* colors */
#define COLOR_BRIGHT_BLACK   (COLOR_BLACK | COLOR_BRIGHT)
#define COLOR_BRIGHT_RED     (COLOR_RED | COLOR_BRIGHT)
#define COLOR_BRIGHT_GREEN   (COLOR_GREEN | COLOR_BRIGHT)
#define COLOR_BRIGHT_YELLOW  (COLOR_YELLOW | COLOR_BRIGHT)
#define COLOR_BRIGHT_BLUE    (COLOR_BLUE | COLOR_BRIGHT)
#define COLOR_BRIGHT_MAGENTA (COLOR_MAGENTA | COLOR_BRIGHT)
#define COLOR_BRIGHT_CYAN    (COLOR_CYAN | COLOR_BRIGHT)
#define COLOR_BRIGHT_WHITE   (COLOR_WHITE | COLOR_BRIGHT)

enum Color_t
{
    ColorBlack = COLOR_BLACK,
    ColorRed = COLOR_RED,
    ColorGreen = COLOR_GREEN,
    ColorYellow = COLOR_YELLOW,
    ColorBlue = COLOR_BLUE,
    ColorMagenta = COLOR_MAGENTA,
    ColorCyan = COLOR_CYAN,
    ColorWhite = COLOR_WHITE,
    ColorBrightBlack = COLOR_BRIGHT_BLACK,
    ColorBrightRed = COLOR_BRIGHT_RED,
    ColorBrightGreen = COLOR_BRIGHT_GREEN,
    ColorBrightYellow = COLOR_BRIGHT_YELLOW,
    ColorBrightBlue = COLOR_BRIGHT_BLUE,
    ColorBrightMagenta = COLOR_BRIGHT_MAGENTA,
    ColorBrightCyan = COLOR_BRIGHT_CYAN,
    ColorBrightWhite = COLOR_BRIGHT_WHITE,
    ColorDefault = 0xff
};

Color_t StringToColor(const std::string &colorStr);
std::string ColorToString(Color_t color);

#endif // COLORS_H
