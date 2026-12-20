/*
  Copyright 2023 David A. Verbree (david@verbree.org)

  Permission is hereby granted, free of charge, to any person obtaining a copy
  of this software and associated documentation files (the "Software"), to deal
  in the Software without restriction, including without limitation the rights
  to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
  copies of the Software, and to permit persons to whom the Software is
  furnished to do so, subject to the following conditions:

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

#include "common.h"
#include "interface_manager.hpp"
#include <iostream>
#include <string>
#include <vector>
#include "pkt_transmit_cfg.h"

namespace
{
constexpr const char kHelpText[] =
    "babyblasterxml - build raw Ethernet test packets from XML definitions\n"
    "\n"
    "Usage:\n"
    "  babyblasterxml <tx_config>\n"
    "  babyblasterxml --list-interfaces\n"
    "  babyblasterxml --help\n"
    "\n"
    "Options:\n"
    "  <tx_config>         Path to an XML transmit configuration file.\n"
    "  --list-interfaces   List interfaces discovered through pcap_iface_mgr.\n"
    "  -h, --help          Show this help text.\n"
    "\n"
    "See \"man babyblasterxml\" for the complete man page.\n";

int ListInterfaces()
{
    std::string error;
    const std::vector<pcap_iface_mgr::InterfaceInfo> interfaces =
        pcap_iface_mgr::discover_interfaces(&error);

    if (!error.empty())
    {
        std::cerr << "Failed to discover interfaces: " << error << std::endl;
        return 1;
    }

    for (const pcap_iface_mgr::InterfaceInfo &interface : interfaces)
    {
        std::cout << interface.name;
        if (!interface.mac.is_zero())
        {
            std::cout << " mac=" << interface.mac.to_string();
        }
        if (!interface.ipv4.is_zero())
        {
            std::cout << " ipv4=" << interface.ipv4.to_string();
        }
        std::cout << std::endl;
    }

    return 0;
}
} // namespace

int main(int argc, char *argv[])
{
    if(argc == 2 &&
        ((std::string(argv[1]) == "--help") || (std::string(argv[1]) == "-h")))
    {
        std::cout << kHelpText;
        return 0;
    }

    if(argc == 2 && (std::string(argv[1]) == "--list-interfaces"))
    {
        return ListInterfaces();
    }

    if(argc != 2)
    {
        std::cerr << "Invalid or missing argument. Syntax is babyblasterxml <tx_config>" << std::endl;
        return 1;
    }

    const std::string filePath = std::string(argv[1]);

    PktTransmitCfg txCfg;
    if(txCfg.LoadFile(filePath) != 0)
    {
        std::cerr << "Failed to load transmit config " << filePath << std::endl;
        return 1;
    }

    std::cout << txCfg << std::endl;

    return 0;
}
