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

#ifndef PKT_PARSER_CFG_DECISION_H
#define PKT_PARSER_CFG_DECISION_H

#include "pkt_parser_cfg_field.h"
#include "pkt_parser_cfg_node.h"

#include <string>

class PktParserCfgDecision : public PktParserCfgNode
{
    std::string m_compareFieldStr;
    std::string m_compareValueStr;
    std::string m_trueNextStr;
    std::string m_falseNextStr;

    class PktParserCfgNode *m_pTrueNextNode;
    class PktParserCfgNode *m_pFalseNextNode;
    PktDataValue m_compareValue;

  public:
    PktParserCfgDecision(PktParserCfgFormat *pFormat,
        const std::string &name,
        const std::string &compareFieldStr,
        const std::string &compareValueStr,
        const std::string &trueNextStr,
        const std::string &falseNextStr);

    inline PktParserCfgNode *TrueNext(void) const
    {
        return m_pTrueNextNode;
    }

    inline PktParserCfgNode *FalseNext(void) const
    {
        return m_pFalseNextNode;
    }

    inline const PktDataValue &CompareValue(void) const
    {
        return m_compareValue;
    }

    void SetTrueNext(PktParserCfgNode *pTrueNextNode);
    void SetFalseNext(PktParserCfgNode *pFalseNextNode);
    void SetCompareValue(PktDataValue pCompareValue);

    inline const std::string & TrueNextStr(void)
    {
        return m_trueNextStr;
    }

    inline const std::string & FalseNextStr(void) const
    {
        return m_falseNextStr;
    }

    inline const std::string & CompareFieldStr(void) const
    {
        return m_compareFieldStr;
    }

    inline const std::string & CompareValueStr(void) const
    {
        return m_compareValueStr;
    }

    void SetTrueNextStr(const std::string &trueNextStr);
    void SetFalseNextStr(const std::string &falseNextStr);
};

#endif