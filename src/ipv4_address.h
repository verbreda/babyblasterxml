#ifndef IPV4_ADDRESS_H
#define IPV4_ADDRESS_H

#define IPV4_ADDRESS_SIZE 4
#define IPV4_MAX_STR_LEN 16 //includes null

#define IPV4_FORMAT "%u.%u.%u.%u"
#define IPV4_VARS(var)  (var)[0],(var)[1],(var)[2],(var)[3]

#include "common.h"


class IPv4Address
{
    uint8_t ipAddr[IPV4_ADDRESS_SIZE];

    public:

    IPv4Address();

    void ToString(char * str);

    void FromString(const char *const str);

    uint32_t ToUint32(void);

    void FromUint32(uint32_t val);

    void FromByteArray(const uint8_t * const pArray);

    void operator=(const IPv4Address& other);

    void operator=(uint32_t val) ;

    bool operator==(const IPv4Address& other);

    bool operator!=(const IPv4Address& other);
};

#endif