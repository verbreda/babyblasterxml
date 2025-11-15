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

#ifndef ICMP_PARSER_H
#define ICMP_PARSER_H


#include "common.h"
#include <string>


#define ICMP_TYPE_ECHO_REPLY                            0
#define ICMP_TYPE_DST_UNREACH                           3
#define ICMP_TYPE_SRC_QUENCH                            4
#define ICMP_TYPE_REDIRECT                              5
#define ICMP_TYPE_ECHO_REQ                              8
#define ICMP_TYPE_ROUTER_ADVERT                         9
#define ICMP_TYPE_ROUTER_SOLICIT                        10
#define ICMP_TYPE_TIME_EXCEEDED                         11
#define ICMP_TYPE_BAD_IP_HDR                            12
#define ICMP_TYPE_TIMESTAMP                             13
#define ICMP_TYPE_TIMESTAMP_REPLY                       14
#define ICMP_TYPE_EXT_ECHO_REQUEST                      42
#define ICMP_TYPE_EXT_ECHO_REPLY                        43

#define ICMP_CODE_DST_NET UNREACH                       0
#define ICMP_CODE_DST_HOST_UNREACH                      1
#define ICMP_CODE_DST_PROTO_UNREACH                     2
#define ICMP_CODE_DST_PORT_UNREACH                      3
#define ICMP_CODE_FREQ_REQ_DF_SET                       4
#define ICMP_CODE_SRC_ROUTE_FAILED                      5
#define ICMP_CODE_DST_NET_UNKNOWN                       6
#define ICMP_CODE_DST_HOST_UNKNOWN                      7
#define ICMP_CODE_SRC_HOST_ISOLATED                     8
#define ICMP_CODE_NET_ADMIN_PROHIBIT                    9
#define ICMP_CODE_HOST_ADMIN_PROHIBIT                   10
#define ICMP_CODE_NET_UNREACH_FOR_TOS                   11
#define ICMP_CODE_HOST_UNREACH_FOR_TOS                  12
#define ICMP_CODE_COMM_ADMIN_PROHIBIT                   13
#define ICMP_CODE_HOST_PRECENDENCE_VIOLATE              14
#define ICMP_CODE_PRECEDENCE_CUTOFF                     15
#define ICMP_CODE_REDIR_DGRAM_FOR_NET                   0
#define ICMP_CODE_REDIR_DGRAM_FOR_HOST                  1
#define ICMP_CODE_REDIR_DGRAM_FOR_TOS_NET               2
#define ICMP_CODE_REDIR_DGRAM_FOR_TOS_HOST              3
#define ICMP_CODE_TTL_EXPIRED                           0
#define ICMP_CODE_FRAG_REASSEMBLE_TIME_EXCEEDED         1
#define ICMP_CODE_PTR_ERROR                             0
#define ICMP_CODE_MISSING_REQUIRED_OPTION               1
#define ICMP_CODE_BAD_LENGTH                            2
#define ICMP_CODE_REQ_EXT_ECHO                          0
#define ICMP_CODE_NO_ERROR                              0
#define ICMP_CODE_MALFORMED_QUERY                       1
#define ICMP_CODE_NO_SUCH_INTERFACE                     2
#define ICMP_CODE_NO_SUCH_TABLE_ENTRY                   3
#define ICMP_CODE_MULTIPLE_INTERFACES_FOR_QUERY         4

#define ICMP_ERROR_MAX_DATA_LEN 576

struct ICMPParser
{
    uint8_t type;
    uint8_t code;
    uint16_t checksum;
    uint32_t variable;
    
    bool isValid;

    uint8_t data[ICMP_ERROR_MAX_DATA_LEN];
    uint32_t dataLen;

    ICMPParser()
    {
        Clear();
    }

    void Clear(void)
    {
        type = 0;
        code = 0;
        checksum = 0;
        variable = 0;
        isValid =false;

        dataLen = 0;
    }


    bool IsEqual(const ICMPParser &pOther)
    {
        if(isValid && pOther.isValid)
        {
            if(checksum == pOther.checksum)
            {
                return true;
            }
            else
            {
                return false;
            }
        }
        return false;
    }

    Status_t Parse(const uint8_t *const pIPPayload, uint32_t ipPayloadLen,
    const uint8_t **pICMPPayload, uint32_t *pICMPPayloadLen);

    uint32_t Build(const uint8_t *const pICMPPayload, 
        uint32_t ICMPPayloadLen, uint8_t * pIPPayload);

    std::string ToString(void);
};


std::string ICMPTypeToStr(uint8_t type);
std::string ICMPCodeToStr(uint8_t type, uint8_t code);

#endif