#include "mac_address.h"
#include <cstring>
#include <cstdio>

MACAddress::MACAddress()
{
    Zero();
}

void MACAddress::Zero()
{
    memset(m_macAddr, 0, MAC_ADDRESS_SIZE);
}

void MACAddress::ToString(char * str)
{
    sprintf(str, MAC_FORMAT, MAC_VARS(m_macAddr));
}

void MACAddress::FromString(const char * const str)
{
    sscanf(str, MAC_FORMAT, 
        &m_macAddr[0], &m_macAddr[1], &m_macAddr[2], 
        &m_macAddr[3], &m_macAddr[4], &m_macAddr[5]);
}

void MACAddress::FromByteArray(const uint8_t * const pArray)
{
    memcpy(m_macAddr, pArray, MAC_ADDRESS_SIZE);
}

void MACAddress::operator=(const MACAddress& other) 
{ 
    memcpy(m_macAddr, other.m_macAddr, MAC_ADDRESS_SIZE);
}

bool MACAddress::operator==(const MACAddress& other) 
{
    return (memcmp(m_macAddr, other.m_macAddr, MAC_ADDRESS_SIZE)==0);
}

bool MACAddress::operator!=(const MACAddress& other) 
{
    return (memcmp(m_macAddr, other.m_macAddr, MAC_ADDRESS_SIZE)!=0);
}
