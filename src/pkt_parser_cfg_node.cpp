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

#include "pkt_parser_cfg_node.h"

PktParserCfgNode::PktParserCfgNode(PktParserCfgNode *pParent, std::string name) : m_pParent(pParent), m_name(name)
{
}

PktParserCfgFormat::PktParserCfgFormat(std::string name) : PktParserCfgNode(NULL, name)
{
    m_pStartNode = NULL;
}

std::string PktParserCfgNode::ParentName(void)
{
    std::string retval = "";
    if (m_pParent != NULL)
    {
        retval = m_pParent->Name();
    }
    return retval;
}

std::string PktParserCfgNode::Name(void)
{
    return m_name;
}

std::string PktParserCfgNode::FullName(void)
{
    if (ParentName() == "")
    {
        return Name();
    }
    else
    {
        return ParentName() + "." + Name();
    }
}

PktParserCfgField::PktParserCfgField(
    PktParserCfgFormat *pFormat,
    std::string name,
    std::string dataType,
    std::string dataFormat,
    bool isHashed,
    int lengthBits,
    std::string nextString) :
    PktParserCfgNode(pFormat, name)
{
    m_dataType = DataTypeFromString(dataType);
    m_dataFormat = DataFormatFromString(dataFormat);
    if(m_dataFormat == DataFormatUnknown)
    {
        m_dataFormat = DataFormatFromString(dataFormat);
    }
    m_isHashed = isHashed;
    m_lengthBits = lengthBits;
    m_lengthString = "";
    m_nextString = nextString;
}

PktParserCfgField::PktParserCfgField(
PktParserCfgFormat *pFormat,
    std::string name,
    std::string dataType,
    std::string dataFormat,
    bool isHashed,
    std::string lengthField,
    std::string nextString) :
    PktParserCfgNode(pFormat, name)
{
    m_dataType = DataTypeFromString(dataType);
    m_dataFormat = DataFormatFromString(dataFormat);
    if(m_dataFormat == DataFormatUnknown)
    {
        m_dataFormat = DataFormatFromString(dataFormat);
    }
    m_isHashed = isHashed;
    m_lengthBits = 0;
    m_lengthString = lengthField;
    m_nextString = nextString;
}

std::string PktParserCfgField::NextString(void)
{
    return m_nextString;
}

void PktParserCfgField::SetNextString(std::string nextString)
{
    m_nextString = nextString;
}

PktParserCfgNode *PktParserCfgField::SetNext(PktParserCfgNode *pNext)
{
    m_pNextNode = pNext;
    return pNext;
}


void PktParserCfgField::SetLengthNode(PktParserCfgNode *pLengthNode)
{
    m_pLengthNode = pLengthNode;
}


int PktParserCfgField::LengthBits(void)
{
    return m_lengthBits;
}

PktParserCfgDecision::PktParserCfgDecision(PktParserCfgFormat *pFormat,
    std::string name,
    std::string compareFieldStr,
    std::string compareValueStr,
    std::string trueNextStr,
    std::string falseNextStr) :
    PktParserCfgNode(pFormat, name),
    m_compareFieldStr(compareFieldStr),
    m_compareValueStr(compareValueStr),
    m_trueNextStr(trueNextStr),
    m_falseNextStr(falseNextStr)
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

void PktParserCfgDecision::SetTrueNextStr(std::string trueNextStr)
{
    m_trueNextStr = trueNextStr;
}

void PktParserCfgDecision::SetFalseNextStr(std::string falseNextStr)
{
    m_falseNextStr = falseNextStr;
}

void PktParserCfgField::SetDefaultValue(std::string defaultValueStr)
{
    m_defaultValue=PktDataValue(m_dataType, m_dataFormat, LengthBits());
    if(0 != m_defaultValue.FromString(defaultValueStr))
    {
        std::cerr << "ERROR: could not parse default value " << defaultValueStr <<
        " for field " << FullName() << std::endl;
    }
}