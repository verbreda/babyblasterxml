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

#ifndef NODE_H
#define NODE_H

#include <string>
#include <string_view>
#include <vector>

#include "pkt_data.h"

#define MAC_ADDR_LEN_BITS (6*8)
#define IPV4_ADDR_LEN_BITS (4*8)
#define IPV6_ADDR_LEN_BITS (128)


class PktParserCfgNode
{
    PktParserCfgNode *m_pParent;

    std::string m_name;

    public:
    PktParserCfgNode(PktParserCfgNode *pParent, std::string name);
    virtual ~PktParserCfgNode() {}
    std::string Name(void);
    std::string ParentName(void);
    std::string FullName(void);
};


class PktParserCfgFormat: public PktParserCfgNode
{
    PktParserCfgNode *m_pStartNode;

    public:
    PktParserCfgFormat(std::string name);

    inline PktParserCfgNode * Start(void) { return m_pStartNode; }
    void SetStart(PktParserCfgNode * pStartNode) { m_pStartNode = pStartNode; }
};

class PktParserCfgFormats: public std::vector<PktParserCfgFormat*>
{
    public:

};

class PktParserCfgDecision: public PktParserCfgNode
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
          std::string name,
          std::string compareFieldStr,
          std::string compareValueStr,
          std::string trueNextStr,
          std::string falseNextStr);

      inline PktParserCfgNode *TrueNext(void)
      {
          return m_pTrueNextNode; }
    inline PktParserCfgNode* FalseNext(void) { return m_pFalseNextNode; }
    inline const PktDataValue & CompareValue(void) { return m_compareValue; }

    void SetTrueNext(PktParserCfgNode *pTrueNextNode);
    void SetFalseNext(PktParserCfgNode *pFalseNextNode);
    void SetCompareValue(PktDataValue pCompareValue);

    inline std::string TrueNextStr(void) { return m_trueNextStr; }
    inline std::string FalseNextStr(void) { return m_falseNextStr; }
    inline std::string CompareFieldStr(void) { return m_compareFieldStr; }
    inline std::string CompareValueStr(void) { return m_compareValueStr; }

    void SetTrueNextStr(std::string trueNextStr);
    void SetFalseNextStr(std::string falseNextStr);


};



class PktParserCfgField: public PktParserCfgNode
{
    DataType_t m_dataType;
    DataFormat_t m_dataFormat;
    int m_lengthBits;
    std::string m_lengthString;
    std::string m_nextString;
    bool m_isHashed;
    Color_t m_color;
    PktDataValue m_defaultValue;

    PktParserCfgNode *m_pNextNode;
    PktParserCfgNode *m_pLengthNode;

    public:


    PktParserCfgField(
        PktParserCfgFormat *pFormat,
        std::string name,
        std::string dataType,
        std::string dataFormat,
        bool isHashed,
        int lengthBits,
        std::string nextString);

    PktParserCfgField(PktParserCfgFormat *pFormat,
        std::string name,
        std::string dataType,
        std::string dataFormat,
        bool isHashed,
        std::string lengthField,
        std::string nextString);

    inline bool IsHashed(void) { return m_isHashed; }
    inline enum DataType_t DataType(void) { return m_dataType; }
    inline enum DataFormat_t DataFormat(void) { return m_dataFormat; }
    int LengthBits(void);

    std::string NextString(void);
    void SetNextString(std::string nextString);

    void SetColor(Color_t color) { m_color = color; }
    Color_t Color(void) { return m_color; }

    inline PktParserCfgNode* Next(void) { return m_pNextNode; }
    inline PktParserCfgNode* LengthNode(void) { return m_pLengthNode; }
    PktParserCfgNode * SetNext(PktParserCfgNode *pNext);
    void SetLengthNode(PktParserCfgNode *pLengthNode);

    std::string LengthString(void) { return m_lengthString; };

    void SetDefaultValue(std::string defaultValueStr);
    PktDataValue DefaultValue(void) { return m_defaultValue;  }
};

#endif