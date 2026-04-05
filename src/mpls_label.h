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

#ifndef MPLS_LABEL_H
#define MPLS_LABEL_H

#include "common.h"
#include <iostream>
#include <string>

class MplsLabel
{
  private:
    uint32_t m_label;      // 20 bits
    uint8_t m_exp;         // 3 bits
    bool m_sBottomOfStack; // 1 bit
    uint8_t m_ttl;         // 8 bits

  public:
    MplsLabel();
    MplsLabel(const MplsLabel &) = default;
    MplsLabel(uint32_t label, uint8_t exp, bool sBottomOfStack, uint8_t ttl);
    explicit MplsLabel(uint32_t rawValue);

    uint32_t Label()
    {
        return m_label;
    }

    uint8_t Exp()
    {
        return m_exp;
    }

    bool IsBottomOfStack()
    {
        return m_sBottomOfStack;
    }

    uint8_t TTL()
    {
        return m_ttl;
    }

    operator uint32_t() const;

    friend std::ostream &operator<<(std::ostream &os,
        const MplsLabel &mplsLabel);
};

#endif
