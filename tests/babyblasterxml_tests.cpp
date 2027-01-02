/**
 * Regression tests for the packet builder and address helpers.
 *
 * These tests intentionally use a tiny local assertion helper rather than an
 * external test framework so the project remains easy to build in CI.
 */

#include "checksum16.h"
#include "common.h"
#include "ipv4_address.h"
#include "ipv6_address.h"
#include "mac_address.h"
#include "pkt_transmit_cfg.h"

#include <cstdint>
#include <cstring>
#include <iomanip>
#include <iostream>
#include <sstream>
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
std::string MakeConfig(const std::string &fields,
    const std::string &attributes = "name=\"test\"")
{
    return "<transmit " + attributes + ">" + fields + "</transmit>";
}

void TestCommonHelpers()
{
    static_assert(Max(2, 5) == 5);
    static_assert(Min(2, 5) == 2);
    static_assert(Max(-3, -7) == -3);
    static_assert(Min(-3, -7) == -7);

    int lhsCalls = 0;
    int rhsCalls = 0;
    const auto lhs = [&lhsCalls]() { ++lhsCalls; return 7; };
    const auto rhs = [&rhsCalls]() { ++rhsCalls; return 4; };
    Check((Max(lhs(), rhs()) == 7) && (lhsCalls == 1) && (rhsCalls == 1),
        "Max evaluates each argument once");
    Check((Min(lhs(), rhs()) == 4) && (lhsCalls == 2) && (rhsCalls == 2),
        "Min evaluates each argument once");

    std::string hex = "0xAABB";
    strRemoveHexPrefix(hex);
    strRemoveNonHex(hex);
    Check(hex == "AABB", "lowercase 0x hex prefix is stripped");

    hex = "  0Xab cd ";
    strRemoveHexPrefix(hex);
    strRemoveNonHex(hex);
    Check(hex == "abcd", "uppercase 0X prefix and whitespace are stripped");

    hex = "aabb";
    strRemoveHexPrefix(hex);
    Check(hex == "aabb", "value without a hex prefix is unchanged");

    hex = "0x";
    strRemoveHexPrefix(hex);
    strRemoveNonHex(hex);
    Check(hex.empty(), "a bare 0x prefix leaves no hex digits");

    std::ostringstream os;
    os << std::hex << std::showbase << std::setfill('*');
    const auto savedFlags = os.flags();
    const char savedFill = os.fill();
    const uint8_t bytes[] = {0x00, 0xab, 0xff};
    HexDump(bytes, sizeof(bytes), os);
    Check((os.flags() == savedFlags) && (os.fill() == savedFill),
        "HexDump restores stream flags and fill character");
    Check(os.str().find("00 ab ff") != std::string::npos,
        "HexDump writes expected bytes");
}

void TestAllFieldTypes()
{
    PktTransmitCfg cfg;
    const std::string xml = MakeConfig(R"(
        <field name="f.int" type="integer" format="dec" lengthBits="8"
               value="-2"/>
        <field name="f.uint" type="unsigned" format="hex" lengthBits="8"
               value="0xAB"/>
        <field name="f.mac" type="mac-address" lengthBytes="6"
               value="01:02:03:04:05:06"/>
        <field name="f.ipv4" type="ipv4-address" lengthBytes="4"
               value="192.168.1.10"/>
        <field name="f.ipv6" type="ipv6-address" lengthBytes="16"
               value="2001:db8::1"/>
        <field name="f.bytes" type="bytearray" format="hex">
            00 11 22
        </field>
    )");

    Check(BuildFromXml(xml, cfg), "config with every field type builds");
    Check(cfg.PacketLength() == 31, "all field types have expected length");
    const uint8_t *p = cfg.Packet();
    Check(p[0] == 0xFE, "signed integer encodes two's complement");
    Check(p[1] == 0xAB, "unsigned hex integer encodes correctly");
    Check(std::memcmp(p + 2, "\x01\x02\x03\x04\x05\x06", 6) == 0,
        "MAC address encodes correctly");
    Check(std::memcmp(p + 8, "\xC0\xA8\x01\x0A", 4) == 0,
        "IPv4 address encodes correctly");
    Check(p[12] == 0x20 && p[13] == 0x01 && p[14] == 0x0d && p[15] == 0xb8 &&
            p[26] == 0x00 && p[27] == 0x01,
        "IPv6 address encodes correctly");
    Check(std::memcmp(p + 28, "\x00\x11\x22", 3) == 0,
        "bytearray encodes correctly");
}

void TestByteArrayHexPrefix()
{
    PktTransmitCfg cfg;

    // A "0x" prefix is accepted on the value attribute...
    Check(BuildFromXml(MakeConfig(
              "<field name=\"a\" type=\"bytearray\" value=\"0x0011\"/>"),
              cfg),
        "bytearray value with a 0x prefix builds");
    Check(cfg.PacketLength() == 2, "0x-prefixed bytearray length is derived");
    Check((cfg.Packet()[0] == 0x00) && (cfg.Packet()[1] == 0x11),
        "0x-prefixed bytearray encodes correctly");

    // ...and on the element text, with surrounding whitespace.
    Check(BuildFromXml(MakeConfig(R"(
        <field name="a" type="bytearray" format="hex" lengthBytes="2">
            0XAA BB
        </field>
    )"), cfg), "0X-prefixed bytearray text builds");
    Check((cfg.Packet()[0] == 0xAA) && (cfg.Packet()[1] == 0xBB),
        "0X-prefixed bytearray text encodes correctly");

    // The prefix is stripped before the declared length is checked.
    Check(!BuildFromXml(MakeConfig(
              "<field name=\"a\" type=\"bytearray\" lengthBytes=\"1\" "
              "value=\"0x0011\"/>"), cfg),
        "0x-prefixed bytearray longer than declared length is rejected");
}

void TestDerivedFieldEdges()
{
    const std::string ipv4Options = R"(
        <field name="ipv4.version" type="unsigned" lengthBits="4" value="4"/>
        <field name="ipv4.ihl" type="unsigned" lengthBits="4" value="6"/>
        <field name="ipv4.dscp" type="unsigned" lengthBits="6" value="0"/>
        <field name="ipv4.ecn" type="unsigned" lengthBits="2" value="0"/>
        <field name="ipv4.total-length" type="unsigned" lengthBits="16"/>
        <field name="ipv4.identification" type="unsigned" lengthBits="16"
               value="1"/>
        <field name="ipv4.flags" type="unsigned" lengthBits="3" value="0"/>
        <field name="ipv4.fragment-offset" type="unsigned" lengthBits="13"
               value="0"/>
        <field name="ipv4.ttl" type="unsigned" lengthBits="8" value="64"/>
        <field name="ipv4.protocol" type="unsigned" lengthBits="8" value="17"/>
        <field name="ipv4.header-checksum" type="unsigned" lengthBits="16"
               value="0"/>
        <field name="ipv4.src-address" type="ipv4-address" lengthBytes="4"
               value="192.168.1.1"/>
        <field name="ipv4.dst-address" type="ipv4-address" lengthBytes="4"
               value="239.0.0.1"/>
        <field name="ipv4.options" type="bytearray" lengthBytes="4"
               value="01020304"/>
    )";
    const std::string udpPart = R"(
        <field name="udp.src-port" type="unsigned" lengthBytes="2"
               value="1234"/>
        <field name="udp.dst-port" type="unsigned" lengthBytes="2"
               value="4321"/>
        <field name="udp.length" type="unsigned" lengthBytes="2"/>
        <field name="udp.checksum" type="unsigned" lengthBytes="2"/>
        <field name="udp.payload" type="bytearray" lengthBytes="4"
               value="AABBCCDD"/>
    )";

    PktTransmitCfg cfg;
    Check(BuildFromXml(MakeConfig(ipv4Options + udpPart), cfg),
        "IPv4 options with derived lengths and checksums builds");
    Check(cfg.PacketLength() == 36, "IPv4 options packet length is correct");
    Check((cfg.Packet()[2] == 0) && (cfg.Packet()[3] == 36),
        "automatic IPv4 total length includes options");
    Check((cfg.Packet()[28] == 0) && (cfg.Packet()[29] == 12),
        "automatic UDP length is 12");

    uint8_t ipHeader[24];
    std::memcpy(ipHeader, cfg.Packet(), sizeof(ipHeader));
    Check(checksum16(0, ipHeader, sizeof(ipHeader)) == 0,
        "automatic IPv4 header checksum covers options");

    uint8_t pseudo[12];
    std::memcpy(pseudo, cfg.Packet() + 12, 4);
    std::memcpy(pseudo + 4, cfg.Packet() + 16, 4);
    pseudo[8] = 0;
    pseudo[9] = 17;
    pseudo[10] = 0;
    pseudo[11] = 12;
    uint8_t udpSegment[12];
    std::memcpy(udpSegment, cfg.Packet() + 24, sizeof(udpSegment));
    Check(checksum16(checksum16(0, pseudo, sizeof(pseudo)), udpSegment,
              sizeof(udpSegment)) == 0,
        "automatic UDP checksum covers IPv4 pseudo-header and datagram");

    // Derived fields declared before ipv4.version still work, and explicit
    // values override automatic computation.
    PktTransmitCfg overrideCfg;
    const std::string overrideXml = MakeConfig(R"(
        <field name="ipv4.total-length" type="unsigned" lengthBits="16"
               value="99"/>
        <field name="udp.length" type="unsigned" lengthBytes="2" value="7"/>
        <field name="ipv4.version" type="unsigned" lengthBits="4" value="4"/>
        <field name="ipv4.ihl" type="unsigned" lengthBits="4" value="5"/>
        <field name="ipv4.dscp" type="unsigned" lengthBits="6" value="0"/>
        <field name="ipv4.ecn" type="unsigned" lengthBits="2" value="0"/>
        <field name="ipv4.identification" type="unsigned" lengthBits="16"
               value="1"/>
        <field name="ipv4.flags" type="unsigned" lengthBits="3" value="0"/>
        <field name="ipv4.fragment-offset" type="unsigned" lengthBits="13"
               value="0"/>
        <field name="ipv4.ttl" type="unsigned" lengthBits="8" value="64"/>
        <field name="ipv4.protocol" type="unsigned" lengthBits="8" value="17"/>
        <field name="ipv4.header-checksum" type="unsigned" lengthBits="16"
               value="0"/>
        <field name="ipv4.src-address" type="ipv4-address" lengthBytes="4"
               value="192.168.1.1"/>
        <field name="ipv4.dst-address" type="ipv4-address" lengthBytes="4"
               value="239.0.0.1"/>
        <field name="udp.src-port" type="unsigned" lengthBytes="2"
               value="1234"/>
        <field name="udp.dst-port" type="unsigned" lengthBytes="2"
               value="4321"/>
        <field name="udp.checksum" type="unsigned" lengthBytes="2"/>
        <field name="udp.payload" type="bytearray" lengthBytes="4"
               value="AABBCCDD"/>
    )");
    Check(BuildFromXml(overrideXml, overrideCfg),
        "explicit lengths override automatic computation");
    Check((overrideCfg.Packet()[0] == 0) && (overrideCfg.Packet()[1] == 99),
        "explicit ipv4.total-length value is preserved");
    Check((overrideCfg.Packet()[2] == 0) && (overrideCfg.Packet()[3] == 7),
        "explicit udp.length value is preserved");

    // udp.length alone does not require an IPv4 header.
    PktTransmitCfg udpOnly;
    Check(BuildFromXml(MakeConfig(R"(
        <field name="udp.src-port" type="unsigned" lengthBytes="2"
               value="1234"/>
        <field name="udp.dst-port" type="unsigned" lengthBytes="2"
               value="4321"/>
        <field name="udp.length" type="unsigned" lengthBytes="2"/>
        <field name="udp.data" type="bytearray" lengthBytes="2"
               value="AABB"/>
    )"), udpOnly), "automatic UDP length without IPv4 builds");
    Check((udpOnly.Packet()[4] == 0) && (udpOnly.Packet()[5] == 8),
        "UDP-only automatic length is correct");

    // Automatic fields must not be duplicated.
    PktTransmitCfg dup;
    Check(!BuildFromXml(MakeConfig(R"(
        <field name="ipv4.total-length" type="unsigned" lengthBits="16"/>
        <field name="ipv4.total-length" type="unsigned" lengthBits="16"/>
    )"), dup), "duplicate ipv4.total-length is rejected");
    Check(!BuildFromXml(MakeConfig(R"(
        <field name="udp.length" type="unsigned" lengthBytes="2"/>
        <field name="udp.length" type="unsigned" lengthBytes="2" value="8"/>
    )"), dup), "duplicate udp.length is rejected");
    Check(!BuildFromXml(MakeConfig(R"(
        <field name="ipv4.version" type="unsigned" lengthBits="4" value="4"/>
        <field name="ipv4.version" type="unsigned" lengthBits="4" value="4"/>
    )"), dup), "duplicate ipv4.version is rejected");

    // IPv4-derived computations require ipv4.version.
    Check(!BuildFromXml(MakeConfig(R"(
        <field name="ipv4.total-length" type="unsigned" lengthBits="16"/>
        <field name="data" type="bytearray" lengthBytes="2" value="0000"/>
    )"), dup), "automatic total length without ipv4.version is rejected");
    Check(!BuildFromXml(MakeConfig(R"(
        <field name="ipv4.header-checksum" type="unsigned" lengthBits="16"
               value="0"/>
        <field name="data" type="bytearray" lengthBytes="2" value="0000"/>
    )"), dup), "IPv4 header checksum without ipv4.version is rejected");
    Check(!BuildFromXml(MakeConfig(R"(
        <field name="udp.src-port" type="unsigned" lengthBytes="2"
               value="1234"/>
        <field name="udp.checksum" type="unsigned" lengthBytes="2"/>
        <field name="udp.data" type="bytearray" lengthBytes="2" value="AABB"/>
    )"), dup), "UDP checksum without ipv4.version is rejected");
}

void TestMalformedXml()
{
    PktTransmitCfg cfg;

    Check(!BuildFromXml("<transmit/>", cfg),
        "missing name attribute is rejected");
    Check(!BuildFromXml("<transmit name=\"\"/>", cfg),
        "empty name attribute is rejected");
    Check(!BuildFromXml(MakeConfig(
              "<field name=\"a\" type=\"bytearray\" value=\"00\"/>",
              "name=\"test\" period=\"0\""), cfg),
        "zero period is rejected");
    Check(!BuildFromXml(MakeConfig(
              "<field name=\"a\" type=\"bytearray\" value=\"00\"/>",
              "name=\"test\" period=\"4294967296\""), cfg),
        "period exceeding uint32 is rejected");
    Check(!BuildFromXml(MakeConfig(
              "<field name=\"a\" type=\"bytearray\" value=\"00\"/>",
              "name=\"test\" threads=\"0\""), cfg),
        "zero thread count is rejected");
    Check(!BuildFromXml(MakeConfig(
              "<field name=\"a\" type=\"bytearray\" value=\"00\"/>",
              "name=\"test\" threads=\"33\""), cfg),
        "thread count above kMaxThreads is rejected");

    Check(!BuildFromXml(MakeConfig(
              "<field name=\"a\" type=\"integer\" lengthBits=\"8\" "
              "value=\"300\"/>"), cfg),
        "integer out of range for its bit width is rejected");
    Check(!BuildFromXml(MakeConfig(
              "<field name=\"a\" type=\"integer\" lengthBits=\"8\" "
              "value=\"-200\"/>"), cfg),
        "signed integer below minimum for its bit width is rejected");
    Check(!BuildFromXml(MakeConfig(
              "<field name=\"a\" type=\"unsigned\" lengthBits=\"33\" "
              "value=\"1\"/>"), cfg),
        "integer wider than 32 bits is rejected");
    Check(!BuildFromXml(MakeConfig(
              "<field name=\"a\" type=\"unsigned\" lengthBits=\"8\" "
              "value=\"-1\"/>"), cfg),
        "negative unsigned integer is rejected");
    Check(!BuildFromXml(MakeConfig(
              "<field name=\"a\" type=\"unsigned\" value=\"1\"/>"), cfg),
        "integer without length is rejected");
    Check(!BuildFromXml(MakeConfig(
              "<field name=\"a\" type=\"bytearray\" format=\"dec\" "
              "lengthBytes=\"1\" value=\"00\"/>"), cfg),
        "bytearray with non-hex format is rejected");
    Check(!BuildFromXml(MakeConfig(
              "<field name=\"a\" type=\"bytearray\" format=\"bogus\" "
              "lengthBytes=\"1\" value=\"00\"/>"), cfg),
        "unknown format is rejected");
    Check(!BuildFromXml(MakeConfig(
              "<field name=\"a\" type=\"bytearray\" value=\"000\"/>"), cfg),
        "odd-length hex bytearray is rejected");
    Check(!BuildFromXml(MakeConfig(
              "<field name=\"a\" type=\"bytearray\" lengthBytes=\"2\" "
              "value=\"00\"/>"), cfg),
        "bytearray value shorter than declared length is rejected");
    Check(!BuildFromXml(MakeConfig(
              "<field name=\"a\" type=\"bytearray\" lengthBytes=\"1\" "
              "value=\"0000\"/>"), cfg),
        "bytearray value longer than declared length is rejected");
    Check(!BuildFromXml(MakeConfig(
              "<field name=\"a\" type=\"mac-address\" lengthBytes=\"5\" "
              "value=\"01:02:03:04:05:06\"/>"), cfg),
        "MAC address with wrong length is rejected");
    Check(!BuildFromXml(MakeConfig(
              "<field name=\"a\" type=\"ipv4-address\" lengthBytes=\"4\" "
              "value=\"999.1.1.1\"/>"), cfg),
        "invalid IPv4 address is rejected");
    Check(!BuildFromXml(MakeConfig(
              "<field name=\"a\" type=\"ipv6-address\" lengthBytes=\"16\" "
              "value=\"not-an-address\"/>"), cfg),
        "invalid IPv6 address is rejected");
    Check(!BuildFromXml(MakeConfig(
              "<field name=\"a\" type=\"unsigned\" lengthBits=\"3\" "
              "value=\"1\"/>"), cfg),
        "non-byte-aligned total packet length is rejected");
    Check(!BuildFromXml(MakeConfig(
              "<field/>"), cfg),
        "field without name or type is rejected");
}

void TestCapacityBoundaries()
{
    PktTransmitCfg cfg;

    const std::string maxBytes(2 * ETH_MAX_PKT_LEN_B, '0');
    Check(BuildFromXml(MakeConfig(
              "<field name=\"max\" type=\"bytearray\" value=\"" + maxBytes +
              "\"/>"), cfg),
        "packet of exactly ETH_MAX_PKT_LEN_B bytes builds");
    Check(cfg.PacketLength() == ETH_MAX_PKT_LEN_B,
        "maximum-size packet length is correct");

    const std::string tooManyBytes(2 * (ETH_MAX_PKT_LEN_B + 1), '0');
    Check(!BuildFromXml(MakeConfig(
              "<field name=\"too-big\" type=\"bytearray\" value=\"" +
              tooManyBytes + "\"/>"), cfg),
        "packet one byte over ETH_MAX_PKT_LEN_B is rejected");

    const std::string almostMaxBytes(2 * (ETH_MAX_PKT_LEN_B - 1), '0');
    Check(BuildFromXml(MakeConfig(
              "<field name=\"almost\" type=\"bytearray\" value=\"" +
              almostMaxBytes + "\"/>"
              "<field name=\"last\" type=\"unsigned\" lengthBits=\"8\" "
              "value=\"7\"/>"), cfg),
        "split fields filling exactly ETH_MAX_PKT_LEN_B bytes build");
    Check((cfg.PacketLength() == ETH_MAX_PKT_LEN_B) &&
            (cfg.Packet()[ETH_MAX_PKT_LEN_B - 1] == 7),
        "last byte of maximum-size packet is correct");

    Check(!BuildFromXml(MakeConfig(
              "<field name=\"almost\" type=\"bytearray\" value=\"" +
              almostMaxBytes + "\"/>"
              "<field name=\"last\" type=\"unsigned\" lengthBits=\"8\" "
              "value=\"7\"/>"
              "<field name=\"overflow\" type=\"unsigned\" lengthBits=\"1\" "
              "value=\"1\"/>"), cfg),
        "field crossing the packet capacity is rejected");

    Check(!BuildFromXml(MakeConfig(
              "<field name=\"too-many-bits\" type=\"bytearray\" "
              "lengthBits=\"16008\" value=\"00\"/>"), cfg),
        "declared length exceeding capacity via lengthBits is rejected");
}

void TestDeclarativeSections()
{
    PktTransmitCfg cfg;
    const std::string xml = MakeConfig(R"(
        <field name="v" section="ipv4" role="version" type="unsigned"
               lengthBits="4" value="4"/>
        <field name="ipv4.ihl" type="unsigned" lengthBits="4" value="5"/>
        <field name="dscp" type="unsigned" lengthBits="6" value="0"/>
        <field name="ecn" type="unsigned" lengthBits="2" value="0"/>
        <field name="len" section="ipv4" role="total-length" type="unsigned"
               lengthBits="16"/>
        <field name="id" type="unsigned" lengthBits="16" value="1"/>
        <field name="flags" type="unsigned" lengthBits="3" value="0"/>
        <field name="frag" type="unsigned" lengthBits="13" value="0"/>
        <field name="ttl" type="unsigned" lengthBits="8" value="64"/>
        <field name="proto" type="unsigned" lengthBits="8" value="17"/>
        <field name="csum" section="ipv4" role="header-checksum"
               type="unsigned" lengthBits="16" value="0"/>
        <field name="src" section="ipv4" type="ipv4-address" lengthBytes="4"
               value="192.168.1.1"/>
        <field name="dst" section="ipv4" type="ipv4-address" lengthBytes="4"
               value="239.0.0.1"/>
        <field name="uhdr" section="udp" role="header" type="unsigned"
               lengthBytes="2" value="1234"/>
        <field name="udp.dst-port" type="unsigned" lengthBytes="2"
               value="4321"/>
        <field name="ulen" section="udp" role="length" type="unsigned"
               lengthBytes="2"/>
        <field name="ucsum" section="udp" role="checksum" type="unsigned"
               lengthBytes="2"/>
        <field name="payload" type="bytearray" lengthBytes="2"
               value="AABB"/>
    )");

    Check(BuildFromXml(xml, cfg),
        "explicit section/role attributes build alongside legacy names");
    Check(cfg.PacketLength() == 30, "declarative packet length is correct");
    Check((cfg.Packet()[2] == 0) && (cfg.Packet()[3] == 30),
        "declarative IPv4 total length is computed from section anchor");
    Check((cfg.Packet()[24] == 0) && (cfg.Packet()[25] == 10),
        "declarative UDP length is computed from section anchor");
    uint8_t ipHeader[20];
    std::memcpy(ipHeader, cfg.Packet(), sizeof(ipHeader));
    Check(checksum16(0, ipHeader, sizeof(ipHeader)) == 0,
        "declarative IPv4 header checksum is correct");
    uint8_t pseudo[12];
    std::memcpy(pseudo, cfg.Packet() + 12, 4);
    std::memcpy(pseudo + 4, cfg.Packet() + 16, 4);
    pseudo[8] = 0;
    pseudo[9] = 17;
    pseudo[10] = 0;
    pseudo[11] = 10;
    uint8_t udpSegment[10];
    std::memcpy(udpSegment, cfg.Packet() + 20, sizeof(udpSegment));
    Check(checksum16(checksum16(0, pseudo, sizeof(pseudo)), udpSegment,
              sizeof(udpSegment)) == 0,
        "declarative UDP checksum is correct");

    Check(!BuildFromXml(MakeConfig(
              "<field name=\"v\" section=\"bogus\" role=\"version\" "
              "type=\"unsigned\" lengthBits=\"4\" value=\"4\"/>"),
              cfg),
        "unknown section is rejected");
    Check(!BuildFromXml(MakeConfig(
              "<field name=\"v\" section=\"ipv4\" role=\"bogus\" "
              "type=\"unsigned\" lengthBits=\"4\" value=\"4\"/>"),
              cfg),
        "unknown role is rejected");
    Check(!BuildFromXml(MakeConfig(
              "<field name=\"v\" section=\"udp\" role=\"version\" "
              "type=\"unsigned\" lengthBits=\"4\" value=\"4\"/>"),
              cfg),
        "role conflicting with section is rejected");
    Check(!BuildFromXml(MakeConfig(
              "<field name=\"ipv4.version\" section=\"udp\" "
              "type=\"unsigned\" lengthBits=\"4\" value=\"4\"/>"),
              cfg),
        "legacy field name conflicting with section is rejected");
    Check(!BuildFromXml(MakeConfig(R"(
        <field name="a" section="ipv4" role="total-length" type="unsigned"
               lengthBits="16"/>
        <field name="b" section="ipv4" role="total-length" type="unsigned"
               lengthBits="16"/>
    )"), cfg),
        "duplicate explicit role is rejected");
    Check(!BuildFromXml(MakeConfig(R"(
        <field name="a" section="ipv4" role="total-length" type="unsigned"
               lengthBits="16"/>
        <field name="b" type="bytearray" lengthBytes="2" value="0000"/>
    )"), cfg),
        "derived explicit role without section anchor is rejected");
}

void TestTransmitParameters()
{
    PktTransmitCfg cfg;
    const std::string field =
        "<field name=\"a\" type=\"bytearray\" value=\"00\"/>";

    Check(BuildFromXml(MakeConfig(field), cfg),
        "config without transmit parameters builds");
    Check((cfg.PeriodUS() == 1000000) && (cfg.ThreadCount() == 1) &&
            (cfg.DurationSeconds() == 0) && (cfg.Count() == 0),
        "transmit parameters default when attributes are omitted");

    Check(BuildFromXml(MakeConfig(field,
              "name=\"test\" period=\"2500\" threads=\"4\" duration=\"7\" "
              "count=\"123\""), cfg),
        "config with all transmit attributes builds");
    Check((cfg.PeriodUS() == 2500) && (cfg.ThreadCount() == 4) &&
            (cfg.DurationSeconds() == 7) && (cfg.Count() == 123),
        "period, threads, duration, and count attributes are parsed");

    Check(BuildFromXml(MakeConfig(field,
              "name=\"test\" duration=\"0\" count=\"0\""), cfg),
        "zero duration and count attributes are accepted as unlimited");
    Check((cfg.DurationSeconds() == 0) && (cfg.Count() == 0) &&
            (cfg.PeriodUS() == 1000000) && (cfg.ThreadCount() == 1),
        "reloading without optional attributes restores defaults");

    Check(BuildFromXml(MakeConfig(field,
              "name=\"test\" duration=\"18446744073709551615\" "
              "count=\"18446744073709551615\""), cfg),
        "uint64 maximum duration and count are accepted");
    Check((cfg.DurationSeconds() == UINT64_MAX) &&
            (cfg.Count() == UINT64_MAX),
        "uint64 maximum values are preserved");

    Check(!BuildFromXml(MakeConfig(field, "name=\"test\" duration=\"-1\""), cfg),
        "negative duration attribute is rejected");
    Check(!BuildFromXml(MakeConfig(field, "name=\"test\" duration=\"abc\""), cfg),
        "non-numeric duration attribute is rejected");
    Check(!BuildFromXml(MakeConfig(field, "name=\"test\" duration=\"\""), cfg),
        "empty duration attribute is rejected");
    Check(!BuildFromXml(MakeConfig(field,
              "name=\"test\" duration=\"10s\""), cfg),
        "duration attribute with trailing junk is rejected");
    Check(!BuildFromXml(MakeConfig(field,
              "name=\"test\" duration=\"18446744073709551616\""), cfg),
        "duration attribute overflowing uint64 is rejected");
    Check(!BuildFromXml(MakeConfig(field, "name=\"test\" count=\"-1\""), cfg),
        "negative count attribute is rejected");
    Check(!BuildFromXml(MakeConfig(field, "name=\"test\" count=\"abc\""), cfg),
        "non-numeric count attribute is rejected");
    Check(!BuildFromXml(MakeConfig(field, "name=\"test\" count=\"\""), cfg),
        "empty count attribute is rejected");
    Check(!BuildFromXml(MakeConfig(field,
              "name=\"test\" count=\"18446744073709551616\""), cfg),
        "count attribute overflowing uint64 is rejected");

    Check(BuildFromXml(MakeConfig(field,
              "name=\"test\" period=\"1000\" threads=\"2\""), cfg),
        "config for setter override checks builds");
    Check(cfg.SetPeriodUS(50000) && (cfg.PeriodUS() == 50000),
        "SetPeriodUS applies a positive period");
    Check(!cfg.SetPeriodUS(0) && (cfg.PeriodUS() == 50000),
        "SetPeriodUS rejects zero without changing the period");
    Check(cfg.SetThreadCount(PktTransmitCfg::kMaxThreads) &&
            (cfg.ThreadCount() == PktTransmitCfg::kMaxThreads),
        "SetThreadCount accepts kMaxThreads");
    Check(!cfg.SetThreadCount(0) &&
            (cfg.ThreadCount() == PktTransmitCfg::kMaxThreads),
        "SetThreadCount rejects zero without changing thread count");
    Check(!cfg.SetThreadCount(PktTransmitCfg::kMaxThreads + 1) &&
            (cfg.ThreadCount() == PktTransmitCfg::kMaxThreads),
        "SetThreadCount rejects values above kMaxThreads");

    // Simulate command-line overrides replacing XML attribute values,
    // including explicit zeros for duration/count.
    cfg.SetDurationSeconds(0);
    cfg.SetCount(0);
    Check(cfg.SetPeriodUS(100) && cfg.SetThreadCount(1),
        "override setters succeed");
    Check((cfg.PeriodUS() == 100) && (cfg.ThreadCount() == 1) &&
            (cfg.DurationSeconds() == 0) && (cfg.Count() == 0),
        "overrides replace values previously loaded from XML");

    cfg.Clear();
    Check((cfg.DurationSeconds() == 0) && (cfg.Count() == 0) &&
            (cfg.PeriodUS() == 1000000) && (cfg.ThreadCount() == 1),
        "Clear resets transmit parameters to defaults");
}

} // namespace

int main()
{
    TestIpv4();
    TestCommonHelpers();
    TestMac();
    TestIpv6();
    TestExamplePacket();
    TestIpv6Field();
    TestArpRequest();
    TestGratuitousArp();
    TestIcmpEchoRequest();
    TestRawL2();
    TestRejectedConfigs();
    TestAllFieldTypes();
    TestByteArrayHexPrefix();
    TestDerivedFieldEdges();
    TestDeclarativeSections();
    TestMalformedXml();
    TestCapacityBoundaries();
    TestTransmitParameters();

    if (g_failures != 0)
    {
        std::cerr << g_failures << " test(s) failed" << std::endl;
        return 1;
    }

    std::cout << "All tests passed" << std::endl;
    return 0;
}
