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
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 * 
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 ******************************************************************************/

 #if !defined(PKT_TRANSMIT_DATA_H)
 #define PKT_TRANSMIT_DATA_H
 

#include <string>
#include <vector>
#include "pkt_data.h"

 class PktTransmitData: public PktData
 {
    std::string m_name;
    uint32_t m_periodUS;
    uint32_t m_noThreads;

    public:
    PktTransmitData();
    PktTransmitData(std::string name, uint32_t periodUS, uint32_t noThreads);
    
    std::string Name(void);
    uint32_t PeriodUS(void);
    uint32_t NoThreads(void);

 };
 
 #endif // PKT_TRANSMIT_DATA_H
 