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

#ifndef PKT_PARSER_H
#define PKT_PARSER_H

#include "pkt_parser_cfg.h"
#include "pkt_data.h"
#include <string>
using namespace std;

class PktParser
{

  public:
    static PktData * ParsePkt(PktParserCfg *pParser,
        uint32_t srcPortIdx,
        uint8_t *pRawPkt,
        uint32_t packetLen);

    static bool BitIsSet(const uint8_t *pRawPkt, uint32_t bitPos);
    static uint32_t ExtractBitsAsU32(const uint8_t *pRawPkt,
        uint32_t startBitPos,
        uint32_t noBits);
    

    static int32_t ExtractBitsAsS32(const uint8_t *pRawPkt,
        uint32_t startBitPos,
        uint32_t noBits);
};

#endif