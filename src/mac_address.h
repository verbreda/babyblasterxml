#ifndef MAC_ADDRESS_H
#define MAC_ADDRESS_H

#define MAC_ADDRESS_SIZE 6
#define MAC_ADDRESS_STR_LEN 18 //includes null

#define MAC_FORMAT "%02x:%02x:%02x:%02x:%02x:%02x"
#define MAC_VARS(var) (var)[0],(var)[1],(var)[2],(var)[3],(var)[4],(var)[5]



#include "common.h"


class MACAddress
{
    uint8_t m_macAddr[MAC_ADDRESS_SIZE];

    public:

    MACAddress();

    void Zero();

    void ToString(char * str);

    void FromString(const char *const str);

    void FromByteArray(const uint8_t * const pArray);

    void operator=(const MACAddress& other);

    bool operator==(const MACAddress& other);

    bool operator!=(const MACAddress& other);
};

#endif