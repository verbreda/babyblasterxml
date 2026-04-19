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

#include <algorithm>
#include <iostream>
#include "pkt_transmit_cfg.h"
#include "pkt_data_value.h"
#include "tinyxml2.h"
using namespace tinyxml2;

PktTransmitCfg::PktTransmitCfg()
{
    m_name = "";
    m_periodUS = 1000000;
    m_packetLengthBits = 0;
}

PktTransmitCfg::~PktTransmitCfg()
{
}

int PktTransmitCfg::DeterminePacketLength(XMLDocument *pDoc)
{
    int packetLengthBits = 0;

    XMLElement *pTransmitNode = pDoc->FirstChildElement("transmit");
    while (pTransmitNode)
    {
        XMLElement *pFieldNode = pTransmitNode->FirstChildElement("field");
        while (pFieldNode)
        {
            const char *nodeName = NULL;
            const char *nodeType = NULL;
            const char *nodeFormat = NULL;
            unsigned int lengthBits = 0;
            unsigned int lengthBytes = 0;
            const char *nodeValue = NULL;

            nodeName = pFieldNode->Attribute("name");
            if (!nodeName)
            {
                std::cerr << "ERROR: node missing name attribute" << std::endl;
                return -1;
            }

            std::string fieldName = std::string(nodeName);

            std::cout << "Parsing field " << fieldName << std::endl;

            nodeType = pFieldNode->Attribute("type");
            if (!nodeType)
            {
                std::cerr  << "ERROR: node missing type attribute" << std::endl;
                return -1;
            }

            DataType_t dataType = DataTypeFromString(nodeType);

            nodeFormat = pFieldNode->Attribute("format");
            if (!nodeFormat)
            {
                nodeFormat = "default";
            }
            DataFormat_t dataFormat = DataFormatFromString(nodeFormat);
            if(dataFormat == DataFormatUnknown)
            {
                dataFormat = DataTypeDefaultFormat(dataType);
            }

            nodeValue = pFieldNode->Attribute("value");
            if(!nodeValue)
            {
                nodeValue = pFieldNode->Value();
            }

            if(!nodeValue)
            {
                //Exceptions
                if((fieldName != "ipv4.total-length") &&
                    (fieldName == "ipv4.udp.length"))
                {
                    std::cerr << "WARNING: " << fieldName << " missing value attribute missing"
                            << std::endl;
                    return -1;
                }
            }

            if (XML_SUCCESS ==
                pFieldNode->QueryUnsignedAttribute("lengthBytes", &lengthBytes))
            {
                lengthBits = lengthBytes * 8;
            }
            else if (XML_SUCCESS ==
                pFieldNode->QueryUnsignedAttribute("lengthBits", &lengthBits))
            {
            }
            else if(!nodeValue)
            {
                std::cout
                    << "WARNING: " << fieldName
                    << " node missing lengthBytes, lengthBits"
                    << std::endl;
                return -1;
            }

            switch(dataType)
            {
                case DataTypeInteger:
                packetLengthBits += lengthBits;
                break;

                case DataTypeUnsigned:
                packetLengthBits += lengthBits;
                break;

                case DataTypeMacAddr:
                {
                    if(packetLengthBits % 8 != 0)
                    {
                        std::cerr << "ERROR: trying to place MAC address at non byte aligned offset" << std::endl;
                        return -1;
                    }

                    packetLengthBits += (MAC_ADDRESS_SIZE*8);
                }
                break;

                case DataTypeIpv4Addr:
                {
                    if(packetLengthBits % 8 != 0)
                    {
                        std::cerr << "ERROR: trying to place IPv4 address at non byte aligned offset" << std::endl;
                        return -1;
                    }

                    packetLengthBits += (IPV4_ADDRESS_SIZE*8);
                }
                break;

                case DataTypeByteArray:
                {
                    if(packetLengthBits % 8 != 0)
                    {
                        std::cerr << "ERROR: trying to place byte array at non byte aligned offset" << std::endl;
                        return -1;
                    }

                    std::string strValue = std::string(nodeValue);
                    if (dataFormat == DataFormatHex)
                    {
                        strRemoveNonHex(strValue);
                    }

                    // Expecting hex string
                    uint32_t strLen = strValue.length();
                    uint32_t strByteCnt = strLen / 2;

                    uint32_t bitCount = lengthBits;

                    if (bitCount == 0)
                    {
                        bitCount = strByteCnt * 8;
                    }

                    packetLengthBits += bitCount;
                }
                break;

                default:
                break;
            };

            std::cout << "Packet size (bits): " << packetLengthBits << std::endl;

            pFieldNode = pFieldNode->NextSiblingElement("field");
        }

        //Only support 1 per file for now
        break;
        //pTransmitNode = pTransmitNode->NextSiblingElement("transmit");
    }

    if(packetLengthBits % 8 != 0)
    {
        std::cerr << "ERROR: total packet length has odd number of bits (must be divisible by 8)" << std::endl;
        return -1;
    }


    return packetLengthBits/8;
}

int PktTransmitCfg::BuildTransmitPacket(XMLDocument *pDoc)
{

    int totalPktLengthBytes = DeterminePacketLength(pDoc);

    if(totalPktLengthBytes == -1)
    {
        return 1;
    }

    std::cout << "Packet is expected to be " << totalPktLengthBytes << " bytes " <<std::endl;

    uint32_t expectedPacketLengthBits = (uint32_t)totalPktLengthBytes *  8;


    XMLElement *pTransmitNode = pDoc->FirstChildElement("transmit");
    while (pTransmitNode)
    {
        const char *pName = pTransmitNode->Attribute("name");


        if (pName == NULL)
        {
            std::cerr << "Transmit config missing name attribute " << std::endl;
            return 1;
        }
        else
        {
            std::cout << "Parsing transmit config " << std::string(pName)
                      << std::endl;
        }

        m_name = std::string(pName);
        m_periodUS = pTransmitNode->UnsignedAttribute("period");
        m_threadCount = pTransmitNode->UnsignedAttribute("threads");
        m_packetLengthBits = 0;

        XMLElement *pFieldNode = pTransmitNode->FirstChildElement("field");
        while (pFieldNode)
        {
            const char *nodeName = NULL;
            const char *nodeType = NULL;
            const char *nodeFormat = NULL;
            unsigned int lengthBits = 0;
            unsigned int lengthBytes = 0;
            const char *nodeValue = NULL;

            nodeName = pFieldNode->Attribute("name");
            if (!nodeName)
            {
                std::cerr << "ERROR: node missing name attribute" << std::endl;
                return 1;
            }

            std::string fieldName = std::string(nodeName);

            std::cout << "Parsing field " << fieldName << std::endl;

            nodeType = pFieldNode->Attribute("type");
            if (!nodeType)
            {
                std::cerr  << "ERROR: node missing type attribute" << std::endl;
                return 1;
            }

            DataType_t dataType = DataTypeFromString(nodeType);

            nodeFormat = pFieldNode->Attribute("format");
            if (!nodeFormat)
            {
                nodeFormat = "default";
            }
            DataFormat_t dataFormat = DataFormatFromString(nodeFormat);
            if(dataFormat == DataFormatUnknown)
            {
                dataFormat = DataTypeDefaultFormat(dataType);
            }

            nodeValue = pFieldNode->Attribute("value");
            if(!nodeValue)
            {
                nodeValue = pFieldNode->GetText();
            }

            std::string strValue;

            if(!nodeValue)
            {
                if(fieldName == "ipv4.total-length")
                {
                    strValue = std::to_string(((expectedPacketLengthBits - m_packetLengthBits)/8)+2);
                }
                else if(fieldName == "udp.length")
                {
                    strValue = std::to_string(((expectedPacketLengthBits - m_packetLengthBits)/8)+4);
                }
                else
                {
                    std::cerr << "WARNING: node missing value attribute missing"
                          << std::endl;
                    return 1;
                }
            }
            else
            {
                strValue = std::string(nodeValue);
            }

            if (XML_SUCCESS ==
                pFieldNode->QueryUnsignedAttribute("lengthBytes", &lengthBytes))
            {
                lengthBits = lengthBytes * 8;
            }
            else if (XML_SUCCESS ==
                pFieldNode->QueryUnsignedAttribute("lengthBits", &lengthBits))
            {
            }

            switch(dataType)
            {
                case DataTypeInteger:
                {
                    int32_t val = std::stoi(strValue, nullptr, 0);
                    uint32_t leftAlignedVal = static_cast<uint32_t>(val)
                        << (32 - lengthBits);

                    for (uint32_t srcBitPos = 0; srcBitPos < lengthBits;
                        srcBitPos++)
                    {
                        if (leftAlignedVal & (1 << (31 - srcBitPos)))
                        {
                            BitSet(m_packet, m_packetLengthBits);
                        }
                        m_packetLengthBits++;
                    }
                }
                break;

                case DataTypeUnsigned:
                {
                    uint32_t val = std::stoul(strValue, nullptr, 0);

                    uint32_t leftAlignedVal = static_cast<uint32_t>(val)
                        << (32 - lengthBits);

                    for (uint32_t srcBitPos = 0; srcBitPos < lengthBits;
                        srcBitPos++)
                    {
                        if (leftAlignedVal & (1 << (31 - srcBitPos)))
                        {
                            BitSet(m_packet, m_packetLengthBits);
                        }
                        m_packetLengthBits++;
                    }
                }
                break;

                case DataTypeMacAddr:
                {
                    if(m_packetLengthBits % 8 != 0)
                    {
                        std::cerr << "ERROR: trying to place MAC address at non byte aligned offset" << std::endl;
                        return 1;
                    }
                    uint32_t dstOffset = m_packetLengthBits/8;
                    MACAddress mac;
                    if (mac.FromString(strValue.c_str()) != STATUS_OK)
                    {
                        return -1;
                    }
                    mac.ToByteArray(&m_packet[dstOffset]);
                    m_packetLengthBits += (MAC_ADDRESS_SIZE*8);
                }
                break;

                case DataTypeIpv4Addr:
                {
                    if(m_packetLengthBits % 8 != 0)
                    {
                        std::cerr << "ERROR: trying to place IPv4 address at non byte aligned offset" << std::endl;
                        return 1;
                    }
                    uint32_t dstOffset = m_packetLengthBits/8;
                    IPv4Address ipv4;
                    if (ipv4.FromString(strValue.c_str()) != STATUS_OK)
                    {
                        return -1;
                    }
                    ipv4.ToByteArray(&m_packet[dstOffset]);
                    m_packetLengthBits += (IPV4_ADDRESS_SIZE*8);
                }
                break;

                case DataTypeByteArray:
                {
                    if (dataFormat == DataFormatHex)
                    {
                        strRemoveNonHex(strValue);
                    }

                    // Expecting hex string
                    uint32_t strLen = strValue.length();
                    uint32_t strByteCnt = strLen / 2;

                    uint32_t bitCount = lengthBits;

                    if (bitCount == 0)
                    {
                        bitCount = strByteCnt * 8;
                    }

                    uint32_t byteCnt = (bitCount + 7) / 8;
                    uint32_t byteOffset = m_packetLengthBits / 8;

                    if (strByteCnt > byteCnt)
                    {
                        std::cerr << "PktDataValue::FromString: input string too long "
                                    "for field"
                                << std::endl;
                        return -1;
                    }

                    for (uint32_t i = 0; i < byteCnt; i++)
                    {
                        std::string byteStr = strValue.substr(i * 2, 2);
                        uint8_t byteVal =
                            static_cast<uint8_t>(std::stoul(byteStr, nullptr, 16));
                        m_packet[byteOffset + i] = byteVal;
                    }

                    m_packetLengthBits += (byteCnt*8);
                }
                break;

                default:
                break;
            };

            pFieldNode = pFieldNode->NextSiblingElement("field");
        }

        //Only support 1 per file for now
        break;
        //pTransmitNode = pTransmitNode->NextSiblingElement("transmit");
    }

    return 0;
}

int PktTransmitCfg::LoadFile(std::string filePath)
{
    // std::cout << "Loading transmit config from " << filePath << std::endl;

    XMLDocument doc;
    XMLError xmlResult = doc.LoadFile(filePath.c_str());
    if (xmlResult != XML_SUCCESS)
    {
        doc.PrintError();
        return -1;
    }

    return BuildTransmitPacket(&doc);

}

const std::string & PktTransmitCfg::Name(void) const
{
    return m_name;
}

void PktTransmitCfg::Clear(void)
{
    m_packetLengthBits = 0;
}

uint32_t PktTransmitCfg::ThreadCount(void) const
{
    return m_threadCount;
}

uint32_t PktTransmitCfg::PeriodUS(void) const
{
    return m_periodUS;
}

const uint8_t * PktTransmitCfg::Packet(void) const
{
    return m_packet;
}

uint32_t PktTransmitCfg::PacketLength(void) const
{
    return (m_packetLengthBits + 7)/8;
}

std::ostream &operator<<(std::ostream &os, const PktTransmitCfg &txCfg)
{
    os << "Name:         " << txCfg.Name() << std::endl;
    os << "Period (us):  " << txCfg.PeriodUS() << std::endl;
    os << "Thread count: " << txCfg.ThreadCount() << std::endl;
    os << "Packet length (B): " << txCfg.PacketLength() << std::endl;
    os << "Packet:        " << std::endl;

    HexDump(txCfg.Packet(), txCfg.PacketLength(), os);

    os << std::endl;
    return os;
}
