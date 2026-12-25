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

#include <cstring>
#include <iostream>
#include <string>

#include "checksum16.h"
#include "pkt_data_value.h"
#include "pkt_transmit_cfg.h"
#include "tinyxml2.h"

using namespace tinyxml2;

namespace
{
constexpr uint32_t kPacketCapacityBits = ETH_MAX_PKT_LEN_B * 8;

bool ParseUnsigned32(const std::string &text, uint32_t &value)
{
    if (text.empty() || (text.front() == '-'))
    {
        return false;
    }

    try
    {
        size_t consumed = 0;
        const unsigned long long parsed = std::stoull(text, &consumed, 0);
        if ((consumed != text.size()) || (parsed > UINT32_MAX))
        {
            return false;
        }
        value = static_cast<uint32_t>(parsed);
        return true;
    }
    catch (const std::exception &)
    {
        return false;
    }
}

DataFormat_t GetFieldFormat(const XMLElement *field, DataType_t type)
{
    const char *format = field->Attribute("format");
    if ((format == nullptr) || (strcmp(format, "default") == 0))
    {
        return DataTypeDefaultFormat(type);
    }
    return DataFormatFromString(format);
}

bool ParseSigned64(const std::string &text, int64_t &value)
{
    if (text.empty())
    {
        return false;
    }

    try
    {
        size_t consumed = 0;
        const long long parsed = std::stoll(text, &consumed, 0);
        if (consumed != text.size())
        {
            return false;
        }
        value = static_cast<int64_t>(parsed);
        return true;
    }
    catch (const std::exception &)
    {
        return false;
    }
}

bool ParseHexByte(const std::string &text, size_t offset, uint8_t &value)
{
    const auto hexDigit = [](char c) {
        if ((c >= '0') && (c <= '9'))
        {
            return c - '0';
        }
        if ((c >= 'a') && (c <= 'f'))
        {
            return c - 'a' + 10;
        }
        if ((c >= 'A') && (c <= 'F'))
        {
            return c - 'A' + 10;
        }
        return -1;
    };

    if ((offset + 1) >= text.size())
    {
        return false;
    }

    const int high = hexDigit(text[offset]);
    const int low = hexDigit(text[offset + 1]);
    if ((high < 0) || (low < 0))
    {
        return false;
    }

    value = static_cast<uint8_t>((high << 4) | low);
    return true;
}

void WriteU16(uint8_t *packet, uint32_t byteOffset, uint16_t value)
{
    packet[byteOffset] = static_cast<uint8_t>(value >> 8);
    packet[byteOffset + 1] = static_cast<uint8_t>(value & 0xFF);
}
} // namespace

PktTransmitCfg::PktTransmitCfg()
{
}

PktTransmitCfg::~PktTransmitCfg()
{
}

int PktTransmitCfg::GetFieldLength(const XMLElement *pFieldNode)
{
    const char *nodeName = pFieldNode->Attribute("name");
    if (!nodeName)
    {
        std::cerr << "ERROR: field missing name attribute" << std::endl;
        return -1;
    }

    const char *nodeType = pFieldNode->Attribute("type");
    if (!nodeType)
    {
        std::cerr << "ERROR: field " << nodeName << " missing type attribute"
                  << std::endl;
        return -1;
    }

    const DataType_t dataType = DataTypeFromString(nodeType);
    if (dataType == DataTypeUnknown)
    {
        std::cerr << "ERROR: field " << nodeName << " has unknown type "
                  << nodeType << std::endl;
        return -1;
    }

    unsigned int lengthBits = 0;
    if (XML_SUCCESS ==
        pFieldNode->QueryUnsignedAttribute("lengthBits", &lengthBits))
    {
        if ((lengthBits == 0) || (lengthBits > kPacketCapacityBits))
        {
            std::cerr << "ERROR: field " << nodeName
                      << " has invalid lengthBits" << std::endl;
            return -1;
        }
        return static_cast<int>(lengthBits);
    }

    unsigned int lengthBytes = 0;
    if (XML_SUCCESS ==
        pFieldNode->QueryUnsignedAttribute("lengthBytes", &lengthBytes))
    {
        if ((lengthBytes == 0) || (lengthBytes > (kPacketCapacityBits / 8)))
        {
            std::cerr << "ERROR: field " << nodeName
                      << " has invalid lengthBytes" << std::endl;
            return -1;
        }
        return static_cast<int>(lengthBytes * 8);
    }

    if (dataType != DataTypeByteArray)
    {
        std::cerr << "ERROR: field " << nodeName
                  << " is missing lengthBits or lengthBytes" << std::endl;
        return -1;
    }

    const DataFormat_t dataFormat = GetFieldFormat(pFieldNode, dataType);
    if (dataFormat != DataFormatHex)
    {
        std::cerr << "ERROR: field " << nodeName
                  << " is a byte array without a hex format" << std::endl;
        return -1;
    }

    const char *nodeValue = pFieldNode->Attribute("value");
    if (!nodeValue)
    {
        nodeValue = pFieldNode->GetText();
    }
    if (!nodeValue)
    {
        std::cerr << "ERROR: field " << nodeName
                  << " is missing lengthBits, lengthBytes, and value"
                  << std::endl;
        return -1;
    }

    std::string strValue(nodeValue);
    strRemoveNonHex(strValue);
    if (strValue.empty() || ((strValue.size() % 2) != 0))
    {
        std::cerr << "ERROR: field " << nodeName
                  << " has an invalid hex byte array" << std::endl;
        return -1;
    }

    const size_t lengthBytesFromValue = strValue.size() / 2;
    if (lengthBytesFromValue > (kPacketCapacityBits / 8))
    {
        std::cerr << "ERROR: field " << nodeName
                  << " is larger than the packet buffer" << std::endl;
        return -1;
    }

    return static_cast<int>(lengthBytesFromValue * 8);
}

int PktTransmitCfg::AddFieldElementToBuffer(const XMLElement *pFieldNode)
{
    const char *nodeName = pFieldNode->Attribute("name");
    if (!nodeName)
    {
        std::cerr << "ERROR: field missing name attribute" << std::endl;
        return 1;
    }

    const std::string fieldName(nodeName);

    const char *nodeType = pFieldNode->Attribute("type");
    if (!nodeType)
    {
        std::cerr << "ERROR: field " << fieldName << " missing type attribute"
                  << std::endl;
        return 1;
    }

    const DataType_t dataType = DataTypeFromString(nodeType);
    if (dataType == DataTypeUnknown)
    {
        std::cerr << "ERROR: field " << fieldName << " has unknown type "
                  << nodeType << std::endl;
        return 1;
    }

    const DataFormat_t dataFormat = GetFieldFormat(pFieldNode, dataType);
    if (dataFormat == DataFormatUnknown)
    {
        const char *nodeFormat = pFieldNode->Attribute("format");
        std::cerr << "ERROR: field " << fieldName << " has unknown format "
                  << (nodeFormat ? nodeFormat : "default") << std::endl;
        return 1;
    }

    const char *nodeValue = pFieldNode->Attribute("value");
    if (!nodeValue)
    {
        nodeValue = pFieldNode->GetText();
    }

    std::string strValue;
    bool autoTotalLength = false;
    bool autoUdpLength = false;
    bool autoUdpChecksum = false;

    if (!nodeValue)
    {
        if (fieldName == "ipv4.total-length")
        {
            strValue = "0";
            autoTotalLength = true;
        }
        else if (fieldName == "udp.length")
        {
            strValue = "0";
            autoUdpLength = true;
        }
        else if (fieldName == "udp.checksum")
        {
            strValue = "0";
            autoUdpChecksum = true;
        }
        else if (fieldName == "ipv4.header-checksum")
        {
            strValue = "0";
        }
        else
        {
            std::cerr << "ERROR: field " << fieldName
                      << " is missing a value attribute" << std::endl;
            return 1;
        }
    }
    else
    {
        strValue = std::string(nodeValue);
    }

    const int fieldLengthBits = GetFieldLength(pFieldNode);
    if (fieldLengthBits <= 0)
    {
        return 1;
    }

    const uint32_t lengthBits = static_cast<uint32_t>(fieldLengthBits);
    if ((m_packetLengthBits > kPacketCapacityBits) ||
        (lengthBits > (kPacketCapacityBits - m_packetLengthBits)))
    {
        std::cerr << "ERROR: field " << fieldName
                  << " does not fit in the packet buffer" << std::endl;
        return 1;
    }

    const uint32_t fieldStartBits = m_packetLengthBits;
    const uint32_t fieldStartBytes = fieldStartBits / 8;

    if ((autoTotalLength || autoUdpLength || autoUdpChecksum ||
            (fieldName == "ipv4.header-checksum")) &&
        (lengthBits != 16))
    {
        std::cerr << "ERROR: field " << fieldName
                  << " must be 16 bits wide" << std::endl;
        return 1;
    }

    if (fieldName == "ipv4.version")
    {
        m_ipv4HeaderOffsetBits = fieldStartBits;
    }
    else if (fieldName == "ipv4.ihl")
    {
        uint32_t ihl = 0;
        if (ParseUnsigned32(strValue, ihl) && (ihl <= 15))
        {
            m_ipv4Ihl = ihl;
        }
    }
    else if (fieldName == "ipv4.header-checksum")
    {
        m_ipv4ChecksumOffsetBits = fieldStartBits;
    }
    else if (fieldName == "udp.src-port")
    {
        m_udpHeaderOffsetBits = fieldStartBits;
    }
    else if (autoTotalLength)
    {
        m_ipv4TotalLengthOffsetBits = fieldStartBits;
    }
    else if (autoUdpLength)
    {
        m_udpLengthOffsetBits = fieldStartBits;
    }
    else if (autoUdpChecksum)
    {
        m_udpChecksumOffsetBits = fieldStartBits;
    }

    std::cout << "Field " << fieldName << " at offset " << fieldStartBits
              << " and length " << lengthBits << " bits" << std::endl;

    switch (dataType)
    {
    case DataTypeInteger:
    {
        if (lengthBits > 32)
        {
            std::cerr << "ERROR: field " << fieldName
                      << " is too wide for an integer" << std::endl;
            return 1;
        }

        int64_t value = 0;
        if (!ParseSigned64(strValue, value))
        {
            std::cerr << "ERROR: field " << fieldName
                      << " has an invalid integer value" << std::endl;
            return 1;
        }

        if (lengthBits < 32)
        {
            const int64_t minValue = -(int64_t(1) << (lengthBits - 1));
            const int64_t maxValue = (int64_t(1) << (lengthBits - 1)) - 1;
            if ((value < minValue) || (value > maxValue))
            {
                std::cerr << "ERROR: field " << fieldName
                          << " does not fit in " << lengthBits << " bits"
                          << std::endl;
                return 1;
            }
        }
        else if ((value < INT32_MIN) || (value > INT32_MAX))
        {
            std::cerr << "ERROR: field " << fieldName
                      << " does not fit in 32 bits" << std::endl;
            return 1;
        }

        const uint32_t mask = (lengthBits == 32)
            ? UINT32_MAX
            : ((uint32_t(1) << lengthBits) - 1);
        const uint32_t rawValue = static_cast<uint32_t>(value) & mask;
        const uint32_t leftAligned = rawValue << (32 - lengthBits);

        for (uint32_t srcBitPos = 0; srcBitPos < lengthBits; srcBitPos++)
        {
            if (leftAligned & (uint32_t(1) << (31 - srcBitPos)))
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

    case DataTypeUnsigned:
    {
        if (lengthBits > 32)
        {
            std::cerr << "ERROR: field " << fieldName
                      << " is too wide for an unsigned integer" << std::endl;
            return 1;
        }

        uint32_t value = 0;
        if (!ParseUnsigned32(strValue, value))
        {
            std::cerr << "ERROR: field " << fieldName
                      << " has an invalid unsigned value" << std::endl;
            return 1;
        }

        const uint32_t mask = (lengthBits == 32)
            ? UINT32_MAX
            : ((uint32_t(1) << lengthBits) - 1);
        if ((value & ~mask) != 0)
        {
            std::cerr << "ERROR: field " << fieldName
                      << " does not fit in " << lengthBits << " bits"
                      << std::endl;
            return 1;
        }

        const uint32_t leftAligned = value << (32 - lengthBits);
        for (uint32_t srcBitPos = 0; srcBitPos < lengthBits; srcBitPos++)
        {
            if (leftAligned & (uint32_t(1) << (31 - srcBitPos)))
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
        if ((lengthBits != 48) || ((fieldStartBits % 8) != 0))
        {
            std::cerr << "ERROR: field " << fieldName
                      << " must be a byte-aligned 48-bit MAC address"
                      << std::endl;
            return 1;
        }

        MACAddress mac;
        if (mac.FromString(strValue.c_str()) != STATUS_OK)
        {
            std::cerr << "ERROR: field " << fieldName
                      << " has an invalid MAC address" << std::endl;
            return 1;
        }
        mac.ToByteArray(&m_packet[fieldStartBytes]);
        m_packetLengthBits += lengthBits;
    }
    break;

    case DataTypeIpv4Addr:
    {
        if ((lengthBits != 32) || ((fieldStartBits % 8) != 0))
        {
            std::cerr << "ERROR: field " << fieldName
                      << " must be a byte-aligned 32-bit IPv4 address"
                      << std::endl;
            return 1;
        }

        IPv4Address ipv4;
        if (ipv4.FromString(strValue.c_str()) != STATUS_OK)
        {
            std::cerr << "ERROR: field " << fieldName
                      << " has an invalid IPv4 address" << std::endl;
            return 1;
        }
        ipv4.ToByteArray(&m_packet[fieldStartBytes]);
        m_packetLengthBits += lengthBits;
    }
    break;

    case DataTypeIpv6Addr:
    {
        if ((lengthBits != 128) || ((fieldStartBits % 8) != 0))
        {
            std::cerr << "ERROR: field " << fieldName
                      << " must be a byte-aligned 128-bit IPv6 address"
                      << std::endl;
            return 1;
        }

        IPv6Address ipv6;
        if (ipv6.FromString(strValue.c_str()) != STATUS_OK)
        {
            std::cerr << "ERROR: field " << fieldName
                      << " has an invalid IPv6 address" << std::endl;
            return 1;
        }
        ipv6.ToByteArray(&m_packet[fieldStartBytes]);
        m_packetLengthBits += lengthBits;
    }
    break;

    case DataTypeByteArray:
    {
        if ((dataFormat != DataFormatHex) || ((lengthBits % 8) != 0) ||
            ((fieldStartBits % 8) != 0))
        {
            std::cerr << "ERROR: field " << fieldName
                      << " must be a byte-aligned hex byte array" << std::endl;
            return 1;
        }

        std::string hexValue = strValue;
        strRemoveNonHex(hexValue);
        if (((hexValue.size() % 2) != 0) ||
            (hexValue.size() / 2 != (lengthBits / 8)))
        {
            std::cerr << "ERROR: field " << fieldName
                      << " value does not match its declared length"
                      << std::endl;
            return 1;
        }

        const uint32_t byteCount = lengthBits / 8;
        for (uint32_t i = 0; i < byteCount; i++)
        {
            uint8_t byteValue = 0;
            if (!ParseHexByte(hexValue, i * 2, byteValue))
            {
                std::cerr << "ERROR: field " << fieldName
                          << " has an invalid hex byte array" << std::endl;
                return 1;
            }
            m_packet[fieldStartBytes + i] = byteValue;
        }
        m_packetLengthBits += lengthBits;
    }
    break;

    default:
        std::cerr << "ERROR: field " << fieldName
                  << " uses an unsupported data type" << std::endl;
        return 1;
    }

    return 0;
}

int PktTransmitCfg::DeterminePacketLength(const XMLDocument *pDoc)
{
    const XMLElement *pTransmitNode = pDoc->FirstChildElement("transmit");
    if (pTransmitNode == nullptr)
    {
        std::cerr << "ERROR: transmit config has no <transmit> element"
                  << std::endl;
        return -1;
    }

    // tinyxml2 tolerates multiple top-level elements, so reject anything that
    // is not exactly one <transmit> root before building the packet.
    if (pDoc->FirstChildElement() != pTransmitNode)
    {
        std::cerr << "ERROR: the <transmit> element must be the only root "
                     "element"
                  << std::endl;
        return -1;
    }

    if (pTransmitNode->NextSiblingElement() != nullptr)
    {
        std::cerr << "ERROR: unexpected element after </transmit>" << std::endl;
        return -1;
    }

    uint64_t packetLengthBits = 0;
    const XMLElement *pFieldNode = pTransmitNode->FirstChildElement("field");
    while (pFieldNode)
    {
        const int bitsAdded = GetFieldLength(pFieldNode);
        if (bitsAdded <= 0)
        {
            return -1;
        }

        packetLengthBits += static_cast<uint64_t>(bitsAdded);
        if (packetLengthBits > kPacketCapacityBits)
        {
            std::cerr << "ERROR: packet is larger than "
                      << ETH_MAX_PKT_LEN_B << " bytes" << std::endl;
            return -1;
        }

        pFieldNode = pFieldNode->NextSiblingElement("field");
    }

    if ((packetLengthBits == 0) || ((packetLengthBits % 8) != 0))
    {
        std::cerr << "ERROR: total packet length must be a non-zero multiple "
                     "of 8 bits"
                  << std::endl;
        return -1;
    }

    return static_cast<int>(packetLengthBits / 8);
}

int PktTransmitCfg::FinalizeDerivedFields(void)
{
    if ((m_packetLengthBits % 8) != 0)
    {
        std::cerr << "ERROR: packet is not byte aligned" << std::endl;
        return 1;
    }

    const uint32_t packetLengthBytes = m_packetLengthBits / 8;

    const auto writeU16At = [this, packetLengthBytes](uint32_t bitOffset,
                              uint32_t value) {
        if (((bitOffset % 8) != 0) || ((bitOffset / 8) + 2 > packetLengthBytes) ||
            (value > UINT16_MAX))
        {
            return false;
        }
        WriteU16(m_packet, bitOffset / 8, static_cast<uint16_t>(value));
        return true;
    };

    if (m_ipv4TotalLengthOffsetBits != kUnsetOffset)
    {
        if ((m_ipv4HeaderOffsetBits == kUnsetOffset) ||
            ((m_ipv4HeaderOffsetBits % 8) != 0) ||
            (m_ipv4HeaderOffsetBits / 8 >= packetLengthBytes))
        {
            std::cerr << "ERROR: cannot compute ipv4.total-length"
                      << std::endl;
            return 1;
        }

        const uint32_t totalLength =
            packetLengthBytes - (m_ipv4HeaderOffsetBits / 8);
        if (!writeU16At(m_ipv4TotalLengthOffsetBits, totalLength))
        {
            std::cerr << "ERROR: cannot write ipv4.total-length" << std::endl;
            return 1;
        }
    }

    if (m_udpLengthOffsetBits != kUnsetOffset)
    {
        if ((m_udpHeaderOffsetBits == kUnsetOffset) ||
            ((m_udpHeaderOffsetBits % 8) != 0) ||
            (m_udpHeaderOffsetBits / 8 >= packetLengthBytes))
        {
            std::cerr << "ERROR: cannot compute udp.length" << std::endl;
            return 1;
        }

        const uint32_t udpLength =
            packetLengthBytes - (m_udpHeaderOffsetBits / 8);
        if (!writeU16At(m_udpLengthOffsetBits, udpLength))
        {
            std::cerr << "ERROR: cannot write udp.length" << std::endl;
            return 1;
        }
    }

    if (m_udpChecksumOffsetBits != kUnsetOffset)
    {
        // IPv4 UDP checksum over the pseudo-header plus the UDP datagram.
        // IPv6 is not supported, so only the IPv4 pseudo-header is built.
        if ((m_udpHeaderOffsetBits == kUnsetOffset) ||
            (m_ipv4HeaderOffsetBits == kUnsetOffset) ||
            ((m_udpHeaderOffsetBits % 8) != 0) ||
            ((m_ipv4HeaderOffsetBits % 8) != 0) ||
            ((m_udpChecksumOffsetBits % 8) != 0))
        {
            std::cerr << "ERROR: cannot compute udp.checksum" << std::endl;
            return 1;
        }

        const uint32_t ipv4HeaderStartBytes = m_ipv4HeaderOffsetBits / 8;
        const uint32_t udpStartBytes = m_udpHeaderOffsetBits / 8;
        const uint32_t checksumStartBytes = m_udpChecksumOffsetBits / 8;

        if ((ipv4HeaderStartBytes + 20 > packetLengthBytes) ||
            (udpStartBytes + 8 > packetLengthBytes) ||
            (checksumStartBytes < udpStartBytes) ||
            ((checksumStartBytes + 2) > packetLengthBytes))
        {
            std::cerr << "ERROR: invalid UDP layout for udp.checksum"
                      << std::endl;
            return 1;
        }

        const uint32_t udpLengthBytes = packetLengthBytes - udpStartBytes;
        if ((udpLengthBytes < 8) || (udpLengthBytes > UINT16_MAX))
        {
            std::cerr << "ERROR: invalid UDP length for udp.checksum"
                      << std::endl;
            return 1;
        }

        uint8_t pseudoHeader[12];
        memcpy(&pseudoHeader[0], &m_packet[ipv4HeaderStartBytes + 12], 4);
        memcpy(&pseudoHeader[4], &m_packet[ipv4HeaderStartBytes + 16], 4);
        pseudoHeader[8] = 0;
        pseudoHeader[9] = 17; // UDP
        pseudoHeader[10] = static_cast<uint8_t>(udpLengthBytes >> 8);
        pseudoHeader[11] = static_cast<uint8_t>(udpLengthBytes & 0xFF);

        m_packet[checksumStartBytes] = 0;
        m_packet[checksumStartBytes + 1] = 0;
        const uint16_t partial =
            checksum16(0, pseudoHeader, sizeof(pseudoHeader));
        uint16_t checksum =
            checksum16(partial, &m_packet[udpStartBytes], udpLengthBytes);

        // A computed checksum of zero is transmitted as 0xFFFF for UDP.
        if (checksum == 0)
        {
            checksum = 0xFFFF;
        }
        WriteU16(m_packet, checksumStartBytes, checksum);
    }

    if (m_ipv4ChecksumOffsetBits != kUnsetOffset)
    {
        if ((m_ipv4HeaderOffsetBits == kUnsetOffset) ||
            ((m_ipv4HeaderOffsetBits % 8) != 0) ||
            ((m_ipv4ChecksumOffsetBits % 8) != 0))
        {
            std::cerr << "ERROR: cannot compute ipv4.header-checksum"
                      << std::endl;
            return 1;
        }

        const uint32_t headerLengthBytes = m_ipv4Ihl * 4;
        const uint32_t headerStartBytes = m_ipv4HeaderOffsetBits / 8;
        const uint32_t checksumStartBytes = m_ipv4ChecksumOffsetBits / 8;
        if ((headerLengthBytes < 20) || (headerLengthBytes > 60) ||
            (headerStartBytes + headerLengthBytes > packetLengthBytes) ||
            (checksumStartBytes < headerStartBytes) ||
            ((checksumStartBytes + 2) >
                (headerStartBytes + headerLengthBytes)))
        {
            std::cerr << "ERROR: invalid IPv4 header layout" << std::endl;
            return 1;
        }

        m_packet[checksumStartBytes] = 0;
        m_packet[checksumStartBytes + 1] = 0;
        const uint16_t checksum = checksum16(
            0, &m_packet[headerStartBytes], headerLengthBytes);
        WriteU16(m_packet, checksumStartBytes, checksum);
    }

    return 0;
}

int PktTransmitCfg::BuildTransmitPacket(const XMLDocument *pDoc)
{
    const int totalPktLengthBytes = DeterminePacketLength(pDoc);
    if (totalPktLengthBytes <= 0)
    {
        return 1;
    }

    if (totalPktLengthBytes > ETH_MAX_PKT_LEN_B)
    {
        std::cerr << "ERROR: packet is larger than " << ETH_MAX_PKT_LEN_B
                  << " bytes" << std::endl;
        return 1;
    }

    const XMLElement *pTransmitNode = pDoc->FirstChildElement("transmit");
    const char *pName = pTransmitNode->Attribute("name");
    if ((pName == nullptr) || (pName[0] == '\0'))
    {
        std::cerr << "ERROR: transmit config missing name attribute"
                  << std::endl;
        return 1;
    }

    m_name = std::string(pName);

    m_periodUS = 1000000;
    const char *period = pTransmitNode->Attribute("period");
    if ((period != nullptr) &&
        (!ParseUnsigned32(period, m_periodUS) || (m_periodUS == 0)))
    {
        std::cerr << "ERROR: transmit config has an invalid period" << std::endl;
        return 1;
    }

    m_threadCount = 1;
    const char *threads = pTransmitNode->Attribute("threads");
    if ((threads != nullptr) &&
        (!ParseUnsigned32(threads, m_threadCount) ||
            (m_threadCount == 0) || (m_threadCount > kMaxThreads)))
    {
        std::cerr << "ERROR: transmit config has an invalid thread count"
                  << std::endl;
        return 1;
    }

    std::cout << "Packet is expected to be " << totalPktLengthBytes
              << " bytes" << std::endl;

    m_packetLengthBitsExpected = static_cast<uint32_t>(totalPktLengthBytes) * 8;
    m_packetLengthBits = 0;
    m_ipv4HeaderOffsetBits = kUnsetOffset;
    m_ipv4ChecksumOffsetBits = kUnsetOffset;
    m_ipv4TotalLengthOffsetBits = kUnsetOffset;
    m_ipv4Ihl = 5;
    m_udpHeaderOffsetBits = kUnsetOffset;
    m_udpLengthOffsetBits = kUnsetOffset;
    m_udpChecksumOffsetBits = kUnsetOffset;
    memset(m_packet, 0, sizeof(m_packet));

    std::cout << "Parsing transmit config " << m_name << std::endl;

    const XMLElement *pFieldNode = pTransmitNode->FirstChildElement("field");
    while (pFieldNode)
    {
        if (AddFieldElementToBuffer(pFieldNode))
        {
            return 1;
        }

        pFieldNode = pFieldNode->NextSiblingElement("field");
    }

    if (m_packetLengthBits != m_packetLengthBitsExpected)
    {
        std::cerr << "ERROR: built packet length does not match the declared "
                     "packet length"
                  << std::endl;
        return 1;
    }

    return FinalizeDerivedFields();
}

int PktTransmitCfg::LoadFile(const std::string &filePath)
{
    XMLDocument doc;
    const XMLError xmlResult = doc.LoadFile(filePath.c_str());
    if (xmlResult != XML_SUCCESS)
    {
        std::cerr << "ERROR: failed to parse XML config " << filePath
                  << std::endl;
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
    m_name.clear();
    m_periodUS = 1000000;
    m_threadCount = 1;
    m_packetLengthBits = 0;
    m_packetLengthBitsExpected = 0;
    m_ipv4HeaderOffsetBits = kUnsetOffset;
    m_ipv4ChecksumOffsetBits = kUnsetOffset;
    m_ipv4TotalLengthOffsetBits = kUnsetOffset;
    m_ipv4Ihl = 5;
    m_udpHeaderOffsetBits = kUnsetOffset;
    m_udpLengthOffsetBits = kUnsetOffset;
    m_udpChecksumOffsetBits = kUnsetOffset;
    memset(m_packet, 0, sizeof(m_packet));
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
    return (m_packetLengthBits + 7) / 8;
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
