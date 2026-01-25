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

#ifndef DATA_H
#define DATA_H

#include "common.h"
#include "mac_address.h"
#include "ipv4_address.h"
#include "port_list.h"
#include "streamlist.h"
#include "loglist.h"
#include "pktstats.h"
#include "config.h"
#include "pkt_parser_cfg.h"
#include "pkt_transmit_cfg.h"
#include <string>


class Data
{
    bool m_isRunning;
    bool m_isPaused;
    bool m_showWireStats;
    bool m_showPortNames;
    bool m_enableMouse;

    std::string m_configFilePath;
    
    public:

    Data();
    ~Data();
    std::string GetConfigFilePath() { return m_configFilePath; }
    void LoadInterfaces();

    void SetPortNames(bool enabled) { m_showPortNames = enabled; }
    bool IsPortNamesEnabled(void) { return m_showPortNames; }

    void SetWireStats();
    void SetDataStats();
    bool IsWireStats();
    bool IsRunning(void);
    bool IsMouseEnabled(void);
    void SetMouseEnabled(void);
    void SetMouseDisabled(void);

    bool IsPaused();
    void Pause();

    bool IsMACMe(MACAddress mac);
    bool IsIPv4Me(IPv4Address ipv4);

    void StopThreads(void);

    std::vector<std::string> ConfigDirs;
    std::vector<std::string> ConfigFiles;

    PortList Ports;
    StreamList Streams;
    LogList Log;
    PktStats Stats;
    PktStats TxStats;
    
    PktParserCfg ParserCfg;
    PktTransmitCfg TransmitCfg;

    ConfigData Config;
    

    Status_t LoadConfig(void);
    Status_t SaveConfig(void);

    void UpdateStats();
};


#endif