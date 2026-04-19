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
#include "checksum16.h"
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

int PktTransmitCfg::GetFieldLength(XMLElement *pFieldNode)
{
    const char * nodeName = pFieldNode->Attribute("name");
    if (!nodeName)
    {
        std::cerr << "ERROR: node missing name attribute" << std::endl;
        return -1;
    }

    std::string fieldName = std::string(nodeName);

    uint32_t lengthBits;
    if (XML_SUCCESS ==
        pFieldNode->QueryUnsignedAttribute("lengthBits", &lengthBits))
    {
        return (int)lengthBits;
    }

    unsigned int lengthBytes = 0;
    if (XML_SUCCESS ==
        pFieldNode->QueryUnsignedAttribute("lengthBytes", &lengthBytes))
    {
        return (int)lengthBytes * 8;
    }

    //Else try to determine length based on hex value

    const char *nodeType = pFieldNode->Attribute("type");
    if (!nodeType)
    {
        std::cerr  << "ERROR: node missing type attribute" << std::endl;
        return -1;
    }

    DataType_t dataType = DataTypeFromString(nodeType);
    DataFormat_t dataFormat = DataTypeDefaultFormat(dataType);

    const char *nodeValue = pFieldNode->Attribute("value");
    if(!nodeValue)
    {
        nodeValue = pFieldNode->GetText();
    }

    if((!nodeValue) || (dataFormat!=DataFormatHex) || (dataType != DataTypeByteArray))
    {
        std::cerr  << "ERROR: node missing length attribute" << std::endl;
        return -1;
    }

    std::string strValue = std::string(nodeValue);
    // Expecting hex string
    strRemoveNonHex(strValue);
    uint32_t strLen = strValue.length();
    uint32_t strByteCnt = strLen / 2;

    return strByteCnt * 8;
}

int PktTransmitCfg::AddFieldElementToBuffer(XMLElement *pFieldNode)
{
    const char *nodeName = pFieldNode->Attribute("name");
    if (!nodeName)
    {
        std::cerr << "ERROR: node missing name attribute" << std::endl;
        return 1;
    }

    std::string fieldName = std::string(nodeName);

    std::cout << "Parsing field " << fieldName << std::endl;

    const char *nodeType = pFieldNode->Attribute("type");
    if (!nodeType)
    {
        std::cerr  << "ERROR: node missing type attribute" << std::endl;
        return 1;
    }

    DataType_t dataType = DataTypeFromString(nodeType);

    const char *nodeFormat = pFieldNode->Attribute("format");
    if (!nodeFormat)
    {
        nodeFormat = "default";
    }
    DataFormat_t dataFormat = DataFormatFromString(nodeFormat);
    if(dataFormat == DataFormatUnknown)
    {
        dataFormat = DataTypeDefaultFormat(dataType);
    }

    const char *nodeValue = pFieldNode->Attribute("value");
    if(!nodeValue)
    {
        nodeValue = pFieldNode->GetText();
    }

    std::string strValue;

    if(!nodeValue)
    {
        if(fieldName == "ipv4.total-length")
        {
            strValue = std::to_string(((m_packetLengthBitsExpected - m_packetLengthBits)/8)+2);
        }
        else if(fieldName == "udp.length")
        {
            strValue = std::to_string(((m_packetLengthBitsExpected - m_packetLengthBits)/8)+4);
        }
        else if(fieldName == "ipv4.header-checksum")
        {
            strValue = "0x0000";
            //actual checksum is calculated after ipv4-dst-address is added below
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


    int fieldLengthBits = GetFieldLength(pFieldNode);

    if(fieldLengthBits < 0)
    {
        return 1;
    }

    uint32_t lengthBits = (uint32_t)fieldLengthBits;


    std::cout << "Field " << fieldName << " at offset " << m_packetLengthBits << " and length " << lengthBits << " bits" << std::endl;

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
                else
                {
                    BitClr(m_packet, m_packetLengthBits);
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
            m_packetLengthBits += lengthBits;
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
            m_packetLengthBits += lengthBits;
        }
        break;

        case DataTypeByteArray:
        {
            if(m_packetLengthBits % 8 != 0)
            {
                std::cerr << "ERROR: trying to append byte array at non byte aligned offset" << std::endl;
                return 1;
            }

            if (dataFormat == DataFormatHex)
            {
                strRemoveNonHex(strValue);
            }

            // Expecting hex string
            uint32_t strLen = strValue.length();
            uint32_t strByteCnt = strLen / 2;

            uint32_t byteCnt = lengthBits / 8;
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

            m_packetLengthBits += lengthBits;
        }
        break;

        default:
        break;
    };


    if(fieldName == "ipv4.dst-address")
    {
        uint32_t ipv4_hdr_start_offset = (m_packetLengthBits/8)-20;
        uint32_t ipv4_checksum_offset = (m_packetLengthBits/8)-10;
        uint16_t ipv4_checksum = checksum16(0, &m_packet[ipv4_hdr_start_offset], 20);

        m_packet[ipv4_checksum_offset] = (uint8_t)(ipv4_checksum >>8);
        m_packet[ipv4_checksum_offset+1] = (uint8_t)(ipv4_checksum & 0xff);
    }

    return 0;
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
            int bitsAdded = GetFieldLength(pFieldNode);
            if(bitsAdded < 0)
            {
                return -1;
            }

            packetLengthBits += bitsAdded;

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

    m_packetLengthBitsExpected = (uint32_t)totalPktLengthBytes *  8;


    XMLElement *pTransmitNode = pDoc->FirstChildElement("transmit");
    while (pTransmitNode)
    {
        memset(m_packet, 0, ETH_MAX_PKT_LEN_B);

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
            if(AddFieldElementToBuffer(pFieldNode))
            {
                return 1;
            }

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
