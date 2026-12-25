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
 *all copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 ******************************************************************************/

#if !defined(PKT_TRANSMIT_CFG_H)
#define PKT_TRANSMIT_CFG_H

#include "common.h"
#include <cstdint>
#include <string>
#include "tinyxml2.h"
using namespace tinyxml2;

class PktTransmitCfg
{
  public:
    static constexpr uint32_t kMaxThreads = 32;

  private:
    static constexpr uint32_t kUnsetOffset = UINT32_MAX;

    std::string m_name;
    uint32_t m_periodUS = 1000000;
    uint32_t m_threadCount = 1;

    uint8_t m_packet[ETH_MAX_PKT_LEN_B] = {};
    uint32_t m_packetLengthBits = 0;
    uint32_t m_packetLengthBitsExpected = 0;

    uint32_t m_ipv4HeaderOffsetBits = kUnsetOffset;
    uint32_t m_ipv4ChecksumOffsetBits = kUnsetOffset;
    uint32_t m_ipv4TotalLengthOffsetBits = kUnsetOffset;
    uint32_t m_ipv4Ihl = 5;

    uint32_t m_udpHeaderOffsetBits = kUnsetOffset;
    uint32_t m_udpLengthOffsetBits = kUnsetOffset;
    uint32_t m_udpChecksumOffsetBits = kUnsetOffset;

    int AddFieldElementToBuffer(const XMLElement *pFieldNode);
    int GetFieldLength(const XMLElement *pFieldNode);
    int DeterminePacketLength(const XMLDocument *pDoc);
    int FinalizeDerivedFields(void);

  public:
    PktTransmitCfg();
    ~PktTransmitCfg();
    int LoadFile(const std::string &filePath);
    void Clear(void);

    const std::string & Name(void) const;
    uint32_t ThreadCount(void) const;
    uint32_t PeriodUS(void) const;
    const uint8_t *Packet(void) const;
    uint32_t PacketLength(void) const;

    int BuildTransmitPacket(const XMLDocument *pDoc);

    friend std::ostream &operator<<(std::ostream &os, const PktTransmitCfg &txCfg);
};

#endif // PKT_TRANSMIT_CFG_H
