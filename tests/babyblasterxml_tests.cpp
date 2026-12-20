/**
 * Regression tests for the packet builder and address helpers.
 *
 * These tests intentionally use a tiny local assertion helper rather than an
 * external test framework so the project remains easy to build in CI.
 */

#include "checksum16.h"
#include "ipv4_address.h"
#include "ipv6_address.h"
#include "mac_address.h"
#include "pkt_transmit_cfg.h"

#include <cstring>
#include <iostream>
#include <string>
#include <string_view>

namespace
{
int g_failures = 0;

void Check(bool condition, std::string_view message)
{
    if (!condition)
    {
        std::cerr << "FAIL: " << message << std::endl;
        g_failures++;
    }
}

bool BuildFromXml(std::string_view xml, PktTransmitCfg &cfg)
{
    tinyxml2::XMLDocument doc;
    if (doc.Parse(xml.data(), xml.size()) != tinyxml2::XML_SUCCESS)
    {
        return false;
    }
    return cfg.BuildTransmitPacket(&doc) == 0;
}

void TestIpv4()
{
    IPv4Address address;
    Check(address.FromString("192.168.1.10") == STATUS_OK,
        "valid IPv4 address parses");
    Check(address.ToString() == "192.168.1.10",
        "IPv4 address round-trips");
    Check(address.FromString("192.168.1.256") == STATUS_ERROR,
        "out-of-range IPv4 address is rejected");
    Check(address.ToString() == "192.168.1.10",
        "failed IPv4 parse leaves the value unchanged");
    Check(address.FromString("192.168.1.10junk") == STATUS_ERROR,
        "trailing IPv4 junk is rejected");
}

void TestMac()
{
    MACAddress address;
    Check(address.FromString("01:00:5e:00:00:01") == STATUS_OK,
        "colon-separated MAC parses");
    Check(address.ToString() == "01-00-5e-00-00-01",
        "MAC is rendered in canonical dash-separated form");
    Check(address.FromString("01-00-5E-00-00-01") == STATUS_OK,
        "dash-separated MAC parses");
    Check(address.FromString("01005e000001") == STATUS_OK,
        "plain MAC parses");
    Check(address.FromString("01:00:5e:00:00:01junk") == STATUS_ERROR,
        "trailing MAC junk is rejected");
    Check(address.FromString("01:00:5e:00:00:1ff") == STATUS_ERROR,
        "overlong MAC component is rejected");
}

void TestIpv6()
{
    IPv6Address address;
    Check(address.FromString("2001:0db8:85a3:0000:0000:8a2e:0370:7334") ==
            STATUS_OK,
        "expanded IPv6 address parses");
    Check(address.ToString() == "2001:db8:85a3::8a2e:370:7334",
        "IPv6 address is compressed canonically");
    Check(address.FromString("::1") == STATUS_OK,
        "compressed IPv6 address parses");
    Check(address.ToString() == "::1", "compressed IPv6 round-trips");
    Check(address.FromString("not-an-address") == STATUS_ERROR,
        "invalid IPv6 address is rejected");
}

void TestExamplePacket()
{
    PktTransmitCfg cfg;
    const std::string path = std::string(BABYBL_EXAMPLES_DIR) + "/tx_udp.xml";
    Check(cfg.LoadFile(path) == 0, "example transmit config loads");
    Check(cfg.Name() == "tx_udp", "example name is parsed");
    Check(cfg.PeriodUS() == 1000000, "example period is parsed");
    Check(cfg.ThreadCount() == 1, "example thread count is parsed");
    Check(cfg.PacketLength() == 78, "example packet length is correct");

    const uint8_t *packet = cfg.Packet();
    const uint8_t expectedDstMac[] = {0x01, 0x00, 0x5e, 0x00, 0x00, 0x01};
    Check(std::memcmp(packet, expectedDstMac, sizeof(expectedDstMac)) == 0,
        "example destination MAC is correct");

    // The example has a 4-byte VLAN tag, so the IPv4 header starts at byte 18.
    Check(packet[18] == 0x45, "example IPv4 version/IHL is correct");
    Check(packet[20] == 0x00 && packet[21] == 0x3c,
        "example IPv4 total length is 60");
    Check(packet[42] == 0x00 && packet[43] == 0x28,
        "example UDP length is 40");

    uint8_t header[20];
    std::memcpy(header, packet + 18, sizeof(header));
    Check(checksum16(0, header, sizeof(header)) == 0,
        "example IPv4 header checksum verifies");
}

void TestIpv6Field()
{
    PktTransmitCfg cfg;
    const std::string xml = R"(
        <transmit name="ipv6" period="1000" threads="2">
          <field name="eth.dst-mac" type="mac-address" lengthBytes="6"
                 value="01:00:5e:00:00:01"/>
          <field name="eth.src-mac" type="mac-address" lengthBytes="6"
                 value="00:11:22:33:44:55"/>
          <field name="eth.typelen" type="unsigned" lengthBytes="2"
                 value="0x86dd"/>
          <field name="ipv6.src" type="ipv6-address" lengthBytes="16"
                 value="2001:db8::1"/>
          <field name="ipv6.dst" type="ipv6-address" lengthBytes="16"
                 value="ff02::1"/>
        </transmit>
    )";

    Check(BuildFromXml(xml, cfg), "IPv6 field config builds");
    Check(cfg.PacketLength() == 46, "IPv6 field packet length is correct");
    Check(cfg.Packet()[14] == 0x20 && cfg.Packet()[15] == 0x01,
        "IPv6 source bytes are written");
}

void TestRejectedConfigs()
{
    PktTransmitCfg cfg;

    Check(!BuildFromXml(R"(<root/>)", cfg),
        "missing transmit element is rejected");
    Check(!BuildFromXml(R"(
        <transmit name="too-big">
          <field name="data" type="bytearray" lengthBytes="3000" value="00"/>
        </transmit>
    )", cfg), "oversized packet is rejected");
    Check(!BuildFromXml(R"(
        <transmit name="short">
          <field name="data" type="bytearray" lengthBytes="2" value="00"/>
        </transmit>
    )", cfg), "short byte array is rejected");
    Check(!BuildFromXml(R"(
        <transmit name="unknown">
          <field name="data" type="unknown" lengthBytes="1" value="00"/>
        </transmit>
    )", cfg), "unknown field type is rejected");
    Check(!BuildFromXml(R"(
        <transmit name="bad-mac">
          <field name="data" type="mac-address" lengthBytes="6"
                 value="zz:00:00:00:00:00"/>
        </transmit>
    )", cfg), "invalid MAC address is rejected");
    Check(!BuildFromXml(R"(
        <transmit name="bad-period" period="0">
          <field name="data" type="bytearray" lengthBytes="1" value="00"/>
        </transmit>
    )", cfg), "invalid period is rejected");
    Check(!BuildFromXml(R"(
        <transmit name="one"><field name="a" type="bytearray" lengthBytes="1"
            value="00"/></transmit>
        <transmit name="two"><field name="b" type="bytearray" lengthBytes="1"
            value="00"/></transmit>
    )", cfg), "multiple transmit elements are rejected");
}
} // namespace

int main()
{
    TestIpv4();
    TestMac();
    TestIpv6();
    TestExamplePacket();
    TestIpv6Field();
    TestRejectedConfigs();

    if (g_failures != 0)
    {
        std::cerr << g_failures << " test(s) failed" << std::endl;
        return 1;
    }

    std::cout << "All tests passed" << std::endl;
    return 0;
}
