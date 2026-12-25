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

    // The UDP checksum field is generated because the example omits its value.
    // Verify the pseudo-header plus UDP datagram sums to zero.
    uint8_t pseudo[12];
    std::memcpy(pseudo, packet + 30, 4);     // IPv4 source address
    std::memcpy(pseudo + 4, packet + 34, 4); // IPv4 destination address
    pseudo[8] = 0;
    pseudo[9] = 17; // UDP
    pseudo[10] = 0x00;
    pseudo[11] = 0x28; // UDP length 40
    uint8_t udpSegment[40];
    std::memcpy(udpSegment, packet + 38, sizeof(udpSegment));
    const uint16_t partial = checksum16(0, pseudo, sizeof(pseudo));
    Check(checksum16(partial, udpSegment, sizeof(udpSegment)) == 0,
        "example UDP checksum verifies");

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

void TestArpRequest()
{
    PktTransmitCfg cfg;
    Check(cfg.LoadFile(std::string(BABYBL_EXAMPLES_DIR) +
              "/tx_arp_req.xml") == 0,
        "ARP request example loads");
    Check(cfg.PacketLength() == 60, "ARP request is padded to 60 bytes");

    const uint8_t *packet = cfg.Packet();
    Check(packet[12] == 0x08 && packet[13] == 0x06,
        "ARP request EtherType is 0x0806");
    Check(packet[14] == 0x00 && packet[15] == 0x01,
        "ARP hardware type is Ethernet");
    Check(packet[16] == 0x08 && packet[17] == 0x00,
        "ARP protocol type is IPv4");
    Check(packet[18] == 6 && packet[19] == 4,
        "ARP hardware/protocol lengths are 6/4");
    Check(packet[20] == 0x00 && packet[21] == 0x01,
        "ARP operation is request");
    Check(packet[38] == 192 && packet[39] == 168 && packet[40] == 1 &&
            packet[41] == 1,
        "ARP target address is 192.168.1.1");

    for (size_t i = 42; i < 60; i++)
    {
        Check(packet[i] == 0, "ARP request padding is zero");
    }
}

void TestGratuitousArp()
{
    PktTransmitCfg cfg;
    Check(cfg.LoadFile(std::string(BABYBL_EXAMPLES_DIR) +
              "/tx_arp_grat.xml") == 0,
        "gratuitous ARP example loads");
    Check(cfg.PacketLength() == 60, "gratuitous ARP is padded to 60 bytes");

    const uint8_t *packet = cfg.Packet();
    Check(packet[12] == 0x08 && packet[13] == 0x06,
        "gratuitous ARP EtherType is 0x0806");
    Check(packet[20] == 0x00 && packet[21] == 0x01,
        "gratuitous ARP uses a request operation");
    Check(std::memcmp(packet + 28, packet + 38, 4) == 0,
        "gratuitous ARP sender and target IP match");
    Check(std::memcmp(packet + 32, "\0\0\0\0\0\0", 6) == 0,
        "gratuitous ARP target MAC is zero");
}

void TestIcmpEchoRequest()
{
    PktTransmitCfg cfg;
    Check(cfg.LoadFile(std::string(BABYBL_EXAMPLES_DIR) +
              "/tx_icmp_echo_req.xml") == 0,
        "ICMP echo request example loads");
    Check(cfg.PacketLength() == 74, "ICMP echo request packet length is 74");

    const uint8_t *packet = cfg.Packet();
    Check(packet[12] == 0x08 && packet[13] == 0x00,
        "ICMP Echo EtherType is IPv4");
    Check(packet[14] == 0x45, "ICMP Echo IPv4 version/IHL is correct");
    Check(packet[16] == 0x00 && packet[17] == 0x3c,
        "ICMP Echo IPv4 total length is 60");
    Check(packet[23] == 1, "ICMP Echo IPv4 protocol is ICMP");
    Check(packet[34] == 8 && packet[35] == 0,
        "ICMP Echo type/code is 8/0");
    Check(packet[36] == 0xf4 && packet[37] == 0xc9,
        "ICMP Echo checksum is correct");
    Check(packet[38] == 0x12 && packet[39] == 0x34,
        "ICMP Echo identifier is correct");
    Check(packet[40] == 0x00 && packet[41] == 0x01,
        "ICMP Echo sequence is correct");

    uint8_t ipHeader[20];
    std::memcpy(ipHeader, packet + 14, sizeof(ipHeader));
    Check(checksum16(0, ipHeader, sizeof(ipHeader)) == 0,
        "ICMP Echo IPv4 header checksum verifies");

    uint8_t icmpSegment[40];
    std::memcpy(icmpSegment, packet + 34, sizeof(icmpSegment));
    Check(checksum16(0, icmpSegment, sizeof(icmpSegment)) == 0,
        "ICMP Echo checksum verifies");
}

void TestRawL2()
{
    PktTransmitCfg cfg;
    Check(cfg.LoadFile(std::string(BABYBL_EXAMPLES_DIR) +
              "/tx_eth_raw.xml") == 0,
        "raw L2 example loads");
    Check(cfg.PacketLength() == 60, "raw L2 packet length is 60");

    const uint8_t *packet = cfg.Packet();
    Check(packet[12] == 0x00 && packet[13] == 0x2e,
        "raw L2 length field is 46");
    Check((static_cast<uint32_t>(packet[13]) + 14u) == cfg.PacketLength(),
        "raw L2 length field matches the payload length");

    for (size_t i = 0; i < 46; i++)
    {
        Check(packet[14 + i] == static_cast<uint8_t>(i),
            "raw L2 payload bytes are sequential");
    }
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
    Check(!BuildFromXml(R"(
        <extra/><transmit name="leading"><field name="data" type="bytearray"
            lengthBytes="1" value="00"/></transmit>
    )", cfg), "leading top-level element is rejected");
    Check(!BuildFromXml(R"(
        <transmit name="trailing"><field name="data" type="bytearray"
            lengthBytes="1" value="00"/></transmit><extra/>
    )", cfg), "trailing top-level element is rejected");
    Check(!BuildFromXml(R"(
        <transmit name="malformed"><field name="data" type="bytearray"
            lengthBytes="1" value="00"/>
    )", cfg), "malformed XML is rejected");
    Check(!BuildFromXml(R"(
        <transmit name="missing-value"><field name="data" type="bytearray"
            lengthBytes="1"/></transmit>
    )", cfg), "field without a value is rejected");
}
} // namespace

int main()
{
    TestIpv4();
    TestMac();
    TestIpv6();
    TestExamplePacket();
    TestIpv6Field();
    TestArpRequest();
    TestGratuitousArp();
    TestIcmpEchoRequest();
    TestRawL2();
    TestRejectedConfigs();

    if (g_failures != 0)
    {
        std::cerr << g_failures << " test(s) failed" << std::endl;
        return 1;
    }

    std::cout << "All tests passed" << std::endl;
    return 0;
}
