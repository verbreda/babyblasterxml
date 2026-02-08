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
#include "pkt_parser.h"
#include "port_list.h"
// #include "pkt_defs.h"
#include "config.h"
#include <iostream>
#include <fstream>
#include <filesystem>
#include "pkt_builder.h"


static void captureCallback(PortPCAP *pPort, void * pRef, uint8_t *pPacket, uint32_t packetLen, struct timeval ts);

static void transmitCallback(PortPCAP *pPort, void * pRef, uint8_t *pPacket, uint32_t packetLen);


// static inline bool file_exists(const std::string& name)
// {
//     std::ifstream f(name.c_str());
//     return f.good();
// }


Data::Data()
{
    m_isRunning = true;
    m_isPaused = false;
    m_showWireStats = false;
    m_showPortNames = true;
    m_enableMouse = true;

    LoadInterfaces();

    std::string homeDir = getenv("HOME");

    std::string sysDir = "/usr/local/share/babyshark";
    std::filesystem::create_directory(sysDir);
    ConfigDirs.push_back(sysDir);

    std::string usrDir = std::filesystem::current_path().string() + "/babyshark_cfgs";
    std::filesystem::create_directory(usrDir);
    ConfigDirs.push_back(usrDir);

    m_configFilePath = homeDir + "/babyshark.xml";

    LoadConfig();
}

Data::~Data()
{
}

void Data::LoadInterfaces()
{
    Ports.QueryInterfaces();
    Ports.SetRxCallback(captureCallback, this);
    Ports.SetTxCallback(transmitCallback, this);
}

void Data::SetWireStats()
{
    m_showWireStats = true;
}

void Data::SetDataStats()
{
    m_showWireStats = false;
}

bool Data::IsWireStats()
{
    return m_showWireStats;
}

bool Data::IsMouseEnabled(void)
{
    return m_enableMouse;
}

void Data::SetMouseEnabled(void)
{
    m_enableMouse = true;
}
void Data::SetMouseDisabled(void)
{
    m_enableMouse = false;
}

void transmitCallback(PortPCAP *pPort, void * pRef, uint8_t *pPacket, uint32_t packetLen)
{
    Data *pData = (Data*)pRef;
    pData->TxStats.AddToStats(packetLen);
}

void captureCallback([[maybe_unused]]PortPCAP *pPort, [[maybe_unused]]void * pRef, uint8_t *pPacket, uint32_t packetLen, [[maybe_unused]]struct timeval ts)
{
    Data *pData = (Data*)pRef;


    if((packetLen > 0 ) && (!pData->IsPaused()))
    {
        PktData *pPktData = PktParser::ParsePkt(&pData->ParserCfg, pPort->id, pPacket, packetLen);
        if(pPktData)
        {
            pData->Streams.AddOrUpdate(pPktData);
            pData->Log.AddEntry(*pPktData, ts);
        }
    }
}


bool Data::IsMACMe(MACAddress mac)
{
    return Ports.IsMACMe(mac);
}

bool Data::IsIPv4Me(IPv4Address ipv4)
{
    return Ports.IsIPv4Me(ipv4);
}

bool Data::IsRunning(void)
{
    return m_isRunning;
}

void Data::StopThreads(void)
{
    Ports.CloseAll();
    m_isRunning = false;
}


void Data::UpdateStats()
{
    if(!m_isPaused)
    {
        Stats.UpdateBandwidth(3000);
        TxStats.UpdateBandwidth(3000);
        Streams.UpdateStats();
    }
}

bool Data::IsPaused()
{
    return m_isPaused;
}

void Data::Pause()
{
    m_isPaused = !m_isPaused;
}

namespace fs = std::filesystem;

Status_t Data::LoadConfig(void)
{
    for(std::string dir: ConfigDirs)
    {
        std::cout << "Searching directory " + dir + "..." << std::endl;

        for (const auto& entry : fs::directory_iterator(dir))
        {
            if(entry.is_regular_file())
            {
                fs::path filePath = entry.path();
                if(filePath.extension() == ".xml")
                {
                    std::cout << "\tFound file " + filePath.string() << std::endl;
                    ConfigFiles.push_back(filePath.string());
                }
            }

        }
    }

    for(std::string filePath: ConfigFiles)
    {
        ParserCfg.LoadFile(filePath);
    }
    ParserCfg.ProcessConfig();

    for(std::string filePath: ConfigFiles)
    {
        TransmitCfg.LoadFile(&ParserCfg, filePath);
    }
    PktTransmitData *pPktData = TransmitCfg["tx_mpls"];
    PktBuilder pktBuilder;
    pktBuilder.BuildPacket(&ParserCfg, pPktData);

    std::cout << *pPktData;

    std::cout << pktBuilder;

    for(std::string filePath: ConfigFiles)
    {
        Config.LoadTablesFromXmlFile(filePath);
    }

    return Config.LoadFromXmlFile(m_configFilePath);
}

Status_t Data::SaveConfig(void)
{
    return Config.SaveToXmlFile(m_configFilePath);
}
