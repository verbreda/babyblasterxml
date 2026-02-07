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
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 ******************************************************************************/

#include "pkt_data.h"
#include <cstring>
#include <iostream>
#include <iomanip>
#include <regex>
#include <variant>


PktData::PktData()
{
    m_hash = 0;
    m_pRawPkt = NULL;
    m_rawPktLenB = 0;
}

PktData::PktData(uint32_t srcPortIdx, const uint8_t *pRawPkt, uint32_t rawPktLenB)
{
    m_srcPort = srcPortIdx;
    m_hash = 0;
    m_pRawPkt = NULL;
    m_rawPktLenB = 0;
    SetRawPktData(pRawPkt, rawPktLenB);
}


void PktData::SetRawPktData(const uint8_t *pRawPkt, uint32_t rawPktLenB)
{
    if(m_pRawPkt)
    {
        delete[] m_pRawPkt;
    }

    m_pRawPkt = new uint8_t[rawPktLenB];
    memcpy(m_pRawPkt, pRawPkt, rawPktLenB);
    m_rawPktLenB = rawPktLenB;
}

PktData::~PktData()
{
    clear();
}

const uint8_t * PktData::RawPkt(void) const
{
    return m_pRawPkt;
}

uint32_t PktData::RawPktLengthB(void) const
{
     return m_rawPktLenB;
}


void PktData::clear(void)
{
    if(m_pRawPkt)
    {
        m_pRawPkt = NULL;
    }

    m_indexedValues.clear();
    m_orderedValues.clear();
    m_hash = 0;
    m_rawPktLenB = 0;
}

Status_t PktData::GetDataByKey(std::string key, PktDataValue &value)
{
    if(m_indexedValues.count(key)>0)
    {
        value = m_indexedValues[key];
        return STATUS_OK;
    }
    else
    {
        return STATUS_ERROR;
    }
}

std::string PktData::StringAt(std::string key)
{
    PktDataValue pktDataVal;
    if(STATUS_OK == GetDataByKey(key, pktDataVal))
    {
        return pktDataVal.ToString();
    }
    else
    {
        if(key.find_first_of(".*+?^$[](){}|\\") != std::string::npos)
        {
            //try regex
            std::regex pattern(key, std::regex::ECMAScript);

            for (const auto& pair : m_indexedValues) {
                if (std::regex_match(pair.first, pattern)) {
                    return pair.second.ToString();
                }
            }
        }
    }

    return "";
}

void PktData::insert(KeyValuePair p, bool isHashed)
{
    uint32_t keyMatchCount = 0;
    for(auto& pair : m_indexedValues)
    {
        if(pair.first.find(p.first) == 0)
        {
            keyMatchCount++;
        }
    }

    if(keyMatchCount > 0)
    {
        //Found duplicate key, modify key to make unique by appending .<n>
        p.first += std::to_string(keyMatchCount);
    }

    m_indexedValues.insert(p);
    m_orderedValues.push_back(p);

    if(!isHashed)
        return;

    if(p.first == "udp.src-port" || p.first == "udp.dst-port" ||
       p.first == "tcp.src-port" || p.first == "tcp.dst-port" )
    {
        try
        {
            uint32_t port = p.second.ToU32();
            if(port >= 49152)
            {
                // ephemeral port, do not include in hash
                return;
            }
        }
        catch (const std::bad_variant_access& ex)
        {
        }
    }

    std::hash_combine(m_hash, p.first);
    std::hash_combine(m_hash, std::hash<PktDataValue>{}(p.second));
}

std::string PktData::ToString(void)
{
    std::stringstream ss;
    ss << *this;
    return ss.str();
}

std::ostream& operator<<(std::ostream& os, const PktData& pktData)
{
    os << std::setfill('-') << std::setw(24) << "" << std::setfill(' ') << "  ";
    os << std::setfill('-') << std::setw(32) << "" << std::endl;

    os << std::setfill(' ');

    os << std::left << std::setw(24) << "Field" << "  ";
    os << std::left << std::setw(32) << "Value" << std::endl;

    os << std::setfill('-') << std::setw(24) << "" << std::setfill(' ')<< "  ";
    os << std::setfill('-') << std::setw(32) << "" << std::endl;


    for (const auto& pair : pktData)
    {
        os << std::setfill(' ');
        os << std::left << std::setw(24) << pair.first << "  ";
        os << std::setw(32) << pair.second << std::endl;
    }

    os << std::setfill(' ');
        os << std::left << std::setw(24) << "Stream/flow hash" << "  ";
        os << std::setw(32) << std::hex << pktData.hash() << std::endl;

    return os;
}

