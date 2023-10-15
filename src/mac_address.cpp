#include "mac_address.h"
#include <cstring>
#include <cstdio>

MACAddress::MACAddress()
{
    Zero();
}

void MACAddress::Zero()
{
    memset(macAddr, 0, MAC_ADDRESS_SIZE);
}

void MACAddress::ToString(char * str)
{
    sprintf(str, MAC_FORMAT, MAC_VARS(macAddr));
}

void MACAddress::FromString(const char * const str)
{
    sscanf(str, MAC_FORMAT, 
        &macAddr[0], &macAddr[1], &macAddr[2], 
        &macAddr[3], &macAddr[4], &macAddr[5]);
}

void MACAddress::FromByteArray(const uint8_t * const pArray)
{
    memcpy(macAddr, pArray, MAC_ADDRESS_SIZE);
}

void MACAddress::operator=(const MACAddress& other) 
{ 
    memcpy(macAddr, other.macAddr, MAC_ADDRESS_SIZE);
}

bool MACAddress::operator==(const MACAddress& other) 
{
    return (memcmp(macAddr, other.macAddr, MAC_ADDRESS_SIZE)==0);
}

bool MACAddress::operator!=(const MACAddress& other) 
{
    return (memcmp(macAddr, other.macAddr, MAC_ADDRESS_SIZE)!=0);
}
