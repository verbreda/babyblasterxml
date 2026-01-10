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
 * AUTHORS OR COPYpRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 ******************************************************************************/

#ifndef PKTDATA_H
#define PKTDATA_H

#include <string>
#include <map>
#include <vector>

#include <iostream>
#include <ostream>
using namespace std;

#include "pkt_data_value.h"

typedef pair<string, PktDataValue*> KeyValuePair;

class PktData
{
    map<string, PktDataValue*> m_indexedValues;
    vector<KeyValuePair> m_orderedValues;

    std::size_t m_hash = 0;

    uint32_t m_rawPktLenB;
    uint8_t *m_pRawPkt;

  public:
    PktData();
    PktData(const uint8_t *pRawPkt, uint32_t rawPktLenB);
    PktData(const PktData &) = default;
    ~PktData();

    void SetRawPktData(const uint8_t *pRawPkt, uint32_t rawPktLenB);

    const uint8_t * RawPkt(void) const;
    uint32_t RawPktLengthB(void) const;

    void clear(void);

    void insert(KeyValuePair p, bool isHashed);

    string StringAt(string key);

    std::size_t hash() const {
        return m_hash;
    }

    std::size_t size(void) {
        return m_orderedValues.size();
    }

    KeyValuePair operator[](size_t index) {
        // Add bounds checking and error handling as needed
        if (index >= m_orderedValues.size()) {
            throw std::out_of_range("Index out of bounds");
        }
        return m_orderedValues[index];
    }
    PktDataValue* operator[](string key) {
        return m_indexedValues[key];
    }

    PktDataValue* at(size_t index) {
        // Add bounds checking and error handling as needed
        if (index >= m_orderedValues.size()) {
            throw std::out_of_range("Index out of bounds");
        }
        return m_orderedValues[index].second;
    }
    PktDataValue* at(string key) {
        return m_indexedValues[key];
    }

    using iterator = std::vector<KeyValuePair>::iterator;
    using const_iterator = std::vector<KeyValuePair>::const_iterator;

    iterator begin() { return m_orderedValues.begin(); }
    iterator end() { return m_orderedValues.end(); }
    const_iterator begin() const { return m_orderedValues.begin(); }
    const_iterator end() const { return m_orderedValues.end(); }

    string ToString(void);

    friend std::ostream& operator<<(std::ostream& os, const PktData& pktData);

};

constexpr string_view ColorToAnsiString(Color_t c);

#endif