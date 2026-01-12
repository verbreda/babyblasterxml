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

#include <cstring>
#include <iostream>
#include <iomanip>
using namespace std;


PktDataValue::PktDataValue(void): valByteArray(nullptr)
{
    dataType = DataTypeUnknown;
    dataFormat = DataFormatUnknown;
    lengthBits = 0;
    // valByteArray = nullptr;
    color=ColorDefault;
}

PktDataValue::PktDataValue(uint32_t val, DataFormat_t format)
{
    dataType = DataTypeUnsigned;
    dataFormat = format;
    lengthBits = 32;
    valUnsigned = val;
    color = ColorDefault;
}

void PktDataValue::SetFormat(DataFormat_t format)
{
    dataFormat = format;
}

void PktDataValue::SetColor(Color_t color)
{
    this->color = color;
}


PktDataValue::PktDataValue(int32_t val, DataFormat_t format)
{
    dataType = DataTypeInteger;
    dataFormat = format;
    lengthBits = 32;
    valSigned = val;
    color=ColorDefault;
}


PktDataValue::PktDataValue(MACAddress val)
{
    dataType = DataTypeMacAddr;
    dataFormat = DataFormatMacAddr;
    lengthBits = 48;
    valMacAddress = val;
    color=ColorDefault;
}


PktDataValue::PktDataValue(IPv4Address val)
{
    dataType = DataTypeIpv4Addr;
    dataFormat = DataFormatIpv4Addr;
    lengthBits = 32;
    valIpv4Address = val;
    color=ColorDefault;
}

PktDataValue::PktDataValue(IPv6Address val)
{
    dataType = DataTypeIpv6Addr;
    dataFormat = DataFormatIpv6Addr;
    lengthBits = 128;
    valIpv6Address = val;
    color=ColorDefault;
}

PktDataValue::PktDataValue(const uint8_t* val, uint32_t lenBits)
{
    dataType = DataTypeByteArray;
    dataFormat = DataFormatHex;
    lengthBits = lenBits;
    valByteArray = val;
    color=ColorDefault;
}

PktDataValue::~PktDataValue()
{
}

PktDataValue & PktDataValue::operator=(const PktDataValue& other)
{
    dataType = other.dataType;
    dataFormat = other.dataFormat;
    lengthBits = other.lengthBits;

    switch(dataType)
    {
        case DataTypeByteArray:
            valByteArray = other.valByteArray;
            break;
        case DataTypeUnsigned:
            valUnsigned = other.valUnsigned;
            break;
        case DataTypeInteger:
            valSigned = other.valSigned;
            break;
        case DataTypeMacAddr:
            valMacAddress = other.valMacAddress;
            break;
        case DataTypeIpv4Addr:
            valIpv4Address = other.valIpv4Address;
            break;
        case DataTypeIpv6Addr:
            valIpv6Address = other.valIpv6Address;
            break;
        default:
            //do nothing
            break;
    }
    return *this;
}


bool PktDataValue::operator==(const PktDataValue& other) const
{
    switch (dataType)
    {
        case DataTypeByteArray:
            if(lengthBits != other.lengthBits)
            {
                return false;
            }
            return (memcmp(valByteArray, other.valByteArray, (lengthBits + 7) / 8) == 0);
            break;
        case DataTypeUnsigned:
            return (valUnsigned == other.valUnsigned);
            break;
        case DataTypeInteger:
            return (valSigned == other.valSigned);
            break;
        case DataTypeMacAddr:
            return (valMacAddress == other.valMacAddress);
            break;
        case DataTypeIpv4Addr:
            return (valIpv4Address == other.valIpv4Address);
            break;
        case DataTypeIpv6Addr:
            return (valIpv6Address == other.valIpv6Address);
            break;
        default:
            return false;
    }
}

bool PktDataValue::operator!=(const PktDataValue& other)
{
    return !(*this == other);
}

bool PktDataValue::operator<(const PktDataValue& other)
{
    switch (dataType)
    {
        case DataTypeUnsigned:
            return (valUnsigned < other.valUnsigned);
            break;
        case DataTypeInteger:
            return (valSigned < other.valSigned);
            break;
        case DataTypeMacAddr:
            return (valMacAddress < other.valMacAddress);
            break;
        case DataTypeIpv4Addr:
            return (valIpv4Address < other.valIpv4Address);
            break;
        case DataTypeIpv6Addr:
            return (valIpv6Address < other.valIpv6Address);
            break;
        default:
            //other data types not supported for comparison
            return false;
    }
}

bool PktDataValue::operator>(const PktDataValue& other)
{
    switch (dataType)
    {
        case DataTypeUnsigned:
            return (valUnsigned > other.valUnsigned);
            break;
        case DataTypeInteger:
            return (valSigned > other.valSigned);
            break;
        case DataTypeMacAddr:
            return (valMacAddress > other.valMacAddress);
            break;
        case DataTypeIpv4Addr:
            return (valIpv4Address > other.valIpv4Address);
            break;
        case DataTypeIpv6Addr:
            return (valIpv6Address > other.valIpv6Address);
            break;
        default:
            //other data types not supported for comparison
            return false;
    }
}

bool PktDataValue::operator>=(const PktDataValue& other)
{
    switch (dataType)
    {
        case DataTypeUnsigned:
            return (valUnsigned >= other.valUnsigned);
            break;
        case DataTypeInteger:
            return (valSigned >= other.valSigned);
            break;
        case DataTypeMacAddr:
            return (valMacAddress >= other.valMacAddress);
            break;
        case DataTypeIpv4Addr:
            return (valIpv4Address >= other.valIpv4Address);
            break;
        case DataTypeIpv6Addr:
            return (valIpv6Address >= other.valIpv6Address);
            break;
        default:
            //other data types not supported for comparison
            return false;
    }
}

bool PktDataValue::operator<=(const PktDataValue& other)
{
    switch (dataType)
    {
        case DataTypeUnsigned:
            return (valUnsigned <= other.valUnsigned);
            break;
        case DataTypeInteger:
            return (valSigned <= other.valSigned);
            break;
        case DataTypeMacAddr:
            return (valMacAddress <= other.valMacAddress);
            break;
        case DataTypeIpv4Addr:
            return (valIpv4Address <= other.valIpv4Address);
            break;
        case DataTypeIpv6Addr:
            return (valIpv6Address <= other.valIpv6Address);
            break;
        default:
            //other data types not supported for comparison
            return false;
    }
}

std::ostream& HexLine(const uint8_t* pPtr, uint32_t lenBytes, std::ostream& os)
{
    for(uint32_t i = 0; i < lenBytes; i++)
    {
        os << std::hex << std::noshowbase << std::setw(2) << std::setfill('0') << (unsigned int)pPtr[i] << " ";
    }
    return os;
}


std::ostream& HexDump(const uint8_t* pPtr, uint32_t lenBytes, std::ostream& os)
{
    uint32_t displayMaxBytes = ((lenBytes + 15)/16)*16;

    for(uint32_t i = 0; i < displayMaxBytes; i++)
    {
        if(i < lenBytes)
        {
            os << std::hex << std::noshowbase << std::setw(2) << std::setfill('0') << (unsigned int)pPtr[i] << " ";
        }
        else
        {
            os << "   ";
        }
        

        if((i+1) % 16 == 0)
        {
            os << "  ";
            for(uint32_t j = i - 15; j <= i; j++)
            {
                if(j < lenBytes)
                {
                    if(isprint(pPtr[j]))
                    {
                        os << (char)pPtr[j];
                    }
                    else
                    {
                        os << ".";
                    }
                }
                else
                {
                    os << " ";
                }
            }

            if(i!= (displayMaxBytes - 1))
            {
                os << endl;
            }
            
        }
    }
    return os;
}

string PktDataValue::ToString(void)
{
    std::stringstream ss;
    ss << *this;
    return ss.str();
}

std::ostream& operator<<(std::ostream& os, const PktDataValue& val)
{

    
    switch(val.dataType)
    {
        case DataTypeInteger:
            if(val.dataFormat == DataFormatHex)
            {
                os << std::hex << std::showbase <<  val.valUnsigned;
            }
            else
            {
                os << std::dec << val.valSigned;
            }
            break;
        case DataTypeUnsigned:
            if(val.dataFormat == DataFormatHex)
            {
                os << std::hex << std::showbase << val.valUnsigned;
            }
            else
            {
                os << std::dec << val.valUnsigned;
            }
            break;
        case DataTypeMacAddr:
            os << val.valMacAddress;
            break;
        case DataTypeIpv4Addr:
            os << val.valIpv4Address;
            break;
        case DataTypeByteArray:
            if(val.lengthBits < 80)
            {
                HexLine(val.valByteArray, (val.lengthBits + 7) / 8, os);
            }
            else
            {
                os << endl;
                HexDump(val.valByteArray, (val.lengthBits + 7) / 8, os);
            }
            break;
        default:
            os << "<unknown>";
            break;
    }

    return os;
}



constexpr string_view DataTypeToString(DataType_t dataType)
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

DataType_t DataTypeFromString(string str)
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


constexpr string_view DataFormatToString(DataFormat_t dataFormat)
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
    default:
        return "unknown";
    }
}

DataFormat_t DataFormatFromString(string str)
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