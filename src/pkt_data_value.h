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
 * AUTHORS OR COPYpRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 ******************************************************************************/

#ifndef PKTDATA_VALUE_H
#define PKTDATA_VALUE_H

#include <string>

#include <iostream>
#include <ostream>

#include "common.h"
#include "mac_address.h"
#include "ipv4_address.h"
#include "ipv6_address.h"
#include "colors.h"

enum DataType_t
{
    DataTypeUnknown,
    DataTypeInteger,
    DataTypeUnsigned,
    DataTypeMacAddr,
    DataTypeIpv4Addr,
    DataTypeIpv6Addr,
    DataTypeByteArray
};

enum DataFormat_t
{
    DataFormatUnknown,
    DataFormatHidden,
    DataFormatDec,
    DataFormatMacAddr,
    DataFormatIpv4Addr,
    DataFormatIpv6Addr,
    DataFormatHex,
    DataFormatMplsLabel
};



class PktDataValue
{
    const uint8_t * m_pBuffer;
    uint32_t m_bitOffset;
    uint32_t m_bitCount;
    DataType_t m_dataType;
    DataFormat_t m_dataFormat;
    bool m_isValid = false;


    public:
    PktDataValue();

    PktDataValue(const uint8_t *pBuffer,
        uint32_t bitOffset, uint32_t bitCount,
        DataType_t type, DataFormat_t format = DataFormatDec);


    PktDataValue(uint32_t valUnsigned, uint32_t bitCount,
        DataType_t type, DataFormat_t format);

    PktDataValue(DataType_t type, DataFormat_t format, uint32_t bitCount);

    bool IsValid(void) const { return m_isValid; }

    DataType_t DataType(void) const { return m_dataType; }
    DataFormat_t DataFormat(void) const { return m_dataFormat; }
    uint32_t BitOffset(void) const { return m_bitOffset; }
    uint32_t BitCount(void) const  { return m_bitCount; }

    void SetFormat(DataFormat_t format);

    bool operator==(const PktDataValue&) const;
    bool operator!=(const PktDataValue& other) const;
    bool operator<(const PktDataValue& other) const;
    bool operator>(const PktDataValue& other) const;
    bool operator>=(const PktDataValue& other) const;
    bool operator<=(const PktDataValue& other) const;

    std::string ToString(void) const;
    int FromString(std::string str);
    uint32_t ToU32(void) const ;
    int32_t ToS32(void) const;
    MACAddress ToMacAddress(void) const;
    IPv4Address ToIPv4Address(void) const;
    IPv6Address ToIPv6Address(void) const;
    uint32_t ToByteArray(uint8_t * pBuffer, uint32_t bitOffset) const;


    friend std::ostream& operator<<(std::ostream& os, const PktDataValue& val);
};


namespace std {
    template <>
    struct hash<PktDataValue> {
        std::size_t operator()(const PktDataValue& v) const noexcept {
            size_t h = std::hash<uint32_t>{}(v.BitCount());

            switch(v.DataType())
            {
                case DataTypeInteger:
                    hash_combine(h, v.ToS32());
                    break;
                case DataTypeUnsigned:
                    hash_combine(h, v.ToU32());
                    break;
                case DataTypeMacAddr:
                    hash_combine(h, v.ToMacAddress());
                    break;
                case DataTypeIpv4Addr:
                    hash_combine(h, v.ToIPv4Address());
                    break;
                case DataTypeIpv6Addr:
                    hash_combine(h, v.ToIPv6Address());
                    break;
                case DataTypeByteArray:
                    //TODO
                    //hash_combine(h, v.ToMacAddress());
                    break;
                default:
                    break;
            }

            return h;
        }
    };

    template <>
    struct hash<MACAddress> {
        std::size_t operator()(const MACAddress& v) const noexcept {

            uint8_t byteArray[MAC_ADDRESS_SIZE];
            v.ToByteArray(byteArray);
            size_t h = std::hash<uint8_t>{}(byteArray[0]);

            for(uint32_t i = 1; i < MAC_ADDRESS_SIZE; i++)
            {
                hash_combine(h, byteArray[i]);
            }

            return h;
        }
    };
    template <>
    struct hash<IPv4Address> {
        std::size_t operator()(const IPv4Address& v) const noexcept {

            uint8_t byteArray[IPV4_ADDRESS_SIZE];
            v.ToByteArray(byteArray);
            size_t h = std::hash<uint8_t>{}(byteArray[0]);

            for(uint32_t i = 1; i < IPV4_ADDRESS_SIZE; i++)
            {
                hash_combine(h, byteArray[i]);
            }

            return h;
        }
    };
    template <>
    struct hash<IPv6Address> {
        std::size_t operator()(const IPv6Address& v) const noexcept {

            uint8_t byteArray[IPV6_ADDRESS_SIZE];
            v.ToByteArray(byteArray);
            size_t h = std::hash<uint8_t>{}(byteArray[0]);

            for(uint32_t i = 1; i < IPV6_ADDRESS_SIZE; i++)
            {
                hash_combine(h, byteArray[i]);
            }

            return h;
        }
    };
}


constexpr std::string_view DataTypeToString(DataType_t dataType);
DataType_t DataTypeFromString(std::string str);

constexpr std::string_view DataFormatToString(DataFormat_t dataFormat);
DataFormat_t DataFormatFromString(std::string str);

DataFormat_t DataTypeDefaultFormat(DataType_t dataType);

#endif