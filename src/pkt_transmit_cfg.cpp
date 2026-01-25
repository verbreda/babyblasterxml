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


#include <pkt_transmit_cfg.h>
#include <pkt_transmit_data.h>
#include <iostream>
#include <tinyxml2.h>
#include <algorithm>
using namespace tinyxml2;



 PktTransmitCfg::PktTransmitCfg()
 {

 }

 PktTransmitCfg::~PktTransmitCfg()
{
    
}


void removeNonHex(std::string& str) {
    // Erase-remove idiom
    str.erase(std::remove_if(str.begin(), str.end(), [](unsigned char c) {
        return !std::isxdigit(c);
    }), str.end());
}

int PktTransmitCfg::LoadFile(PktParserCfg *pParserCfg, std::string filePath)
{
    // std::cout << "Loading transmit config from " << filePath << std::endl;

    XMLDocument doc;
    XMLError xmlResult = doc.LoadFile(filePath.c_str());
    if(xmlResult != XML_SUCCESS)
    {
        doc.PrintError();
        return -1;
    }

    XMLElement *pTransmitNode = doc.FirstChildElement( "transmit" );
    while(pTransmitNode)
    {
        const char *pName = pTransmitNode->Attribute("name");
        uint32_t periodUS = pTransmitNode->UnsignedAttribute("period");
        uint32_t noThreads = pTransmitNode->UnsignedAttribute("threads");

        if(pName == NULL)
        {
            std::cout << "Transmit config missing name attribute " << std::endl;
            return 1;
        }
        else
        {
            std::cout << "Parsing transmit config " << std::string(pName) << std::endl;
        }

        PktTransmitData *pPktTxData = new PktTransmitData(std::string(pName), periodUS, noThreads);

        XMLElement *pFieldNode = pTransmitNode->FirstChildElement( "field" );
        while(pFieldNode)
        {
            const char *pFieldName = pFieldNode->Attribute("name");
            
            if(pFieldName == NULL)
            {
                std::cout << "Transmit config field name attribute not found" << std::endl;
                return 1;
            }

            std::string fieldNameStr = std::string(pFieldName);

            PktParserCfgNode *pNode = pParserCfg->FindNodeByName(fieldNameStr);
            if(pNode == NULL)
            {
                std::cout << "Field " << fieldNameStr << " not found" << std::endl;
                return 1;
            }
            
            std::cout << "Found node " << fieldNameStr << std::endl;

            const char *pFieldValue = pFieldNode->Attribute("value");
            if(pFieldValue == NULL)
            {
                pFieldValue = pFieldNode->GetText();
            }
            
            if(pFieldValue == NULL)
            {
                std::cout << "Transmit config field value attribute not found" << std::endl;
                return 1;
            }

            std::string fieldValueStr = std::string(pFieldValue);
            
            if(PktParserCfgField* pFieldPtr = dynamic_cast<PktParserCfgField*>(pNode))
            {
                switch(pFieldPtr->DataType())
                {
                    case DataTypeMacAddr:
                    {
                        MACAddress macAddress;
                        if(STATUS_OK == macAddress.FromString(pFieldName))
                        {
                            PktDataValue *pValue = new PktDataValue(macAddress);
                            pPktTxData->insert(KeyValuePair(fieldNameStr, pValue), false);
                        }
                    }
                    break;
                    case DataTypeIpv4Addr:
                    {
                        IPv4Address ipAddress;
                        if(STATUS_OK == ipAddress.FromString(pFieldName))
                        {
                            PktDataValue *pValue = new PktDataValue(ipAddress);
                            pPktTxData->insert(KeyValuePair(fieldNameStr, pValue), false);
                        }
                    }
                    break;
                    case DataTypeUnsigned:
                    {
                        uint32_t val = 0;
                        if(pFieldPtr->DataFormat() == DataFormatHex)
                        {
                            val = std::stoul(fieldValueStr, nullptr, 16);
                        }
                        else
                        {
                            val = std::stoul(fieldValueStr, nullptr, 10);
                        }

                        PktDataValue *pValue = new PktDataValue(val, pFieldPtr->DataFormat());
                        pPktTxData->insert(KeyValuePair(fieldNameStr, pValue), false);
                    }
                    break;
                    case DataTypeInteger:
                    {
                        int32_t val = 0;
                        if(pFieldPtr->DataFormat() == DataFormatHex)
                        {
                            val = std::stol(fieldValueStr, nullptr, 16);
                        }
                        else
                        {
                            val = std::stol(fieldValueStr, nullptr, 10);
                        }

                        PktDataValue *pValue = new PktDataValue(val, pFieldPtr->DataFormat());
                        pPktTxData->insert(KeyValuePair(fieldNameStr, pValue), false);
                    }
                    break;
                    case DataTypeByteArray:
                    {
                        removeNonHex(fieldValueStr);
                        
                        uint32_t lengthBytes = fieldValueStr.length() / 2;
                        uint32_t lengthBits = lengthBytes * 8;
                        uint8_t buffer[ETH_MAX_PKT_LEN_B];
                        for(uint32_t i = 0; i <lengthBytes; i++)
                        {
                            std::string hexByteStr = fieldValueStr.substr(i*2, 2);
                            
                            buffer[i] = std::stoul(hexByteStr);
                        }

                        PktDataValue *pValue = new PktDataValue(buffer, lengthBits);
                        pPktTxData->insert(KeyValuePair(fieldNameStr, pValue), false);
                    }
                    break;
                    default:
                    std::cerr << "Unsupported transmit format " << std::endl;
                    return 1;
                    break;
                };
            }
            else
            {
                std::cerr << "Unsupported transmit node type " << std::endl;
                return 1;
            }

            pFieldNode = pFieldNode->NextSiblingElement("field");
        }

        insert(std::pair(std::string(pName), pPktTxData));

        pTransmitNode = pTransmitNode->NextSiblingElement("transmit");
    }

    return 0;
}

void PktTransmitCfg::Clear(void)
{

}