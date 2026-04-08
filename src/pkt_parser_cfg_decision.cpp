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

#include "pkt_parser_cfg_decision.h"
#include <string_view>

PktParserCfgDecision::PktParserCfgDecision(PktParserCfgFormat *pFormat,
    const std::string &name,
    const std::string &compareFieldStr,
    const std::string &compareValueStr,
    const std::string &trueNextStr,
    const std::string &falseNextStr) :
    PktParserCfgNode(pFormat, PktParserCfgNodeTypeDecision, name),
    m_compareFieldStr(compareFieldStr),
    m_compareValueStr(compareValueStr),
    m_trueNextStr(trueNextStr),
    m_falseNextStr(falseNextStr),
    m_pTrueNextNode(nullptr),
    m_pFalseNextNode(nullptr),
    m_compareValue()
{
}

void PktParserCfgDecision::SetTrueNext(class PktParserCfgNode *pTrueNextNode)
{
    m_pTrueNextNode = pTrueNextNode;
}

void PktParserCfgDecision::SetFalseNext(class PktParserCfgNode *pFalseNextNode)
{
    m_pFalseNextNode = pFalseNextNode;
}

void PktParserCfgDecision::SetCompareValue(PktDataValue pCompareValue)
{
    m_compareValue = pCompareValue;
}

void PktParserCfgDecision::SetTrueNextStr(const std::string &trueNextStr)
{
    m_trueNextStr = trueNextStr;
}

void PktParserCfgDecision::SetFalseNextStr(const std::string &falseNextStr)
{
    m_falseNextStr = falseNextStr;
}
