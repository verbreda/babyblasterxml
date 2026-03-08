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

 #if !defined(PKT_BUILDER_H_)
 #define PKT_BUILDER_H_

#include "common.h"
#include <ostream>

class PktParserCfg;
class PktParserCfgNode;
class PktData;

 class PktBuilder
 {
    uint8_t m_pktBuffer[ETH_MAX_PKT_LEN_B];
    uint32_t m_pktLengthBits;

    public:
    PktBuilder();
    void BuildPacket(PktParserCfg *pParser, PktData *pData);

    friend std::ostream& operator<<(std::ostream& os, const PktBuilder& pktBuilder);

    private:

    PktParserCfgNode * BuildFormatNode(PktParserCfgNode *pNode);
    PktParserCfgNode * BuildDecisionNode(PktParserCfgNode *pNode, PktData *pData);
    PktParserCfgNode * BuildFieldNode(PktParserCfgNode *pNode, PktData *pData);

 };

 #endif // PKT_BUILDER_H_

