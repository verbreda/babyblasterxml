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

#ifndef PKT_PARSER_CFG_FORMAT_H
#define PKT_PARSER_CFG_FORMAT_H

#include "pkt_parser_cfg_format.h"
#include "pkt_parser_cfg_node.h"
#include <vector>

class PktParserCfgFormat : public PktParserCfgNode
{
    PktParserCfgNode *m_pStartNode;

  public:
    explicit PktParserCfgFormat(const std::string &name);

    inline PktParserCfgNode *Start(void) const
    {
        return m_pStartNode;
    }

    void SetStart(PktParserCfgNode *pStartNode)
    {
        m_pStartNode = pStartNode;
    }
};

class PktParserCfgFormats : public std::vector<PktParserCfgFormat *>
{
  public:
};

#endif