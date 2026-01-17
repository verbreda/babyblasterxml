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


using namespace std;


PktData::PktData()
{
    m_hash = 0;
    m_pRawPkt = NULL;
    m_rawPktLenB = 0;
}

PktData::PktData(const uint8_t *pRawPkt, uint32_t rawPktLenB)
{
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
        delete[] m_pRawPkt;
        m_pRawPkt = NULL;
    }

    for(auto& pair : m_indexedValues)
    {
        delete pair.second;
    }

    m_indexedValues.clear();
    m_orderedValues.clear();
    m_hash = 0;
    m_rawPktLenB = 0;
}

string PktData::StringAt(string key)
{
    PktDataValue * pPktDataVal = this->at(key);
    if(pPktDataVal)
    {
        return pPktDataVal->ToString();
    }
    else if(key.find_first_of(".*+?^$[](){}|\\") != string::npos)
    {
        //try regex
        std::regex pattern(key, std::regex::ECMAScript);

        for (const auto& pair : *this) {
            if (std::regex_match(pair.first, pattern)) {
                return pair.second->ToString();
            }
        }
    }
    
    return "";
}

void PktData::insert(KeyValuePair p, bool isHashed)
{
    m_indexedValues.insert(p);
    m_orderedValues.push_back(p);
    
    if(!isHashed)
        return;

    if(p.first == "udp.src-port" || p.first == "udp.dst-port" ||
       p.first == "tcp.src-port" || p.first == "tcp.dst-port" )
    {
        if(p.second->valUnsigned >= 49152)
        {
            // ephemeral port, do not include in hash
            return;
        }        
    }

    std::hash_combine(m_hash, p.first);
    std::hash_combine(m_hash, std::hash<PktDataValue>{}(*p.second));
}

string PktData::ToString(void)
{
    std::stringstream ss;
    ss << *this;
    return ss.str();
}

std::ostream& operator<<(std::ostream& os, const PktData& pktData)
{
    os << ColorToAnsiString(ColorDefault) << endl;

    os << std::setfill('-') << std::setw(24) << "" << std::setfill(' ') << "  ";
    os << std::setfill('-') << std::setw(32) << "" << endl;

    os << std::setfill(' ');

    os << std::left << std::setw(24) << "Field" << "  ";
    os << std::left << std::setw(32) << "Value" << endl;

    os << std::setfill('-') << std::setw(24) << "" << std::setfill(' ')<< "  ";
    os << std::setfill('-') << std::setw(32) << "" << endl;


    for (const auto& pair : pktData) 
    {
        os << ColorToAnsiString(pair.second->color);
        os << std::setfill(' ');
        os << std::left << std::setw(24) << pair.first << "  ";
        os << std::setw(32) << *pair.second << endl;
    }

    os << ColorToAnsiString(ColorDefault);

    os << std::setfill(' ');
        os << std::left << std::setw(24) << "Stream/flow hash" << "  ";
        os << std::setw(32) << std::hex << pktData.hash() << endl;

    return os;
}


constexpr string_view ColorToAnsiString(Color_t c)
{
    switch(c)
    {
        case ColorDefault:
            return "\033[0m";
            break;
        case ColorBlack:
            return "\033[30m";
            break;
        case ColorRed:
            return "\033[31m";
            break;
        case ColorGreen:
            return "\033[32m";
            break;
        case ColorYellow:
            return "\033[33m";
            break;
        case ColorBlue:
            return "\033[34m";
            break;
        case ColorMagenta:
            return "\033[35m";
            break;
        case ColorCyan:
            return "\033[36m";
            break;
        case ColorWhite:
            return "\033[37m";
            break;
        case ColorBoldBlack:
            return "\033[1;30m";
            break;
        case ColorBoldRed:
            return "\033[1;31m";
            break;
        case ColorBoldGreen:
            return "\033[1;32m";
            break;
        case ColorBoldYellow:
            return "\033[1;33m";
            break;
        case ColorBoldBlue:
            return "\033[1;34m";
            break;
        case ColorBoldMagenta:
            return "\033[1;35m";
            break;
        case ColorBoldCyan:
            return "\033[1;36m";
            break;
        case ColorBoldWhite:
            return "\033[1;37m";
            break;
        case ColorBrightBlack:
            return "\033[90m";
            break;
        case ColorBrightRed:
            return "\033[91m";
            break;
        case ColorBrightGreen:
            return "\033[92m";
            break;
        case ColorBrightYellow:
            return "\033[93m";
            break;
        case ColorBrightBlue:
            return "\033[94m";
            break;
        case ColorBrightMagenta:
            return "\033[95m";
            break;
        case ColorBrightCyan:
            return "\033[96m";
            break;
        case ColorBrightWhite:
            return "\033[97m";
            break;            
        default:
            return "\033[0m";
            break;
    }
}