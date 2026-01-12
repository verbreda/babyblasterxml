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
#include <sstream>

IPv6Address::IPv6Address()
{
    Zero();
}

std::string IPv6Address::ToString(void) const
{
    std::stringstream ss;

    uint16_t addr16[8];
    for(int i = 0; i < IPV6_ADDRESS_SIZE; i+=2)
    {
        addr16[i/2] = PACK_U16_ARR(ipAddr, i);
    }

    int longestZeroCnt = 0;
    int longestZeroStartIdx = -1;

    int currentZeroCnt = 0;
    int currentZeroStartIdx = -1;
    
    bool zeroCountInProgress = false;

    for(int i = 0; i < 8; i++)
    {
        if(zeroCountInProgress)
        {
            if(addr16[i] == 0)
            {
                currentZeroCnt++;
            }
            else
            {
                if((currentZeroCnt > longestZeroCnt) || (longestZeroCnt == -1))
                {
                    longestZeroCnt = currentZeroCnt;
                    longestZeroStartIdx = currentZeroStartIdx;
                }
                zeroCountInProgress = false;
            }
        }
        else
        {
            if(addr16[i] == 0)
            {
                currentZeroStartIdx = i;
                currentZeroCnt = 1;
                zeroCountInProgress = true;
            }
        }
    }

    //If we ended on a zero
    if(zeroCountInProgress)
    {
        if(currentZeroCnt > longestZeroCnt)
        {
            longestZeroCnt = currentZeroCnt;
            longestZeroStartIdx = currentZeroStartIdx;
        }
        zeroCountInProgress = false;
    }

    for(int i = 0; i < 8; i++)
    {
        if(i == longestZeroStartIdx)
        {
            ss << ":";

            i += (longestZeroCnt-1);
        }
        else
        {
            ss << std::hex << addr16[i];
            if(i < 8-1)
            {
                ss << ":";
            }
        }
    }

    return ss.str();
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

uint32_t IPv6Address::ToUint32(void) const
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

void IPv6Address::ToByteArray(uint8_t * const pArray) const
{
    memcpy(pArray, ipAddr, IPV6_ADDRESS_SIZE);
}

void IPv6Address::operator=(const IPv6Address& other) 
{ 
    memcpy(ipAddr, other.ipAddr, IPV6_ADDRESS_SIZE);
}

IPv6Address & IPv6Address::operator=(uint32_t val) 
{ 
    FromUint32(val);
    return *this;
}

bool IPv6Address::operator==(const IPv6Address& other) const
{
    return (memcmp(ipAddr, other.ipAddr, IPV6_ADDRESS_SIZE)==0);
}

bool IPv6Address::operator!=(const IPv6Address& other) const
{
    return (memcmp(ipAddr, other.ipAddr, IPV6_ADDRESS_SIZE)!=0);
}

bool IPv6Address::operator<(const IPv6Address& other) const
{
    return (memcmp(ipAddr, other.ipAddr, IPV6_ADDRESS_SIZE) < 0);
}

bool IPv6Address::operator>(const IPv6Address& other) const
{
    return (memcmp(ipAddr, other.ipAddr, IPV6_ADDRESS_SIZE) > 0);
}

bool IPv6Address::operator>=(const IPv6Address& other) const
{
    return (memcmp(ipAddr, other.ipAddr, IPV6_ADDRESS_SIZE) >= 0);
}

bool IPv6Address::operator<=(const IPv6Address& other) const
{
    return (memcmp(ipAddr, other.ipAddr, IPV6_ADDRESS_SIZE) <= 0);
}

std::ostream& operator<<(std::ostream& os, const IPv6Address& ipv6Address)
{
    os << ipv6Address.ToString();
    return os;
}
