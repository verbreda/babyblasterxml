/*******************************************************************************
 * MIT License
 *
 * Copyright (c) 2025 David Verbree
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in
 *all copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 ******************************************************************************/

#include "pkt_transmit_data.h"
#include <string>

PktTransmitData::PktTransmitData()
{
    m_name = "";
    m_periodUS = 1000000;
    m_noThreads = 1;
}

PktTransmitData::PktTransmitData(const std::string &name,
    uint32_t periodUS,
    uint32_t noThreads) :
    m_name(name),
    m_periodUS(periodUS),
    m_noThreads(noThreads)
{
}

std::string PktTransmitData::Name(void)
{
    return m_name;
}

uint32_t PktTransmitData::PeriodUS(void)
{
    return m_periodUS;
}

uint32_t PktTransmitData::NoThreads(void)
{
    return m_noThreads;
}