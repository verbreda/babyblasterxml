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
#include <array>
#include <bitset>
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

    struct SectionLayout
    {
        uint32_t anchorOffsetBits = kUnsetOffset;
        std::array<uint32_t, 2> derivedOffsetBits {kUnsetOffset, kUnsetOffset};
    };

    std::string m_name;
    uint32_t m_periodUS = 1000000;
    uint32_t m_threadCount = 1;
    uint64_t m_durationSeconds = 0;
    uint64_t m_count = 0;

    uint8_t m_packet[ETH_MAX_PKT_LEN_B] = {};
    uint32_t m_packetLengthBits = 0;
    uint32_t m_packetLengthBitsExpected = 0;

    // Offsets are indexed by the declarative section/derived-field tables in
    // pkt_transmit_cfg.cpp rather than by individual protocol field names.
    std::array<SectionLayout, 2> m_sections {};
    uint32_t m_ipv4Ihl = 5;

    // Tracks which protocol-role fields have already been seen so that
    // automatic/derived fields cannot be duplicated.
    std::bitset<7> m_seenFieldRoles;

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
    uint64_t DurationSeconds(void) const;
    uint64_t Count(void) const;
    bool SetThreadCount(uint32_t threadCount);
    bool SetPeriodUS(uint32_t periodUS);
    void SetDurationSeconds(uint64_t durationSeconds);
    void SetCount(uint64_t count);
    const uint8_t *Packet(void) const;
    uint32_t PacketLength(void) const;

    int BuildTransmitPacket(const XMLDocument *pDoc);

    friend std::ostream &operator<<(std::ostream &os, const PktTransmitCfg &txCfg);
};

#endif // PKT_TRANSMIT_CFG_H
