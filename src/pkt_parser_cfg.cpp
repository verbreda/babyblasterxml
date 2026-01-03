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

 
#include "pkt_parser_cfg.h"

#include <string>
#include <iostream>
#include <algorithm>
using namespace std;

#include <tinyxml2.h>
using namespace tinyxml2;

PktParserCfg::PktParserCfg()
{
    Clear();
}

void PktParserCfg::SetStart(PktParserCfgNode *pStartNode)
{
    m_pStartNode = pStartNode;
}


PktParserCfgFormat* PktParserCfg::ParseFormat(XMLElement *pFormatNode)
{
    const char * formatName;

    if(XML_SUCCESS != pFormatNode->QueryStringAttribute("name", &formatName))
    {
        cerr << "Format node missing name attribute" << endl;
        return NULL;
    }

    //cout << "Parsing format " << string(formatName) << endl;

    PktParserCfgFormat *pFormat = new PktParserCfgFormat(formatName);
    
    PktParserCfgField *pPrevField = NULL;
    PktParserCfgDecision *pPrevDecision = NULL;

    XMLElement * pChildNode = pFormatNode->FirstChildElement();

    m_allNodes.push_back(pFormat);


    while(pChildNode)
    {
        if(strcasecmp(pChildNode->Name(), "field") == 0)
        {
            PktParserCfgField *pNewField = ParseField(pFormat, pChildNode);
            if(pNewField == NULL)
            {
                return NULL;
            }

            if((pPrevField) && (pPrevField->NextString()==""))
            {
                pPrevField->SetNextString(pNewField->FullName());
            }

            if((pPrevDecision) && (pPrevDecision->FalseNextStr()==""))
            {
                pPrevDecision->SetFalseNextStr(pNewField->FullName());
            }

            if(pFormat->Start() == NULL)
            {
                pFormat->SetStart(pNewField);
            }

            pPrevField = pNewField;
            pPrevDecision = NULL;
            
            m_allNodes.push_back(pNewField);
        }
        else if(strcasecmp(pChildNode->Name(), "decision") == 0)
        {
            PktParserCfgDecision *pNewDecision = ParseDecision(pFormat, pChildNode);
            if(pNewDecision == NULL)
            {
                return NULL;
            }

            if((pPrevField) && (pPrevField->NextString()==""))
            {
                pPrevField->SetNextString(pNewDecision->FullName());
            }

            if((pPrevDecision) && (pPrevDecision->FalseNextStr()==""))
            {
                pPrevDecision->SetFalseNextStr(pNewDecision->FullName());
            }

            if(pFormat->Start() == NULL)
            {
                pFormat->SetStart(pNewDecision);
            }

            pPrevField = NULL;
            pPrevDecision = pNewDecision;

            m_allNodes.push_back(pNewDecision);
        }
        else
        {
            cerr << "Error: invalid element type -- " << pChildNode->Name() << endl;
            return NULL;
        }

        pChildNode = pChildNode->NextSiblingElement();
    }

    m_formats.push_back(pFormat);
    if(m_pStartNode == NULL)
    {
        m_pStartNode = pFormat;
    }

    return pFormat;

}

PktParserCfgField* PktParserCfg::ParseField(PktParserCfgFormat *pFormat, XMLElement *pNode)
{
    const char * nodeName = NULL;
    const char * nodeFormat = NULL;
    const char * nodeType = NULL;
    const char * nodeColor = NULL;
    unsigned int lengthBits = 0;
    unsigned int lengthBytes = 0;
    const char * nodeNext = NULL;
    const char * lengthField = NULL;
    const char * hashed = NULL;

    PktParserCfgField *pNewField = NULL;

    nodeName = pNode->Attribute("name");
    if(!nodeName)
    {
        cerr << "ERROR: node missing name attribute" << endl;
        return NULL;
    }

    nodeType = pNode->Attribute("type");
    if(!nodeType)
    {
        cerr << string(pNode->Name()) << "ERROR: node missing type attribute" << endl;
        return NULL;
    }

    nodeFormat = pNode->Attribute("format");
    if(!nodeFormat)
    {
        nodeFormat = "default";
    }
   
    lengthField = pNode->Attribute("lengthField");

    if(lengthField != NULL)
    {

    }
    else if(XML_SUCCESS == pNode->QueryUnsignedAttribute ("lengthBytes", &lengthBytes))
    {
        lengthBits = lengthBytes * 8;
    }
    else if(XML_SUCCESS == pNode->QueryUnsignedAttribute ("lengthBits", &lengthBits))
    {

    }
    else
    {
        cout << "WARNING: " << string(pNode->Name()) << " node missing lengthBytes, lengthBits, or lengthField attribute" << endl <<
        "Will default to remaining length of packet" << endl;
    }

    hashed = pNode->Attribute("hash");
    bool isHashed = (hashed) ? stringToBool(string(hashed)) : false;



    //optional -- ignore error
    nodeNext = pNode->Attribute("next");

    string nodeNextString = "";
    if(nodeNext != NULL)
    {
        nodeNextString = string(nodeNext);
    }

    if(lengthField == NULL)
    {
        pNewField = new PktParserCfgField(pFormat, nodeName, nodeType, nodeFormat, isHashed, lengthBits, nodeNextString);
    }
    else
    {
        pNewField = new PktParserCfgField(pFormat, nodeName, nodeType, nodeFormat, isHashed, lengthField, nodeNextString);
    }

    nodeColor = pNode->Attribute("color");
    if(nodeColor)
    {
        Color_t color = ColorFromConfigString(string(nodeColor));
        pNewField->SetColor(color);
    }

    
    cout << "\tAdded field " << string(nodeName) << endl;

    return pNewField;
}

Color_t PktParserCfg::ColorFromConfigString(string colorStr)
{
    std::transform(colorStr.begin(), colorStr.end(), colorStr.begin(),
        [](unsigned char c){ return std::tolower(c); });

    if(colorStr == "black")
    {
        return ColorBlack;
    }
    else if(colorStr == "red")
    {
        return ColorRed;
    }
    else if(colorStr == "green")
    {
        return ColorGreen;
    }
    else if(colorStr == "blue")
    {
        return ColorBlue;
    }
    else if(colorStr == "yellow")
    {
        return ColorYellow;
    }
    else if(colorStr == "magenta")
    {
        return ColorMagenta;
    }
    else if(colorStr == "cyan")
    {
        return ColorCyan;
    }
    else if(colorStr == "white")
    {
        return ColorWhite;
    }
    else if(colorStr == "default")
    {
        return ColorDefault;
    }
    else if(colorStr == "bright-black")
    {
        return ColorBrightBlack;
    }
    else if(colorStr == "bright-red")
    {
        return ColorBrightRed;
    }
    else if(colorStr == "bright-green")
    {
        return ColorBrightGreen;
    }
    else if(colorStr == "bright-blue")
    {
        return ColorBrightBlue;
    }
    else if(colorStr == "bright-yellow")
    {
        return ColorBrightYellow;
    }
    else if(colorStr == "bright-magenta")
    {
        return ColorBrightMagenta;
    }
    else if(colorStr == "bright-cyan")
    {
        return ColorBrightCyan;
    }
    else if(colorStr == "bright-white")
    {
        return ColorBrightWhite;
    }
    else if(colorStr == "bold-black")
    {
        return ColorBoldBlack;
    }
    else if(colorStr == "bold-red")
    {
        return ColorBoldRed;
    }
    else if(colorStr == "bold-green")
    {
        return ColorBoldGreen;
    }
    else if(colorStr == "bold-blue")
    {
        return ColorBoldBlue;
    }
    else if(colorStr == "bold-yellow")
    {
        return ColorBoldYellow;
    }
    else if(colorStr == "bold-magenta")
    {
        return ColorBoldMagenta;
    }
    else if(colorStr == "bold-cyan")
    {
        return ColorBoldCyan;
    }
    else if(colorStr == "bold-white")
    {
        return ColorBoldWhite;
    }
    else
    {
        cerr << "WARNING: unknown color string " << colorStr << ", defaulting to no color" << endl;
        return ColorDefault;
    }
}


PktParserCfgDecision* PktParserCfg::ParseDecision(PktParserCfgFormat *pFormat, XMLElement *pNode)
{
    const char * nodeName = NULL;
    const char * compareFieldStr = NULL;
    const char * compareValueStr = NULL;
    const char * trueNext = NULL;
    
    PktParserCfgDecision *pNewDecision = NULL;

    nodeName = pNode->Attribute("name");
    if(!nodeName)
    {
        cerr << "ERROR: node missing name attribute" << endl;
        return NULL;
    }

    compareFieldStr = pNode->Attribute("compareField");
    compareValueStr = pNode->Attribute("compareValue");
    
    trueNext = pNode->Attribute("trueNext");
    string nodeNextString = "";
    if(trueNext != NULL)
    {
        nodeNextString = string(trueNext);
    }

    pNewDecision = new PktParserCfgDecision(pFormat, string(nodeName), string(compareFieldStr), string(compareValueStr), string(nodeNextString));

    cout << "\tAdded decision " << string(nodeName) << endl;

    return pNewDecision;
}


int PktParserCfg::LoadFile(string filePath)
{
    Clear();


    cout << "Loading config from " << filePath << endl;

    XMLDocument doc;
    XMLError xmlResult = doc.LoadFile(filePath.c_str());
    if(xmlResult != XML_SUCCESS)
    {
        doc.PrintError();
        return -1;
    }

    XMLElement *pRoot = doc.FirstChildElement( "root" );
    if(pRoot == 0)
    {
        cerr << "Could not find root node" << endl;
        return -1;
    }

    XMLElement *pFormatNode = pRoot->FirstChildElement( "format" );

    //For each format
    while(pFormatNode)
    {
        PktParserCfgFormat *pFormat = ParseFormat(pFormatNode);
        if(pFormat == NULL)
        {
            return -1;
        }

        pFormatNode = pFormatNode->NextSiblingElement("format");
    }

    return ProcessConfig();
}

int PktParserCfg::ProcessConfig(void)
{
    cout << "Processing config..." << endl;

    for(PktParserCfgNode * pNode : m_allNodes)
    {
        cout << "\t" << pNode->FullName() << endl;

        if([[maybe_unused]]PktParserCfgFormat* pFormat = dynamic_cast<PktParserCfgFormat*>(pNode))
        {
            //No processing needed
        }
        else if(PktParserCfgField* pFieldPtr = dynamic_cast<PktParserCfgField*>(pNode))
        {
            if(pFieldPtr->NextString() == "DONE")
            {
                pFieldPtr->SetNext(NULL);
            }
            else if(pFieldPtr->NextString() != "")
            {
                PktParserCfgNode * pNextNode = FindNodeByName(pFieldPtr->NextString());
                if(pNextNode)
                {
                    pFieldPtr->SetNext(pNextNode);
                    cout << "\t\tLinked next node to " << pFieldPtr->NextString() << endl;
                }
                else
                {
                    cerr << "ERROR could not find field next node named " << pFieldPtr->NextString() << endl;
                    return -1;
                }
            }
            else
            {
                cout << "WARNING: field " << pFieldPtr->FullName() << 
                " has no implicit or explicit next node defined. Processing will stop here" << endl;
            }


            if(pFieldPtr->LengthString() != "")
            {
                //Make sure the node exists
                PktParserCfgNode * pLengthNode = FindNodeByName(pFieldPtr->LengthString());
                if(!pLengthNode)
                {
                    cerr << "ERROR could not find length node named " << pFieldPtr->LengthString() << endl;
                    return -1;
                }

                pFieldPtr->SetLengthNode(pLengthNode);
            }
        }
        else if(PktParserCfgDecision* pDecisionPtr = dynamic_cast<PktParserCfgDecision*>(pNode))
        {
            if(pDecisionPtr->TrueNextStr() == "DONE")
            {
                pDecisionPtr->SetTrueNext(NULL);
            }
            else if(pDecisionPtr->TrueNextStr() != "")
            {
                PktParserCfgNode * pTrueNextNode = FindNodeByName(pDecisionPtr->TrueNextStr());
                if(pTrueNextNode)
                {
                    pDecisionPtr->SetTrueNext(pTrueNextNode);
                    cout << "\t\tLinked true next node to " << pDecisionPtr->TrueNextStr() << endl;
                }
                else
                {
                    cerr << "ERROR could not find decision true next node named " << pDecisionPtr->TrueNextStr() << endl;
                    return -1;
                }
            }
            else
            {
                cout << "WARNING: decision " << pDecisionPtr->FullName() << 
                " has no true next node defined. Processing will stop here." << endl;
            }

            if(pDecisionPtr->FalseNextStr() == "DONE")
            {
                pDecisionPtr->SetFalseNext(NULL);
            }
            else if(pDecisionPtr->FalseNextStr() != "")
            {
                PktParserCfgNode * pFalseNextNode = FindNodeByName(pDecisionPtr->FalseNextStr());
                if(pFalseNextNode)
                {
                    pDecisionPtr->SetFalseNext(pFalseNextNode);
                    cout << "\t\tLinked false next node to " << pDecisionPtr->FalseNextStr() << endl;
                }
                else
                {
                    cerr << "ERROR could not find decision false next node named " << pDecisionPtr->FalseNextStr() << endl;
                    return -1;
                }
            }
            else
            {
                cout << "WARNING: decision " << pDecisionPtr->FullName() << 
                " has no implicit or explicit false next node defined. Processing will stop here." << endl;
            }

            if(pDecisionPtr->CompareFieldStr() != "")
            {
                PktParserCfgNode * pCompareFieldNode = FindNodeByName(pDecisionPtr->CompareFieldStr());
                if(!pCompareFieldNode)
                {
                    cerr << "ERROR could not find decision compare field node named " << pDecisionPtr->CompareFieldStr() << endl;
                    return -1;
                }


                PktParserCfgField* pFieldPtr = dynamic_cast<PktParserCfgField*>(pCompareFieldNode);
                if(pFieldPtr != NULL)
                {
                    switch(pFieldPtr->DataType())
                    {
                        case DataTypeUnsigned:
                        pDecisionPtr->SetCompareValue(PktDataValue((uint32_t)stoul(pDecisionPtr->CompareValueStr(),nullptr, 0)));
                        break;

                        case DataTypeInteger:
                        pDecisionPtr->SetCompareValue((int32_t)stol(pDecisionPtr->CompareValueStr(),nullptr, 0));
                        break;

                        case DataTypeMacAddr:
                        {
                            MACAddress macTmp;
                            macTmp.FromString(pDecisionPtr->CompareValueStr().c_str());
                            pDecisionPtr->SetCompareValue(macTmp);
                        }
                        break;

                        case DataTypeIpv4Addr:
                        {
                            IPv4Address ipTmp;
                            ipTmp.FromString(pDecisionPtr->CompareValueStr().c_str());
                            pDecisionPtr->SetCompareValue(ipTmp);
                        }
                        break;

                        default:
                        cerr << "Comparison against data type not yet supported" << endl;
                        return -1;
                        break;
                    };
                }
                else
                {
                    cerr << "ERROR: invalid compare field " << pDecisionPtr->CompareFieldStr() << endl;
                    return -1;
                }
            }
            else
            {
                cout << "WARNING: decision " << pDecisionPtr->FullName() << 
                " has no compare field defined." << endl;
                return -1;
            }
        }
    }
    return 0;
}


PktParserCfgNode * PktParserCfg::FindNodeByName(string name)
{
    for(PktParserCfgNode * pNode : m_allNodes)
    {
        if(pNode->FullName() == name)
        {
            return pNode;
        }
    }

    return NULL;
}

void PktParserCfg::Clear(void)
{
    
    for(PktParserCfgNode *it: m_allNodes)
    {
        delete it;
    }
    m_allNodes.clear();

    m_formats.clear();
    m_pStartNode = NULL;

}

PktParserCfg::~PktParserCfg()
{
    Clear();
}