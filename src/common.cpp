/*
  Copyright 2021-2022 David A. Verbree (david@verbree.org)

  Permission is hereby granted, free of charge, to any person obtaining a copy
  of this software and associated documentation files (the "Software"), to deal
  in the Software without restriction, including without limitation the rights
  to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
  copies of the Software, and to permit persons to whom the Software is
  furnished to do so, subject to the following conditions:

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

#include "common.h"
#include <time.h>

#include <algorithm>
#include <cctype>
#include <iomanip>
#include <string>

uint64_t getTimeUS()
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);

    uint64_t timeInUS =
        (uint64_t)ts.tv_sec * 1000000ull + ((uint64_t)ts.tv_nsec / 1000ull);
    return timeInUS;
}

bool stringToBool(std::string const &s)
{
    // Convert to lowercase for case-insensitive comparison
    std::string lower_s = s;
    std::transform(lower_s.begin(),
        lower_s.end(),
        lower_s.begin(),
        [](unsigned char c) { return static_cast<char>(std::tolower(c)); });

    if (lower_s == "true" || lower_s == "1")
    {
        return true;
    }
    else if (lower_s == "false" || lower_s == "0")
    {
        return false;
    }
    // Handle invalid input (throw exception, return default, etc.)
    // For this example, we return false for any other input.
    return false;
}

bool BitIsSet(const uint8_t *pRawPkt, uint32_t bitPos)
{
    uint32_t byteOffset = bitPos / 8;
    uint32_t bitOffset = bitPos % 8;
    uint8_t byteValue = pRawPkt[byteOffset];
    uint8_t bitValue = byteValue >> (7 - bitOffset);
    return ((0x1 & bitValue) == 0x1);
}

void BitSet(uint8_t *pRawPkt, uint32_t bitPos)
{
    uint32_t byteOffset = bitPos / 8;
    uint32_t bitOffset = bitPos % 8;

    pRawPkt[byteOffset] |= (1 << (7 - bitOffset));
}

void BitClr(uint8_t *pRawPkt, uint32_t bitPos)
{
    uint32_t byteOffset = bitPos / 8;
    uint32_t bitOffset = bitPos % 8;

    pRawPkt[byteOffset] &= ~(1 << (7 - bitOffset));
}

int BitCompare(const uint8_t *pBuf1,
    uint32_t bitOffset1,
    const uint8_t *pBuf2,
    uint32_t bitOffset2,
    uint32_t bitCount)
{
    for (uint32_t bitOff = 0; bitOff < bitCount; bitOff++)
    {
        if ((BitIsSet(pBuf1, bitOffset1 + bitOff)) &&
            (!BitIsSet(pBuf2, bitOffset2 + bitOff)))
        {
            return 1;
        }
        else if ((!BitIsSet(pBuf1, bitOffset1 + bitOff)) &&
            (BitIsSet(pBuf2, bitOffset2 + bitOff)))
        {
            return -1;
        }
    }
    return 0;
}

std::ostream &HexDump(const uint8_t *pPtr, uint32_t lenBytes, std::ostream &os)
{
    const std::ios_base::fmtflags savedFlags = os.flags();
    const char savedFill = os.fill();

    uint32_t displayMaxBytes = ((lenBytes + 15) / 16) * 16;

    bool showAscii = false;
    const bool showOffset = false;

    os << std::endl;

    for (uint32_t i = 0; i < displayMaxBytes; i++)
    {
        if (showOffset)
        {
            if (i % 16 == 0)
            {
                os << std::hex << std::noshowbase << std::setw(8)
                   << std::setfill('0') << i << ":  ";
            }
        }

        if (i < lenBytes)
        {
            char tmpStr[8];
            std::sprintf(tmpStr, "%02x ", pPtr[i]);
            os << tmpStr;
        }
        else
        {
            os << "   ";
        }

        if ((i + 1) % 16 == 0)
        {
            if (showAscii)
            {
                os << "  ";
                for (uint32_t j = i - 15; j <= i; j++)
                {
                    if (j < lenBytes)
                    {
                        if (std::isprint(pPtr[j]))
                        {
                            os << (char)pPtr[j];
                        }
                        else
                        {
                            os << ".";
                        }
                    }
                    else
                    {
                        os << " ";
                    }
                }
            }

            if (i != (displayMaxBytes - 1))
            {
                os << std::endl;
            }
        }
    }
    os << std::endl;
    os.flags(savedFlags);
    os.fill(savedFill);
    return os;
}

std::ostream &HexLine(const uint8_t *pPtr, uint32_t lenBytes, std::ostream &os)
{
    for (uint32_t i = 0; i < lenBytes; i++)
    {
        char tmpStr[8];
        std::sprintf(tmpStr, "%02x ", pPtr[i]);
        os << tmpStr;
    }
    return os;
}

void strRemoveNonHex(std::string &str)
{
    // Erase-remove idiom
    str.erase(std::remove_if(str.begin(),
                  str.end(),
                  [](unsigned char c) { return !std::isxdigit(c); }),
        str.end());
}

void strRemoveHexPrefix(std::string &str)
{
    size_t pos = 0;
    while ((pos < str.size()) &&
        std::isspace(static_cast<unsigned char>(str[pos])))
    {
        ++pos;
    }

    if (((pos + 1) < str.size()) && (str[pos] == '0') &&
        ((str[pos + 1] == 'x') || (str[pos + 1] == 'X')))
    {
        str.erase(pos, 2);
    }
}

bool ends_with(std::string_view str, std::string_view suffix)
{
    return str.size() >= suffix.size() &&
        str.compare(str.size() - suffix.size(), suffix.size(), suffix) == 0;
}

void replaceAll(std::string &str,
    const std::string &from,
    const std::string &to)
{
    if (from.empty())
    {
        return;
    }
    size_t start_pos = 0;
    while ((start_pos = str.find(from, start_pos)) != std::string::npos)
    {
        str.replace(start_pos, from.length(), to);
        // Advance our position in the string past the replacement
        start_pos += to.length();
    }
}

#include <regex>

void removeSubscripts(std::string &str)
{
    static const std::regex subscripts("\\[[0-9]+\\]");
    str = std::regex_replace(str, subscripts, "");
}


Align StrToAlign(const std::string &str)
{
    if (str == "center")
    {
        return AlignCenter;
    }
    else if (str == "left")
    {
        return AlignLeft;
    }
    else if (str == "right")
    {
        return AlignRight;
    }
    else
    {
        return AlignCenter;
    }
}
