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

#include "ipv4_address.h"
#include "mac_address.h"
#include <arpa/inet.h>
#include <cstdio>
#include <cstring>

IPv4Address::IPv4Address()
{
    Zero();
}

IPv4Address::IPv4Address(uint8_t b0, uint8_t b1, uint8_t b2, uint8_t b3)
{
    ipAddr[0] = b0;
    ipAddr[1] = b1;
    ipAddr[2] = b2;
    ipAddr[3] = b3;
}

std::string IPv4Address::ToString() const
{
    char str[INET_ADDRSTRLEN];
    if (inet_ntop(AF_INET, ipAddr, str, sizeof(str)) == nullptr)
    {
        return std::string();
    }
    return std::string(str);
}

void IPv4Address::Zero()
{
    memset(ipAddr, 0, IPV4_ADDRESS_SIZE);
}

bool IPv4Address::IsMulticast(void)
{
    if ((ipAddr[0] & 0xe0) == 0xe0)
    {
        return true;
    }
    else
    {
        return false;
    }
}

MACAddress IPv4Address::ToMulticastMac(void) const
{
    uint8_t newMac[MAC_ADDRESS_SIZE];
    newMac[0] = 0x01;
    newMac[1] = 0x00;
    newMac[2] = 0x5E;
    newMac[3] = ipAddr[1] & 0x7F;
    newMac[4] = ipAddr[2];
    newMac[5] = ipAddr[3];
    return MACAddress(newMac);
}

Status_t IPv4Address::FromString(const char *const str)
{
    if (str == nullptr)
    {
        return STATUS_ERROR;
    }

    struct in_addr parsed;
    if (inet_pton(AF_INET, str, &parsed) != 1)
    {
        return STATUS_ERROR;
    }

    memcpy(ipAddr, &parsed, IPV4_ADDRESS_SIZE);
    return STATUS_OK;
}

uint32_t IPv4Address::ToUint32(void) const
{
    return PACK_U32_ARR(ipAddr, 0);
}

void IPv4Address::FromUint32(uint32_t val)
{
    UNPACK_U32_ARR(ipAddr, 0, val);
}

void IPv4Address::FromByteArray(const uint8_t *const pArray)
{
    memcpy(ipAddr, pArray, IPV4_ADDRESS_SIZE);
}

void IPv4Address::ToByteArray(uint8_t *const pArray) const
{
    memcpy(pArray, ipAddr, IPV4_ADDRESS_SIZE);
}

void IPv4Address::operator=(const IPv4Address &other)
{
    memcpy(ipAddr, other.ipAddr, IPV4_ADDRESS_SIZE);
}

IPv4Address &IPv4Address::operator=(uint32_t val)
{
    FromUint32(val);
    return *this;
}

bool IPv4Address::operator==(const IPv4Address &other) const
{
    return (memcmp(ipAddr, other.ipAddr, IPV4_ADDRESS_SIZE) == 0);
}

bool IPv4Address::operator!=(const IPv4Address &other) const
{
    return (memcmp(ipAddr, other.ipAddr, IPV4_ADDRESS_SIZE) != 0);
}

bool IPv4Address::operator<(const IPv4Address &other) const
{
    return (memcmp(ipAddr, other.ipAddr, IPV4_ADDRESS_SIZE) < 0);
}

bool IPv4Address::operator>(const IPv4Address &other) const
{
    return (memcmp(ipAddr, other.ipAddr, IPV4_ADDRESS_SIZE) > 0);
}

bool IPv4Address::operator>=(const IPv4Address &other) const
{
    return (memcmp(ipAddr, other.ipAddr, IPV4_ADDRESS_SIZE) >= 0);
}

bool IPv4Address::operator<=(const IPv4Address &other) const
{
    return (memcmp(ipAddr, other.ipAddr, IPV4_ADDRESS_SIZE) <= 0);
}

std::ostream &operator<<(std::ostream &os, const IPv4Address &ipv4Address)
{
    os << ipv4Address.ToString();
    return os;
}
