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

#include "colors.h"
#include <string>

Color_t StringToColor(const std::string &colorStr)
{
    if (colorStr == "black")
    {
        return ColorBlack;
    }
    else if (colorStr == "red")
    {
        return ColorRed;
    }
    else if (colorStr == "green")
    {
        return ColorGreen;
    }
    else if (colorStr == "yellow")
    {
        return ColorYellow;
    }
    else if (colorStr == "blue")
    {
        return ColorBlue;
    }
    else if (colorStr == "magenta")
    {
        return ColorMagenta;
    }
    else if (colorStr == "cyan")
    {
        return ColorCyan;
    }
    else if (colorStr == "white")
    {
        return ColorWhite;
    }

    else if (colorStr == "bright-black")
    {
        return ColorBrightBlack;
    }
    else if (colorStr == "bright-red")
    {
        return ColorBrightRed;
    }
    else if (colorStr == "bright-green")
    {
        return ColorBrightGreen;
    }
    else if (colorStr == "bright-yellow")
    {
        return ColorBrightYellow;
    }
    else if (colorStr == "bright-blue")
    {
        return ColorBrightBlue;
    }
    else if (colorStr == "bright-magenta")
    {
        return ColorBrightMagenta;
    }
    else if (colorStr == "bright-cyan")
    {
        return ColorBrightCyan;
    }
    else if (colorStr == "bright-white")
    {
        return ColorBrightWhite;
    }

    else
    {
        return ColorDefault;
    }
}

std::string ColorToString(Color_t color)
{
    switch (color)
    {
    case ColorBlack:
        return "black";
    case ColorRed:
        return "red";
    case ColorGreen:
        return "green";
    case ColorYellow:
        return "yellow";
    case ColorBlue:
        return "blue";
    case ColorMagenta:
        return "magenta";
    case ColorCyan:
        return "cyan";
    case ColorWhite:
        return "white";

    case ColorBrightBlack:
        return "bright-black";
    case ColorBrightRed:
        return "bright-red";
    case ColorBrightGreen:
        return "bright-green";
    case ColorBrightYellow:
        return "bright-yellow";
    case ColorBrightBlue:
        return "bright-blue";
    case ColorBrightMagenta:
        return "bright-magenta";
    case ColorBrightCyan:
        return "bright-cyan";
    case ColorBrightWhite:
        return "bright-white";

    default:
        return "default";
    }
}
