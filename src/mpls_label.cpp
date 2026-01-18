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

#include "mpls_label.h"

MplsLabel::MplsLabel(): m_label(0),
    m_exp(0),
    m_sBottomOfStack(false),
    m_ttl(0)
{

}
MplsLabel::MplsLabel(uint32_t label, uint8_t exp, bool sBottomOfStack, uint8_t ttl): 
        m_label(label), m_exp(exp), m_sBottomOfStack(sBottomOfStack), m_ttl(ttl)
{

}
MplsLabel::MplsLabel(uint32_t rawValue)
{
    m_label         = (rawValue >> 12) & 0xFFFFF; // 20 bits
    m_exp           = (rawValue >> 9) & 0x7;      // 3 bits
    m_sBottomOfStack= (rawValue >> 8) & 0x1;      // 1 bit
    m_ttl           = rawValue & 0xFF;            // 8 bits
}

std::ostream& operator<<(std::ostream& os, const MplsLabel& mplsLabel)
{
    os << "MPLS Label: " << mplsLabel.m_label
       << ", EXP: " << static_cast<uint32_t>(mplsLabel.m_exp)
       << ", S Bottom of Stack: " << (mplsLabel.m_sBottomOfStack ? "true" : "false")
       << ", TTL: " << static_cast<uint32_t>(mplsLabel.m_ttl);
    return os;
}


MplsLabel::operator uint32_t() const
{
    uint32_t rawValue = 0;
    rawValue |= (m_label & 0xFFFFF) << 12;          // 20 bits
    rawValue |= (m_exp & 0x7) << 9;                  // 3 bits
    rawValue |= (m_sBottomOfStack ? 1 : 0) << 8;     // 1 bit
    rawValue |= (m_ttl & 0xFF);                      // 8 bits
    return rawValue;
}