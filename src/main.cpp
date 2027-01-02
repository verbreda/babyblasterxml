/*
  Copyright 2023 David A. Verbree (david@verbree.org)

  Permission is hereby granted, free of charge, to any person obtaining a copy
  of this software and associated documentation files (the "Software"), to deal
  in the Software without restriction, including without limitation the rights
  to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
  copies of the Software, and to permit persons to whom the Software is
  furnished to do so, subject to the following conditions:

  The above copyright notice and this permission notice shall be included in
  all copies or substantial portions of the Software.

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
#include <atomic>
#include <chrono>
#include <csignal>
#include <cstdint>
#include <iostream>
#include <optional>
#include <string>
#include <thread>
#include <vector>
#include "pkt_transmit_cfg.h"

namespace
{
constexpr const char kHelpText[] =
    "babyblasterxml - build and transmit raw Ethernet test packets from XML\n"
    "\n"
    "Usage:\n"
    "  babyblasterxml <interface> <tx_config> [--duration <sec>]\n"
    "                 [--count <packets>] [--period <us>] [--threads <count>]\n"
    "  babyblasterxml --list-interfaces\n"
    "  babyblasterxml --help\n"
    "\n"
    "Arguments:\n"
    "  <interface>         Network interface on which to inject frames.\n"
    "  <tx_config>         Path to an XML transmit configuration file.\n"
    "\n"
    "Transmission is assumed unless --list-interfaces or --help is given.\n"
    "Each option overrides the matching <transmit> XML attribute when given.\n"
    "\n"
    "Options:\n"
    "  --duration <sec>    Stop transmitting after <sec> seconds (0 = until\n"
    "                      interrupted; default 0).\n"
    "  --count <packets>   Stop after generating <packets> frames (0 =\n"
    "                      unlimited; default 0).\n"
    "  --period <us>       Transmit pacing interval in microseconds (> 0;\n"
    "                      default 1000000).\n"
    "  --threads <count>   Number of transmit workers (1 to 32; default 1).\n"
    "  --list-interfaces   List interfaces discovered through pcap_iface_mgr.\n"
    "  -h, --help          Show this help text.\n"
    "\n"
    "See \"man babyblasterxml\" for the complete man page.\n";

volatile sig_atomic_t g_stopSignal = 0;

void HandleStopSignal(int)
{
    g_stopSignal = 1;
}

bool ParseUint64(const std::string &text, uint64_t &value)
{
    if (text.empty() || (text.front() == '-'))
    {
        return false;
    }

    try
    {
        size_t consumed = 0;
        const unsigned long long parsed = std::stoull(text, &consumed, 0);
        if (consumed != text.size())
        {
            return false;
        }
        value = static_cast<uint64_t>(parsed);
        return true;
    }
    catch (const std::exception &)
    {
        return false;
    }
}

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

struct TransmitState
{
    const PktTransmitCfg &cfg;
    uint64_t maxFrames;
    std::atomic<uint64_t> framesProduced {0};
    std::atomic<bool> stop {false};
};

bool ProvideFrame(pcap_iface_mgr::InterfaceSession &,
    pcap_iface_mgr::TransmitFrame &frame,
    void *user)
{
    auto *state = static_cast<TransmitState *>(user);
    if (state->stop.load(std::memory_order_relaxed))
    {
        return false;
    }

    if ((state->maxFrames != 0) &&
        (state->framesProduced.fetch_add(1, std::memory_order_relaxed) >=
            state->maxFrames))
    {
        state->stop.store(true, std::memory_order_relaxed);
        return false;
    }

    const uint8_t *packet = state->cfg.Packet();
    const uint32_t length = state->cfg.PacketLength();
    frame.bytes.assign(packet, packet + length);
    frame.period_us = state->cfg.PeriodUS();
    return true;
}

void ReportTransmitResult(pcap_iface_mgr::InterfaceSession &,
    const uint8_t *,
    uint32_t,
    bool injected,
    void *)
{
    if (!injected)
    {
        std::cerr << "ERROR: failed to inject frame" << std::endl;
    }
}

struct TransmitOverrides
{
    std::optional<uint64_t> durationSeconds;
    std::optional<uint64_t> count;
    std::optional<uint32_t> periodUS;
    std::optional<uint32_t> threadCount;
};

int TransmitPackets(const std::string &interfaceName,
    const std::string &configPath,
    const TransmitOverrides &overrides)
{
    PktTransmitCfg cfg;
    if (cfg.LoadFile(configPath) != 0)
    {
        std::cerr << "Failed to load transmit config " << configPath
                  << std::endl;
        return 1;
    }

    if (overrides.durationSeconds.has_value())
    {
        cfg.SetDurationSeconds(*overrides.durationSeconds);
    }
    if (overrides.count.has_value())
    {
        cfg.SetCount(*overrides.count);
    }
    if ((overrides.periodUS.has_value() &&
            !cfg.SetPeriodUS(*overrides.periodUS)) ||
        (overrides.threadCount.has_value() &&
            !cfg.SetThreadCount(*overrides.threadCount)))
    {
        std::cerr << "ERROR: invalid period or thread count override"
                  << std::endl;
        return 1;
    }

    const uint64_t durationSeconds = cfg.DurationSeconds();
    const uint64_t maxFrames = cfg.Count();

    pcap_iface_mgr::InterfaceManager manager;
    // Stats updates are not needed for a one-shot CLI transmit run.
    manager.stop_stats_updates();

    if (manager.refresh() != pcap_iface_mgr::Status::Ok)
    {
        std::cerr << "Failed to discover interfaces: " << manager.last_error()
                  << std::endl;
        return 1;
    }

    if (!manager.has_interface(interfaceName))
    {
        std::cerr << "ERROR: unknown interface " << interfaceName << std::endl;
        return 1;
    }

    if (manager.open(interfaceName) != pcap_iface_mgr::Status::Ok)
    {
        std::cerr << "Failed to open interface " << interfaceName << ": "
                  << manager.last_error() << std::endl;
        return 1;
    }

    g_stopSignal = 0;
    std::signal(SIGINT, HandleStopSignal);
    std::signal(SIGTERM, HandleStopSignal);

    TransmitState state {cfg, maxFrames};
    if (manager.start_transmit(interfaceName,
            cfg.ThreadCount(),
            ProvideFrame,
            &state,
            ReportTransmitResult) != pcap_iface_mgr::Status::Ok)
    {
        std::cerr << "Failed to start transmit on " << interfaceName << ": "
                  << manager.last_error() << std::endl;
        manager.close_all();
        return 1;
    }

    std::cout << "Transmitting " << cfg.PacketLength() << " bytes on "
              << interfaceName << " with " << cfg.ThreadCount()
              << " worker(s)" << std::endl;

    const auto deadline = std::chrono::steady_clock::now() +
        std::chrono::seconds(durationSeconds);
    while ((g_stopSignal == 0) && !state.stop.load(std::memory_order_relaxed))
    {
        if ((durationSeconds != 0) &&
            (std::chrono::steady_clock::now() >= deadline))
        {
            break;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }

    state.stop.store(true, std::memory_order_relaxed);
    manager.stop_transmit(interfaceName);
    manager.close_all();
    manager.stop_stats_updates();
    return 0;
}
} // namespace

int main(int argc, char *argv[])
{
    if ((argc == 2) &&
        ((std::string(argv[1]) == "--help") || (std::string(argv[1]) == "-h")))
    {
        std::cout << kHelpText;
        return 0;
    }

    if ((argc == 2) && (std::string(argv[1]) == "--list-interfaces"))
    {
        return ListInterfaces();
    }

    if (argc < 3)
    {
        std::cerr << "Invalid or missing arguments. Syntax is babyblasterxml "
                     "<interface> <tx_config> [--duration <sec>]"
                     " [--count <packets>] [--period <us>] [--threads <count>]"
                  << std::endl;
        return 1;
    }

    const std::string interfaceName(argv[1]);
    const std::string configPath(argv[2]);
    if (interfaceName.starts_with("--"))
    {
        std::cerr << "ERROR: unknown option " << interfaceName << std::endl;
        return 1;
    }

    if (interfaceName.empty() || configPath.empty())
    {
        std::cerr << "ERROR: an interface and a configuration file are required"
                  << std::endl;
        return 1;
    }

    TransmitOverrides overrides;
    for (int i = 3; i < argc; i += 2)
    {
        const std::string option(argv[i]);
        if ((i + 1) >= argc)
        {
            std::cerr << "ERROR: missing value for " << option << std::endl;
            return 1;
        }

        const bool isKnown = (option == "--duration") ||
            (option == "--count") || (option == "--period") ||
            (option == "--threads");
        if (!isKnown)
        {
            std::cerr << "ERROR: unknown option " << option << std::endl;
            return 1;
        }

        uint64_t value = 0;
        if (!ParseUint64(argv[i + 1], value))
        {
            std::cerr << "ERROR: invalid value for " << option << std::endl;
            return 1;
        }

        if (option == "--duration")
        {
            overrides.durationSeconds = value;
        }
        else if (option == "--count")
        {
            overrides.count = value;
        }
        else if (option == "--period")
        {
            if ((value == 0) || (value > UINT32_MAX))
            {
                std::cerr << "ERROR: invalid value for " << option << std::endl;
                return 1;
            }
            overrides.periodUS = static_cast<uint32_t>(value);
        }
        else // --threads
        {
            if ((value == 0) || (value > PktTransmitCfg::kMaxThreads))
            {
                std::cerr << "ERROR: invalid value for " << option << std::endl;
                return 1;
            }
            overrides.threadCount = static_cast<uint32_t>(value);
        }
    }

    return TransmitPackets(interfaceName, configPath, overrides);
}
