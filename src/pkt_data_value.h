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
#include "ipv4_address.h"
#include "ipv6_address.h"
#include "mac_address.h"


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


constexpr std::string_view DataTypeToString(DataType_t dataType);
DataType_t DataTypeFromString(const std::string &str);

constexpr std::string_view DataFormatToString(DataFormat_t dataFormat);
DataFormat_t DataFormatFromString(const std::string &str);

DataFormat_t DataTypeDefaultFormat(DataType_t dataType);


#endif