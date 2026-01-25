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
#include <variant>
using namespace std;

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



struct PktDataValue
{
    DataType_t dataType;
    DataFormat_t dataFormat;
    uint32_t lengthBits;
    

    using PktDataValueType = std::variant<
        const uint8_t*,
        uint32_t,
        int32_t,
        MACAddress,
        IPv4Address,
        IPv6Address>;

    PktDataValueType value;

    PktDataValue();
    PktDataValue(const PktDataValue & val) = default;
    PktDataValue(uint32_t val, DataFormat_t format = DataFormatDec);
    PktDataValue(int32_t val, DataFormat_t format = DataFormatDec);
    PktDataValue(MACAddress val);
    PktDataValue(IPv4Address val);
    PktDataValue(IPv6Address val);
    PktDataValue(const uint8_t* val, uint32_t lenBits);
    ~PktDataValue();

    void SetFormat(DataFormat_t format);

    PktDataValue & operator=(const PktDataValue& other);
    bool operator==(const PktDataValue&) const;
    bool operator!=(const PktDataValue& other) const;
    bool operator<(const PktDataValue& other) const;
    bool operator>(const PktDataValue& other) const;
    bool operator>=(const PktDataValue& other) const;
    bool operator<=(const PktDataValue& other) const;
        
    string ToString(void);
    

    friend std::ostream& operator<<(std::ostream& os, const PktDataValue& val);
};


namespace std {
    template <>
    struct hash<PktDataValue> {
        std::size_t operator()(const PktDataValue& v) const noexcept {
            size_t h = std::hash<uint32_t>{}(v.lengthBits);

            try 
            {
                const uint8_t* pByteArray = std::get<const uint8_t*>(v.value); 
                for(uint32_t i = 0; i < (v.lengthBits + 7) / 8; i++)
                {
                    hash_combine(h, pByteArray[i]);
                    return h;
                }
            } 
            catch (const std::bad_variant_access& ex)
            {}

            try 
            {
                hash_combine(h, std::get<uint32_t>(v.value));
                return h;
            } 
            catch (const std::bad_variant_access& ex)
            {}

            try 
            {
                hash_combine(h, std::get<int32_t>(v.value));
                return h;
            } 
            catch (const std::bad_variant_access& ex)
            {}

            try 
            {
                hash_combine(h, std::get<MACAddress>(v.value));
                return h;
            } 
            catch (const std::bad_variant_access& ex)
            {}

            try 
            {
                hash_combine(h, std::get<IPv4Address>(v.value));
                return h;
            } 
            catch (const std::bad_variant_access& ex)
            {}

            try 
            {
                hash_combine(h, std::get<IPv6Address>(v.value));
                return h;
            } 
            catch (const std::bad_variant_access& ex)
            {}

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


constexpr string_view DataTypeToString(DataType_t dataType);
DataType_t DataTypeFromString(string str);

constexpr string_view DataFormatToString(DataFormat_t dataFormat);
DataFormat_t DataFormatFromString(string str);

DataFormat_t DataTypeDefaultFormat(DataType_t dataType);

#endif