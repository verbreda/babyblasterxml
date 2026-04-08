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
 * all copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 ******************************************************************************/

#include "pkt_data_value.h"
#include "pkt_parser_cfg_field.h"
#include "pkt_parser_cfg_node.h"
#include <cstring>
#include <iomanip>
#include <iostream>

#include "mpls_label.h"

PktDataValue::PktDataValue()
{
    m_pSchemaNode = NULL;
    m_pInternalBuffer = NULL;
    m_pExternalBuffer = NULL;
    m_bitOffset = 0;
    m_bitCount = 0;
    m_isBufferExternal = true;
    m_isValid = false;

}

PktDataValue::PktDataValue(const PktParserCfgField *pSchemaNode) :
    m_pSchemaNode(pSchemaNode),
    m_pExternalBuffer(NULL),
    m_bitOffset(0),
    m_isBufferExternal(true),
    m_isValid(false)

{
    m_bitCount = pSchemaNode->BitCount();
}

PktDataValue &PktDataValue::operator=(const PktDataValue & other)
{
    if(this != &other)
    {
        if(other.m_isBufferExternal == true)
        {
            m_pExternalBuffer = other.GetBuffer();
            m_isBufferExternal = true;
        }
        else
        {

            m_pInternalBuffer = new uint8_t[other.m_bufferSizeBytes];
            memcpy(m_pInternalBuffer, other.GetBuffer(), other.m_bufferSizeBytes);
            m_bufferSizeBytes = other.m_bufferSizeBytes;
            m_isBufferExternal = false;
        }

        m_pSchemaNode = other.m_pSchemaNode;

        m_bitOffset = other.m_bitOffset;
        m_bitCount = other.m_bitCount;
        m_isValid = other.m_isValid;
    }
    return *this;
}

PktDataValue::PktDataValue(const PktDataValue & other)
{
    if(this != &other)
    {
        *this = other;
    }
}

PktDataValue::PktDataValue(const PktParserCfgField *pSchemaNode,
    const uint8_t *pBuffer,
    uint32_t bitOffset,
    uint32_t bitCount) :
    m_pSchemaNode(pSchemaNode),
    m_pExternalBuffer(pBuffer),
    m_bitOffset(bitOffset),
    m_bitCount(bitCount),
    m_isBufferExternal(true),
    m_isValid(true)
{
    m_bufferSizeBytes = (m_bitCount + 7) / 8;
}

PktDataValue::PktDataValue(const PktParserCfgField *pSchemaNode,
    uint32_t valUnsigned) :
    m_pSchemaNode(pSchemaNode),
    m_bitOffset(0),
    m_isBufferExternal(false),
    m_isValid(true)
{
    m_bitCount = pSchemaNode->BitCount();

    m_bufferSizeBytes = (m_bitCount + 7) / 8;
    m_pInternalBuffer = new uint8_t[m_bufferSizeBytes];
    memset((void *)m_pInternalBuffer, 0, m_bufferSizeBytes);

    for (uint32_t i = 0; i < m_bitCount; i++)
    {
        if (valUnsigned & (1 << (m_bitCount - 1 - i)))
        {
            BitSet((uint8_t *)m_pInternalBuffer, i);
        }
    }
}

bool PktDataValue::operator==(const PktDataValue &other) const
{
    if (Schema() != other.Schema())
    {
        return false;
    }

    if (BitCompare(GetBuffer(),
            BitOffset(),
            other.GetBuffer(),
            other.BitOffset(),
            Schema()->BitCount()) != 0)
    {
        return false;
    }

    return true;
}

bool PktDataValue::operator!=(const PktDataValue &other) const
{
    return !(*this == other);
}

bool PktDataValue::operator<=(const PktDataValue &other) const
{
    return (BitCompare(GetBuffer(),
                BitOffset(),
                other.GetBuffer(),
                other.BitOffset(),
                Schema()->BitCount()) <= 0);
}

bool PktDataValue::operator>=(const PktDataValue &other) const
{
    return (BitCompare(GetBuffer(),
                BitOffset(),
                other.GetBuffer(),
                other.BitOffset(),
                Schema()->BitCount()) >= 0);
}

bool PktDataValue::operator<(const PktDataValue &other) const
{
    return (BitCompare(GetBuffer(),
                BitOffset(),
                other.GetBuffer(),
                other.BitOffset(),
                Schema()->BitCount()) < 0);
}

bool PktDataValue::operator>(const PktDataValue &other) const
{
    return (BitCompare(GetBuffer(),
                BitOffset(),
                other.GetBuffer(),
                other.BitOffset(),
                Schema()->BitCount()) > 0);
}

// Copy bitCount bits from src[srcBitOffset] to dst[dstBitOffset]; both offsets
// are in bits. This uses big-endian bit ordering within bytes (bit 0 is MSB).
static void BitCopy(const uint8_t *src,
    uint32_t srcBitOffset,
    uint8_t *dst,
    uint32_t dstBitOffset,
    uint32_t bitCount)
{
    for (uint32_t i = 0; i < bitCount; ++i)
    {
        uint32_t sBit = srcBitOffset + i;
        uint32_t dBit = dstBitOffset + i;

        bool bit = false;
        if (src)
        {
            uint32_t sByte = sBit / 8;
            uint32_t sBitInByte = sBit % 8;
            bit = ((src[sByte] >> (7 - sBitInByte)) & 0x1) != 0;
        }

        uint32_t dByte = dBit / 8;
        uint32_t dBitInByte = dBit % 8;
        if (bit)
        {
            dst[dByte] |= (1 << (7 - dBitInByte));
        }
        else
        {
            dst[dByte] &= static_cast<uint8_t>(~(1 << (7 - dBitInByte)));
        }
    }
}

uint32_t PktDataValue::ToU32(void) const
{
    uint32_t bitPos = m_bitOffset;
    uint32_t noBits = Schema()->BitCount();
    uint32_t result = 0;

    while (noBits)
    {
        result <<= 1;
        if (BitIsSet(GetBuffer(), bitPos))
        {
            result |= 0x1;
        }

        bitPos++;
        noBits--;
    }
    return result;
}

int32_t PktDataValue::ToS32(void) const
{
    uint32_t bitPos = m_bitOffset;
    uint32_t noBits = Schema()->BitCount();
    int32_t result = 0;
    bool isNegative = BitIsSet(GetBuffer(), bitPos++);
    while (noBits)
    {
        result <<= 1;
        if (BitIsSet(GetBuffer(), bitPos))
        {
            result |= 0x1;
        }

        bitPos++;
        noBits--;
    }

    if (isNegative)
    {
        // Sign extend
        uint32_t signExtensionMask = 0xFFFFFFFF
            << (32 - (bitPos - m_bitOffset));
        result |= signExtensionMask;
    }
    return result;
}

uint32_t PktDataValue::ToByteArray(uint8_t *pBuffer, uint32_t offsetBits) const
{
    assert((BitCount() + offsetBits) / 8 <= 2000);

    const uint8_t *pBuf = GetBuffer();

    if ((offsetBits % 8 == 0) && (m_bitOffset % 8 == 0) &&
        (Schema()->BitCount() % 8 == 0))
    {
        // Byte aligned copy
        uint32_t byteOffsetSrc = m_bitOffset / 8;
        uint32_t byteOffsetDst = offsetBits / 8;
        uint32_t byteCount = Schema()->BitCount() / 8;
        memcpy(&pBuffer[byteOffsetDst], &pBuf[byteOffsetSrc], byteCount);
        return offsetBits + Schema()->BitCount();
    }
    else
    {
        BitCopy(pBuf,
            m_bitOffset,
            pBuffer,
            offsetBits,
            Schema()->BitCount());
    }

    return offsetBits + Schema()->BitCount();
}

MACAddress PktDataValue::ToMacAddress(void) const
{
    uint8_t tmpBuffer[MAC_ADDRESS_SIZE];
    ToByteArray(tmpBuffer, 0);
    MACAddress mac;
    mac.FromByteArray(tmpBuffer);
    return mac;
}

IPv4Address PktDataValue::ToIPv4Address(void) const
{
    uint8_t tmpBuffer[IPV4_ADDRESS_SIZE];
    ToByteArray(tmpBuffer, 0);
    IPv4Address ipv4;
    ipv4.FromByteArray(tmpBuffer);
    return ipv4;
}

IPv6Address PktDataValue::ToIPv6Address(void) const
{
    uint8_t tmpBuffer[IPV6_ADDRESS_SIZE];
    ToByteArray(tmpBuffer, 0);
    IPv6Address ipv6;
    ipv6.FromByteArray(tmpBuffer);
    return ipv6;
}

std::string PktDataValue::ToString(void) const
{
    std::stringstream ss;
    ss << *this;
    return ss.str();
}

int PktDataValue::FromString(std::string str)
{
    if (Schema()->BitCount() == 0)
    {
        m_bufferSizeBytes = ETH_MAX_PKT_LEN_B;
    }
    else
    {
        m_bufferSizeBytes = (Schema()->BitCount() + 7) / 8;
    }

    m_pInternalBuffer = new uint8_t[m_bufferSizeBytes];
    memset(m_pInternalBuffer, 0, m_bufferSizeBytes);
    m_isBufferExternal = false;

    switch (Schema()->DataType())
    {
    case DataTypeInteger:
    {
        int32_t val = std::stoi(str, nullptr, 0);
        uint32_t leftAlignedVal = static_cast<uint32_t>(val)
            << (32 - Schema()->BitCount());

        uint32_t dstBitPos = m_bitOffset;
        for (uint32_t srcBitPos = 0; srcBitPos < Schema()->BitCount();
            srcBitPos++)
        {
            if (leftAlignedVal & (1 << (31 - srcBitPos)))
            {
                BitSet(m_pInternalBuffer, dstBitPos);
            }
            dstBitPos++;
        }
    }
    break;

    case DataTypeUnsigned:
    {
        uint32_t val = std::stoul(str, nullptr, 0);

        uint32_t leftAlignedVal = static_cast<uint32_t>(val)
            << (32 - Schema()->BitCount());

        uint32_t dstBitPos = m_bitOffset;
        for (uint32_t srcBitPos = 0; srcBitPos < Schema()->BitCount();
            srcBitPos++)
        {
            if (leftAlignedVal & (1 << (31 - srcBitPos)))
            {
                BitSet(m_pInternalBuffer, dstBitPos);
            }
            dstBitPos++;
        }
    }
    break;

    case DataTypeMacAddr:
    {
        MACAddress mac;
        if (mac.FromString(str.c_str()) != STATUS_OK)
        {
            return -1;
        }
        mac.ToByteArray(m_pInternalBuffer);
    }
    break;

    case DataTypeIpv4Addr:
    {
        IPv4Address ipv4;
        if (ipv4.FromString(str.c_str()) != STATUS_OK)
        {
            return -1;
        }
        ipv4.ToByteArray(m_pInternalBuffer);
    }
    break;

    case DataTypeIpv6Addr:
    {
        IPv6Address ipv6;
        if (ipv6.FromString(str.c_str()) != STATUS_OK)
        {
            return -1;
        }
        ipv6.ToByteArray(m_pInternalBuffer);
    }
    break;

    case DataTypeByteArray:
    {
        if (Schema()->DataFormat() == DataFormatHex)
        {
            strRemoveNonHex(str);
        }

        // Expecting hex string
        uint32_t strLen = str.length();
        uint32_t strByteCnt = strLen / 2;

        uint32_t bitCount = Schema()->BitCount();

        if (bitCount == 0)
        {
            bitCount = strByteCnt * 8;
        }

        uint32_t byteCnt = (bitCount + 7) / 8;
        uint32_t byteOffset = m_bitOffset / 8;

        if (strByteCnt > byteCnt)
        {
            std::cerr << "PktDataValue::FromString: input string too long "
                         "for field"
                      << std::endl;
            return -1;
        }

        for (uint32_t i = 0; i < byteCnt; i++)
        {
            std::string byteStr = str.substr(i * 2, 2);
            uint8_t byteVal =
                static_cast<uint8_t>(std::stoul(byteStr, nullptr, 16));
            m_pInternalBuffer[byteOffset + i] = byteVal;
        }
    }
    break;

    default:
        return -1;
    };

    m_isValid = true;
    return 0;
}

std::ostream &operator<<(std::ostream &os, const PktDataValue &val)
{
    /*
        DataFormatUnknown,
    DataFormatHidden,
    DataFormatDec,
    DataFormatMacAddr,
    DataFormatIpv4Addr,
    DataFormatIpv6Addr,
    DataFormatHex,
    DataFormatMplsLabel
    */

    if (val.Schema()->DataFormat() == DataFormatHidden)
    {
        return os;
    }

    switch (val.Schema()->DataType())
    {
    case DataTypeInteger:
        if (val.Schema()->DataFormat() == DataFormatDec)
        {
            os << std::dec << val.ToS32();
        }
        else
        {
            uint32_t byteWidth = (val.Schema()->BitCount() + 7) / 8;
            os << "0x" << std::setfill('0') << std::setw(byteWidth * 2)
               << std::hex << val.ToS32();
        }
        break;

    case DataTypeUnsigned:
        if (val.Schema()->DataFormat() == DataFormatDec)
        {
            os << std::dec << val.ToU32();
        }
        else if (val.Schema()->DataFormat() == DataFormatMplsLabel)
        {
            MplsLabel mplsLabel(val.ToU32());
            os << mplsLabel;
        }
        else
        {
            uint32_t byteWidth = (val.Schema()->BitCount() + 7) / 8;
            os << "0x" << std::setfill('0') << std::setw(byteWidth * 2)
               << std::hex << val.ToU32();
        }
        break;
    case DataTypeMacAddr:
    {
        os << val.ToMacAddress();
    }
    break;
    case DataTypeIpv4Addr:
    {
        os << val.ToIPv4Address();
    }
    break;
    case DataTypeIpv6Addr:
    {
        os << val.ToIPv6Address();
    }
    break;
    case DataTypeByteArray:
    {
        uint8_t byteOffset = ((val.m_bitOffset + 7) / 8);
        uint8_t byteCnt = ((val.Schema()->BitCount() + 7) / 8);
        HexDump(&val.GetBuffer()[byteOffset], byteCnt, os);
    }
    break;

    default:
        os << "<unknown type>";
        break;
    };

    return os;
}

constexpr std::string_view DataTypeToString(DataType_t dataType)
{
    switch (dataType)
    {
    case DataTypeInteger:
        return "integer";
        break;
    case DataTypeUnsigned:
        return "unsigned";
        break;
    case DataTypeMacAddr:
        return "mac-address";
        break;
    case DataTypeIpv4Addr:
        return "ipv4-address";
        break;
    case DataTypeIpv6Addr:
        return "ipv6-address";
        break;
    case DataTypeByteArray:
        return "bytearray";
        break;
    default:
        return "unknown";
    }
}

DataType_t DataTypeFromString(const std::string &str)
{
    if (str == "integer")
    {
        return DataTypeInteger;
    }
    else if (str == "unsigned")
    {
        return DataTypeUnsigned;
    }
    else if (str == "mac-address")
    {
        return DataTypeMacAddr;
    }
    else if (str == "ipv4-address")
    {
        return DataTypeIpv4Addr;
    }
    else if (str == "ipv6-address")
    {
        return DataTypeIpv6Addr;
    }
    else if (str == "bytearray")
    {
        return DataTypeByteArray;
    }
    else
    {
        return DataTypeUnknown;
    }
}

constexpr std::string_view DataFormatToString(DataFormat_t dataFormat)
{
    switch (dataFormat)
    {
    case DataFormatHidden:
        return "hidden";
        break;
    case DataFormatDec:
        return "dec";
        break;
    case DataFormatMacAddr:
        return "mac-address";
        break;
    case DataFormatIpv4Addr:
        return "ipv4-address";
        break;
    case DataFormatIpv6Addr:
        return "ipv6-address";
        break;
    case DataFormatHex:
        return "hex";
        break;
    case DataFormatMplsLabel:
        return "mpls-label";
        break;
    default:
        return "unknown";
    }
}

DataFormat_t DataFormatFromString(const std::string &str)
{
    if (str == "hidden")
    {
        return DataFormatHidden;
    }
    else if (str == "dec")
    {
        return DataFormatDec;
    }
    else if (str == "mac-address")
    {
        return DataFormatMacAddr;
    }
    else if (str == "ipv4-address")
    {
        return DataFormatIpv4Addr;
    }
    else if (str == "hex")
    {
        return DataFormatHex;
    }
    else if (str == "mpls-label")
    {
        return DataFormatMplsLabel;
    }
    else
    {
        return DataFormatUnknown;
    }
}

DataFormat_t DataTypeDefaultFormat(DataType_t dataType)
{
    switch (dataType)
    {
    case DataTypeInteger:
        return DataFormatDec;
        break;
    case DataTypeUnsigned:
        return DataFormatDec;
        break;
    case DataTypeMacAddr:
        return DataFormatMacAddr;
        break;
    case DataTypeIpv4Addr:
        return DataFormatIpv4Addr;
        break;
    case DataTypeByteArray:
        return DataFormatHex;
        break;
    default:
        return DataFormatHidden;
    }
}

bool PktDataValue::IsValid(void) const
{
    return m_isValid;
}

uint32_t PktDataValue::BitOffset(void) const
{
    return m_bitOffset;
}

uint32_t PktDataValue::BitCount(void) const
{
    return m_bitCount;
}