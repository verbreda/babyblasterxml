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

#include "data.h"

#include "common.h"
#include "streamlist.h"
#include "loglist.h"
#include "arpdata.h"
#include "pkt_parser.h"
#include "port_list.h"
#include "pkt_defs.h"


void captureCallback(PortPCAP *pPort, uint8_t *pPacket, uint32_t packetLen, struct timeval ts);

static LogList g_log;
static StreamList g_list;
static bool g_running = true;
static bool g_paused = false;

static bool g_showWireStats = false;

static PktStats g_totalStats;
static ARPData g_arpData;
static PortList g_portList(captureCallback);
static PktDefs g_pktDefs;

void SetWireStats()
{
    g_showWireStats = true;
}

void SetDataStats()
{
    g_showWireStats = false;
}

bool IsWireStats()
{
    return g_showWireStats;
}


void captureCallback(PortPCAP *pPort, uint8_t *pPacket, uint32_t packetLen, struct timeval ts)
{
    if((packetLen > 0 ) && (!g_paused))
    {
        PktParser parser;
        if(parser.Parse(pPacket, packetLen) == STATUS_OK)
        {
            g_log.Add(parser, ts);
            g_list.AddOrUpdate(parser);
            g_totalStats.AddToStats(packetLen);
            if(parser.arpHdr.isValid)
            {
                g_arpData.AddMessage(parser.arpHdr);
            }
        }
    }
}


bool IsMACMe(MACAddress mac)
{
    return g_portList.IsMACMe(mac);
}

bool IsIPv4Me(IPv4Address ipv4)
{
    return g_portList.IsIPv4Me(ipv4);
}

bool IsRunning(void)
{
    return g_running;
}

void StopThreads(void)
{
    g_running = false;
}

PortList * GetPortList()
{
    return &g_portList;
}

StreamList * GetStreamList()
{
    return &g_list;
}

LogList * GetLogList()
{
    return &g_log;
}

PktStats * GetTotalStats()
{
    return & g_totalStats;
}

ARPData * GetARPData()
{
    return &g_arpData;
}


PktDefs * GetPktDefs()
{
    return &g_pktDefs;
}

void UpdateStats()
{
    if(!g_paused)
    {
        g_totalStats.UpdateBandwidth(3000);
        g_list.UpdateStats();
    }
}

bool IsPaused()
{
    return g_paused;
}

void Pause()
{
    g_paused = !g_paused;
}