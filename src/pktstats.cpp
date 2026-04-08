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

#include "pktstats.h"
#include "common.h"

#include <cstring>

PktStats::PktStats()
{
    ClearStats();
}

void PktStats::ClearStats()
{
    m_mutex.lock();
    memset(m_sumsDataB, 0, BIN_CNT * sizeof(uint64_t));
    memset(m_sumsWireB, 0, BIN_CNT * sizeof(uint64_t));
    m_lastBinIdx = 0;
    m_totalDataBytes = 0;
    m_totalWireBytes = 0;
    m_totalPkts = 0;
    m_ageUS = 0;
    m_bpsDataLast = 0;
    m_bpsDataPeak = 0;
    m_bpsWireLast = 0;
    m_bpsWirePeak = 0;

    uint64_t nowUS = getTimeUS();
    m_lastRxTimeUS = nowUS;
    m_lastUpdateTimeMS = nowUS / 1000;
    m_mutex.unlock();
}

void PktStats::updateTime(uint64_t currentTimeUS)
{
    uint32_t elapseMS = currentTimeUS / 1000 - m_lastUpdateTimeMS;

    for (uint32_t i = 0; i < elapseMS; i++)
    {
        m_lastBinIdx = (m_lastBinIdx + 1) % BIN_CNT;
        m_sumsDataB[m_lastBinIdx] = 0;
        m_sumsWireB[m_lastBinIdx] = 0;

        m_lastUpdateTimeMS = currentTimeUS / 1000;
        m_ageUS = currentTimeUS - m_lastRxTimeUS;
    }
}

void PktStats::AddToStats(uint32_t pktLenB)
{
    m_mutex.lock();

    uint64_t nowUS = getTimeUS();
    updateTime(nowUS);

    m_sumsDataB[m_lastBinIdx] += pktLenB;
    m_totalDataBytes += pktLenB;

    pktLenB += (8 + 4 + 12);
    m_sumsWireB[m_lastBinIdx] += pktLenB;
    m_totalWireBytes += pktLenB;
    m_totalPkts++;
    m_lastRxTimeUS = nowUS;

    m_mutex.unlock();
}

void PktStats::GetWireMbps(double *pArrMbps, uint32_t cnt, uint64_t windowMS)
{
    m_mutex.lock();

    uint32_t msPerCnt = (uint32_t)((double)windowMS / (double)cnt);
    uint32_t binIdx = m_lastBinIdx;

    for (int i = (int)cnt - 1; i >= 0; i--)
    {
        uint64_t bytesPerCnt = 0;
        for (uint32_t j = 0; j < msPerCnt; j++)
        {
            binIdx = (binIdx == 0) ? BIN_CNT - 1 : binIdx - 1;
            bytesPerCnt += m_sumsWireB[binIdx];
        }

        double cntPerS = (double)cnt * 1000.0 / (double)windowMS;

        pArrMbps[i] = (double)(bytesPerCnt * 8.0) * cntPerS / 1000000.0;
    }

    m_mutex.unlock();
}

void PktStats::UpdateBandwidth(uint32_t windowMS)
{
    m_mutex.lock();
    uint64_t nowUS = getTimeUS();
    updateTime(nowUS);

    // Get one bin before the current one
    uint32_t binIdx = (m_lastBinIdx == 0) ? BIN_CNT - 1 : m_lastBinIdx - 1;
    uint64_t sumData = 0;
    uint64_t sumWire = 0;

    // Add the sums working from most recent to oldest
    for (uint32_t i = 0; i < windowMS; i++)
    {
        sumData += m_sumsDataB[binIdx];
        sumWire += m_sumsWireB[binIdx];

        if (binIdx == 0)
        {
            binIdx = BIN_CNT - 1;
        }
        else
        {
            binIdx--;
        }
    }

    m_bpsDataLast = 1000ull * sumData * 8ull / (uint64_t)windowMS;

    if (m_bpsDataLast > m_bpsDataPeak)
    {
        m_bpsDataPeak = m_bpsDataLast;
    }

    m_bpsWireLast = 1000ull * sumWire * 8ull / (uint64_t)windowMS;

    if (m_bpsWireLast > m_bpsWirePeak)
    {
        m_bpsWirePeak = m_bpsWireLast;
    }
    m_mutex.unlock();
}

void Base10ToSIStr(uint64_t cnt, char *siStr)
{
    if (cnt >= 1000000000ull)
    {
        sprintf(siStr, "%3.2f G", (double)cnt / 1000000000.0);
    }
    else if (cnt >= 1000000ull)
    {
        sprintf(siStr, "%3.2f M", (double)cnt / 1000000.0);
    }
    /*else if(cnt >= 1000ull)
    {
        sprintf(siStr, "%3.2f k", (double)cnt/1000.0);
    }*/
    else
    {
        sprintf(siStr, "%" PRIu64, cnt);
    }
}

std::string PktStats::GetStatsByName(const std::string &str)
{
    std::string result = "";
    char tmpStr[32];

    if (str == "stats.packet-count")
    {
        result = std::to_string(TotalPkts());
    }
    else if (str == "stats.age-ms")
    {
        result = std::to_string(AgeMS());
    }
    else if (str == "stats.data-bw-bps")
    {
        Base10ToSIStr(DataBandwidth(), tmpStr);
        result = std::string(tmpStr);
    }
    else if (str == "stats.wire-bw-bps")
    {
        Base10ToSIStr(WireBandwidth(), tmpStr);
        result = std::string(tmpStr);
    }
    else if (str == "stats.peak-data-bw-bps")
    {
        Base10ToSIStr(PeakDataBandwidth(), tmpStr);
        result = std::string(tmpStr);
    }
    else if (str == "stats.peak-wire-bw-bps")
    {
        Base10ToSIStr(PeakWireBandwidth(), tmpStr);
        result = std::string(tmpStr);
    }
    else if (str == "stats.data-bytes")
    {
        Base10ToSIStr(TotalDataBytes(), tmpStr);
        result = std::string(tmpStr);
    }
    else if (str == "stats.wire-bytes")
    {
        Base10ToSIStr(TotalWireBytes(), tmpStr);
        result = std::string(tmpStr);
    }

    return result;
}