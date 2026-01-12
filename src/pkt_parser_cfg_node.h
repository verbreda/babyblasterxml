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
using namespace std;

#include "pkt_data.h"

#define MAC_ADDR_LEN_BITS (6*8)
#define IPV4_ADDR_LEN_BITS (4*8)
#define IPV6_ADDR_LEN_BITS (128)


class PktParserCfgNode
{
    PktParserCfgNode *m_pParent;

    string m_name;

    public:
    PktParserCfgNode(PktParserCfgNode *pParent, string name);
    virtual ~PktParserCfgNode() {}
    string Name(void);
    string ParentName(void);
    string FullName(void);
};


class PktParserCfgFormat: public PktParserCfgNode
{
    PktParserCfgNode *m_pStartNode;
    
    public:
    PktParserCfgFormat(string name);

    inline PktParserCfgNode * Start(void) { return m_pStartNode; }
    void SetStart(PktParserCfgNode * pStartNode) { m_pStartNode = pStartNode; }
};

class PktParserCfgFormats: public vector<PktParserCfgFormat*>
{
    public:

};

class PktParserCfgDecision: public PktParserCfgNode
{
    string m_compareFieldStr;
    string m_compareValueStr;
    string m_trueNextStr;
    string m_falseNextStr;

    class PktParserCfgNode *m_pTrueNextNode;
    class PktParserCfgNode *m_pFalseNextNode;
    PktDataValue m_compareValue;

    public:
      PktParserCfgDecision(PktParserCfgFormat *pFormat,
          string name,
          string compareFieldStr,
          string compareValueStr,
          string trueNextStr);
      inline PktParserCfgNode *TrueNext(void)
      {
          return m_pTrueNextNode; }
    inline PktParserCfgNode* FalseNext(void) { return m_pFalseNextNode; }
    inline const PktDataValue & CompareValue(void) { return m_compareValue; }
    
    void SetTrueNext(PktParserCfgNode *pTrueNextNode);
    void SetFalseNext(PktParserCfgNode *pFalseNextNode);
    void SetCompareValue(PktDataValue pCompareValue);

    inline string TrueNextStr(void) { return m_trueNextStr; }
    inline string FalseNextStr(void) { return m_falseNextStr; }
    inline string CompareFieldStr(void) { return m_compareFieldStr; }
    inline string CompareValueStr(void) { return m_compareValueStr; }
    
    void SetTrueNextStr(string trueNextStr);
    void SetFalseNextStr(string falseNextStr);

    
};



class PktParserCfgField: public PktParserCfgNode
{
    DataType_t m_dataType;
    DataFormat_t m_dataFormat;
    int m_lengthBits;
    string m_lengthString;
    string m_nextString;
    bool m_isHashed;
    Color_t m_color;
    
    PktParserCfgNode *m_pNextNode;
    PktParserCfgNode *m_pLengthNode;
    
    public:


        PktParserCfgField(
            PktParserCfgFormat *pFormat, 
            string name, 
            string dataType, 
            string dataFormat,
            bool isHashed,
            int lengthBits, 
            string nextString);

        PktParserCfgField(PktParserCfgFormat *pFormat,
            string name,
            string dataType,
            string dataFormat,
            bool isHashed,
            string lengthField,
            string nextString);

    inline bool IsHashed(void) { return m_isHashed; }
    inline enum DataType_t DataType(void) { return m_dataType; }
    inline enum DataFormat_t DataFormat(void) { return m_dataFormat; }
    int LengthBits(void);
    
    string NextString(void);
    void SetNextString(string nextString);

    void SetColor(Color_t color) { m_color = color; }
    Color_t Color(void) { return m_color; }
    
    inline PktParserCfgNode* Next(void) { return m_pNextNode; }
    inline PktParserCfgNode* LengthNode(void) { return m_pLengthNode; }
    PktParserCfgNode * SetNext(PktParserCfgNode *pNext);
    void SetLengthNode(PktParserCfgNode *pLengthNode);

    string LengthString(void) { return m_lengthString; };
};

#endif