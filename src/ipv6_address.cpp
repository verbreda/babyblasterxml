/*
The MIT License (MIT)

Copyright (c) 2023 David Verbree

Permission is hereby granted, free of charge, to any person obtaining a copy of 
this software and associated documentation files (the "Software"), to deal in 
the Software without restriction, including without limitation the rights to 
use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies of
the Software, and to permit persons to whom the Software is furnished to do so, 
subject to the following conditions:

The above copyright notice and this permission notice shall be included in all 
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR 
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, 
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE 
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER 
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, 
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE 
SOFTWARE.
*/

#include "ipv6_address.h"
#include <cstring>
#include <cstdio>

IPv6Address::IPv6Address()
{
    Zero();
}

void IPv6Address::ToString(char * str)
{
    sprintf(str, IPV6_FORMAT, IPV6_VARS(ipAddr));
}

void IPv6Address::Zero()
{
    memset(ipAddr, 0, IPV6_ADDRESS_SIZE);
}

Status_t IPv6Address::FromString(const char * const str)
{
    if(8 == sscanf(str, IPV6_FORMAT, 
        &ipAddr[0], &ipAddr[1], &ipAddr[2], &ipAddr[3],
        &ipAddr[4], &ipAddr[5], &ipAddr[6], &ipAddr[7]))
        {
            return STATUS_OK;
        }
    else
    {
        return STATUS_ERROR;
    }
}

uint32_t IPv6Address::ToUint32(void)
{
    return PACK_U32_ARR(ipAddr, 0);
}

void IPv6Address::FromUint32(uint32_t val)
{
    UNPACK_U32_ARR(ipAddr, 0, val);
}

void IPv6Address::FromByteArray(const uint8_t * const pArray)
{
    memcpy(ipAddr, pArray, IPV6_ADDRESS_SIZE);
}

void IPv6Address::ToByteArray(uint8_t * const pArray)
{
    memcpy(pArray, ipAddr, IPV6_ADDRESS_SIZE);
}

void IPv6Address::operator=(const IPv6Address& other) 
{ 
    memcpy(ipAddr, other.ipAddr, IPV6_ADDRESS_SIZE);
}

void IPv6Address::operator=(uint32_t val) 
{ 
    FromUint32(val);
}

bool IPv6Address::operator==(const IPv6Address& other) 
{
    return (memcmp(ipAddr, other.ipAddr, IPV6_ADDRESS_SIZE)==0);
}

bool IPv6Address::operator!=(const IPv6Address& other) 
{
    return (memcmp(ipAddr, other.ipAddr, IPV6_ADDRESS_SIZE)!=0);
}

bool IPv6Address::operator<(const IPv6Address& other)
{
    return (memcmp(ipAddr, other.ipAddr, IPV6_ADDRESS_SIZE) < 0);
}

bool IPv6Address::operator>(const IPv6Address& other)
{
    return (memcmp(ipAddr, other.ipAddr, IPV6_ADDRESS_SIZE) > 0);
}

bool IPv6Address::operator>=(const IPv6Address& other)
{
    return (memcmp(ipAddr, other.ipAddr, IPV6_ADDRESS_SIZE) >= 0);
}

bool IPv6Address::operator<=(const IPv6Address& other)
{
    return (memcmp(ipAddr, other.ipAddr, IPV6_ADDRESS_SIZE) <= 0);
}