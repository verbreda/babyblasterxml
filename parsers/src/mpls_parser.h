/*
The MIT License (MIT)

Copyright (c) 2019 David Verbree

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

#ifndef MPLS_PARSER_H
#define MPLS_PARSER_H

#include "common.h"
#include <cstring>
#include <stdlib.h>
#include <time.h>
#include <sys/time.h>

#define MPLS_STACK_MAX_LABELS 5

struct  MPLSLabel
{
    uint32_t label;
    uint8_t tc;
    bool isLast;
    uint8_t ttl;
};

struct MPLSParser
{
    struct  MPLSLabel labels[MPLS_STACK_MAX_LABELS];
    uint8_t labelCount;

    bool isValid;

    MPLSParser()
    {
        Clear();
    }

    void Clear(void)
    {
        labelCount = 0;     
        isValid = false;
    }

    bool IsEqual(const MPLSParser &pOther)
    {
        if( isValid  && pOther.isValid &&
            (labelCount == pOther.labelCount) &&
            (memcmp(labels, pOther.labels, sizeof(struct  MPLSLabel)*labelCount)==0)
            )
        {
            return true;
        }
        else
        {
            return false;
        }
    }

    Status_t Parse(const uint8_t *const pEthPayload, uint32_t ethPayloadLen,
        const uint8_t **pIPPacket, uint32_t *pIPPacketLen);

    uint32_t Build(uint8_t * const pEthPayload, uint32_t ethPacketMaxLen, 
        uint8_t * const pIPPacket, uint32_t ipPacketLen);

    std::string ToString(void);

};




std::string IPProtoToStr(uint8_t proto);

#endif
