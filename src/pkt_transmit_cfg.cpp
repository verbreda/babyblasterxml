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

#include <algorithm>
#include <array>
#include <cstring>
#include <iostream>
#include <iterator>
#include <string>
#include <string_view>
#include <tuple>
#include <utility>

#include "checksum16.h"
#include "pkt_data_value.h"
#include "pkt_transmit_cfg.h"
#include "tinyxml2.h"

using namespace tinyxml2;

namespace
{
constexpr uint32_t kPacketCapacityBits = ETH_MAX_PKT_LEN_B * 8;

// Declarative section/role model for derived protocol fields. Legacy XML
// configs using "ipv4.*"/"udp.*" field names are resolved through
// kFieldDescriptors; configs can also assign roles explicitly with the
// "section" and "role" attributes on a <field> element.
enum class SectionId
{
    Ipv4,
    Udp,
    Count
};

enum class FieldRole
{
    Ipv4Version,
    Ipv4Ihl,
    Ipv4HeaderChecksum,
    Ipv4TotalLength,
    UdpHeader,
    UdpLength,
    UdpChecksum,
    Count
};

enum class SpanKind
{
    RestOfPacket,
    IhlHeader
};

enum class DerivedKind
{
    None,
    Length,
    Ipv4HeaderChecksum,
    UdpChecksum
};

struct FieldDescriptor
{
    const char *name;
    SectionId section;
    FieldRole role;
};

struct DerivedSpec
{
    FieldRole role;
    DerivedKind kind;
    SpanKind span;
    uint32_t minSpanBytes;
    uint32_t maxSpanBytes;   // 0 means no protocol-specific upper bound
    SectionId pseudoSection; // Count = no IP pseudo-header
    uint8_t pseudoProtocol;  // IP protocol number in the pseudo-header
};

struct SectionSpec
{
    const char *name;
    FieldRole anchorRole;
    uint32_t srcAddrOffsetBytes;
    uint32_t dstAddrOffsetBytes;
    std::array<DerivedSpec, 2> derived;
};

constexpr FieldDescriptor kFieldDescriptors[] = {
    {"ipv4.version", SectionId::Ipv4, FieldRole::Ipv4Version},
    {"ipv4.ihl", SectionId::Ipv4, FieldRole::Ipv4Ihl},
    {"ipv4.header-checksum", SectionId::Ipv4, FieldRole::Ipv4HeaderChecksum},
    {"ipv4.total-length", SectionId::Ipv4, FieldRole::Ipv4TotalLength},
    {"udp.src-port", SectionId::Udp, FieldRole::UdpHeader},
    {"udp.length", SectionId::Udp, FieldRole::UdpLength},
    {"udp.checksum", SectionId::Udp, FieldRole::UdpChecksum},
};

constexpr std::pair<const char *, FieldRole> kRoleNames[] = {
    {"version", FieldRole::Ipv4Version},
    {"ihl", FieldRole::Ipv4Ihl},
    {"header-checksum", FieldRole::Ipv4HeaderChecksum},
    {"total-length", FieldRole::Ipv4TotalLength},
    {"header", FieldRole::UdpHeader},
    {"length", FieldRole::UdpLength},
    {"checksum", FieldRole::UdpChecksum},
};

constexpr SectionSpec kSections[] = {
    {
        "ipv4",
        FieldRole::Ipv4Version,
        12,
        16,
        {{
            {FieldRole::Ipv4TotalLength, DerivedKind::Length,
                SpanKind::RestOfPacket, 20, UINT16_MAX,
                SectionId::Count, 0},
            {FieldRole::Ipv4HeaderChecksum, DerivedKind::Ipv4HeaderChecksum,
                SpanKind::IhlHeader, 20, 60,
                SectionId::Count, 0},
        }},
    },
    {
        "udp",
        FieldRole::UdpHeader,
        0,
        0,
        {{
            {FieldRole::UdpLength, DerivedKind::Length,
                SpanKind::RestOfPacket, 8, UINT16_MAX,
                SectionId::Count, 0},
            {FieldRole::UdpChecksum, DerivedKind::UdpChecksum,
                SpanKind::RestOfPacket, 8, UINT16_MAX,
                SectionId::Ipv4, 17},
        }},
    },
};

constexpr size_t kSectionCount = std::size(kSections);
constexpr size_t kDerivedFieldCount = kSections[0].derived.size();

static_assert(std::size(kFieldDescriptors) ==
    static_cast<size_t>(FieldRole::Count));
static_assert(std::size(kRoleNames) == static_cast<size_t>(FieldRole::Count));

constexpr SectionId SectionFromName(std::string_view name)
{
    const auto it = std::find_if(std::begin(kSections), std::end(kSections),
        [name](const SectionSpec &section) { return name == section.name; });
    return (it == std::end(kSections))
        ? SectionId::Count
        : static_cast<SectionId>(it - std::begin(kSections));
}

constexpr FieldRole FieldRoleFromName(std::string_view name)
{
    const auto it = std::find_if(std::begin(kRoleNames), std::end(kRoleNames),
        [name](const std::pair<const char *, FieldRole> &entry) {
            return name == entry.first;
        });
    return (it == std::end(kRoleNames)) ? FieldRole::Count : it->second;
}

constexpr const char *RoleName(FieldRole role)
{
    const auto it = std::find_if(std::begin(kRoleNames), std::end(kRoleNames),
        [role](const std::pair<const char *, FieldRole> &entry) {
            return entry.second == role;
        });
    return (it == std::end(kRoleNames)) ? "unknown" : it->first;
}

constexpr SectionId SectionForRole(FieldRole role)
{
    const auto it = std::find_if(std::begin(kFieldDescriptors),
        std::end(kFieldDescriptors),
        [role](const FieldDescriptor &descriptor) {
            return descriptor.role == role;
        });
    return (it == std::end(kFieldDescriptors)) ? SectionId::Count
                                               : it->section;
}

constexpr const FieldDescriptor *FindFieldDescriptor(std::string_view fieldName)
{
    const auto it = std::find_if(std::begin(kFieldDescriptors),
        std::end(kFieldDescriptors),
        [fieldName](const FieldDescriptor &descriptor) {
            return fieldName == descriptor.name;
        });
    return (it == std::end(kFieldDescriptors)) ? nullptr : &*it;
}

struct DerivedLookup
{
    SectionId section = SectionId::Count;
    size_t index = 0;
    const DerivedSpec *spec = nullptr;
};

DerivedLookup FindDerivedSpec(FieldRole role)
{
    for (size_t s = 0; s < kSectionCount; ++s)
    {
        for (size_t d = 0; d < kDerivedFieldCount; ++d)
        {
            if (kSections[s].derived[d].role == role)
            {
                return {static_cast<SectionId>(s), d, &kSections[s].derived[d]};
            }
        }
    }
    return {};
}

consteval bool ValidateSectionTables()
{
    for (size_t s = 0; s < kSectionCount; ++s)
    {
        if (SectionFromName(kSections[s].name) != static_cast<SectionId>(s))
        {
            return false;
        }
        for (size_t d = 0; d < kDerivedFieldCount; ++d)
        {
            const DerivedSpec &spec = kSections[s].derived[d];
            if ((spec.kind == DerivedKind::None) ||
                (SectionForRole(spec.role) != static_cast<SectionId>(s)) ||
                ((spec.maxSpanBytes != 0) &&
                    (spec.maxSpanBytes < spec.minSpanBytes)) ||
                ((spec.pseudoSection != SectionId::Count) &&
                    ((spec.pseudoSection >= SectionId::Count) ||
                        (spec.pseudoProtocol == 0))))
            {
                return false;
            }
        }
    }
    return std::all_of(std::begin(kFieldDescriptors),
        std::end(kFieldDescriptors),
        [](const FieldDescriptor &descriptor) {
            return (descriptor.role != FieldRole::Count) &&
                (descriptor.role < FieldRole::Count) &&
                (descriptor.section < SectionId::Count) &&
                (SectionForRole(descriptor.role) == descriptor.section);
        });
}

static_assert(ValidateSectionTables());

struct ResolvedField
{
    SectionId section = SectionId::Count;
    FieldRole role = FieldRole::Count;
};

bool ResolveField(const XMLElement *field,
    const std::string &fieldName,
    ResolvedField &out,
    std::string &error)
{
    const char *sectionAttr = field->Attribute("section");
    SectionId attrSection = SectionId::Count;
    if (sectionAttr != nullptr)
    {
        attrSection = SectionFromName(sectionAttr);
        if (attrSection == SectionId::Count)
        {
            error = "unknown section " + std::string(sectionAttr);
            return false;
        }
    }

    const char *roleAttr = field->Attribute("role");
    if (roleAttr != nullptr)
    {
        const FieldRole role = FieldRoleFromName(roleAttr);
        if (role == FieldRole::Count)
        {
            error = "unknown role " + std::string(roleAttr);
            return false;
        }
        const SectionId roleSection = SectionForRole(role);
        if ((attrSection != SectionId::Count) && (attrSection != roleSection))
        {
            error = std::string("role ") + roleAttr +
                " does not belong to section " + sectionAttr;
            return false;
        }
        out.section = roleSection;
        out.role = role;
        return true;
    }

    const FieldDescriptor *descriptor = FindFieldDescriptor(fieldName);
    if (descriptor != nullptr)
    {
        if ((attrSection != SectionId::Count) &&
            (attrSection != descriptor->section))
        {
            error = "field " + fieldName +
                " does not belong to section " + sectionAttr;
            return false;
        }
        out.section = descriptor->section;
        out.role = descriptor->role;
    }
    else
    {
        out.section = attrSection;
    }
    return true;
}

bool ParseUnsigned32(const std::string &text, uint32_t &value)
{
    if (text.empty() || (text.front() == '-'))
    {
        return false;
    }

    try
    {
        size_t consumed = 0;
        const unsigned long long parsed = std::stoull(text, &consumed, 0);
        if ((consumed != text.size()) || (parsed > UINT32_MAX))
        {
            return false;
        }
        value = static_cast<uint32_t>(parsed);
        return true;
    }
    catch (const std::exception &)
    {
        return false;
    }
}

DataFormat_t GetFieldFormat(const XMLElement *field, DataType_t type)
{
    const char *format = field->Attribute("format");
    if ((format == nullptr) || (strcmp(format, "default") == 0))
    {
        return DataTypeDefaultFormat(type);
    }
    return DataFormatFromString(format);
}

bool ParseUnsigned64(const std::string &text, uint64_t &value)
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

bool ParseSigned64(const std::string &text, int64_t &value)
{
    if (text.empty())
    {
        return false;
    }

    try
    {
        size_t consumed = 0;
        const long long parsed = std::stoll(text, &consumed, 0);
        if (consumed != text.size())
        {
            return false;
        }
        value = static_cast<int64_t>(parsed);
        return true;
    }
    catch (const std::exception &)
    {
        return false;
    }
}

bool ParseHexByte(const std::string &text, size_t offset, uint8_t &value)
{
    const auto hexDigit = [](char c) {
        if ((c >= '0') && (c <= '9'))
        {
            return c - '0';
        }
        if ((c >= 'a') && (c <= 'f'))
        {
            return c - 'a' + 10;
        }
        if ((c >= 'A') && (c <= 'F'))
        {
            return c - 'A' + 10;
        }
        return -1;
    };

    if ((offset + 1) >= text.size())
    {
        return false;
    }

    const int high = hexDigit(text[offset]);
    const int low = hexDigit(text[offset + 1]);
    if ((high < 0) || (low < 0))
    {
        return false;
    }

    value = static_cast<uint8_t>((high << 4) | low);
    return true;
}

void WriteU16(uint8_t *packet, uint32_t byteOffset, uint16_t value)
{
    packet[byteOffset] = static_cast<uint8_t>(value >> 8);
    packet[byteOffset + 1] = static_cast<uint8_t>(value & 0xFF);
}
} // namespace

PktTransmitCfg::PktTransmitCfg()
{
}

PktTransmitCfg::~PktTransmitCfg()
{
}

int PktTransmitCfg::GetFieldLength(const XMLElement *pFieldNode)
{
    const char *nodeName = pFieldNode->Attribute("name");
    if (!nodeName)
    {
        std::cerr << "ERROR: field missing name attribute" << std::endl;
        return -1;
    }

    const char *nodeType = pFieldNode->Attribute("type");
    if (!nodeType)
    {
        std::cerr << "ERROR: field " << nodeName << " missing type attribute"
                  << std::endl;
        return -1;
    }

    const DataType_t dataType = DataTypeFromString(nodeType);
    if (dataType == DataTypeUnknown)
    {
        std::cerr << "ERROR: field " << nodeName << " has unknown type "
                  << nodeType << std::endl;
        return -1;
    }

    unsigned int lengthBits = 0;
    if (XML_SUCCESS ==
        pFieldNode->QueryUnsignedAttribute("lengthBits", &lengthBits))
    {
        if ((lengthBits == 0) || (lengthBits > kPacketCapacityBits))
        {
            std::cerr << "ERROR: field " << nodeName
                      << " has invalid lengthBits" << std::endl;
            return -1;
        }
        return static_cast<int>(lengthBits);
    }

    unsigned int lengthBytes = 0;
    if (XML_SUCCESS ==
        pFieldNode->QueryUnsignedAttribute("lengthBytes", &lengthBytes))
    {
        if ((lengthBytes == 0) || (lengthBytes > (kPacketCapacityBits / 8)))
        {
            std::cerr << "ERROR: field " << nodeName
                      << " has invalid lengthBytes" << std::endl;
            return -1;
        }
        return static_cast<int>(lengthBytes * 8);
    }

    if (dataType != DataTypeByteArray)
    {
        std::cerr << "ERROR: field " << nodeName
                  << " is missing lengthBits or lengthBytes" << std::endl;
        return -1;
    }

    const DataFormat_t dataFormat = GetFieldFormat(pFieldNode, dataType);
    if (dataFormat != DataFormatHex)
    {
        std::cerr << "ERROR: field " << nodeName
                  << " is a byte array without a hex format" << std::endl;
        return -1;
    }

    const char *nodeValue = pFieldNode->Attribute("value");
    if (!nodeValue)
    {
        nodeValue = pFieldNode->GetText();
    }
    if (!nodeValue)
    {
        std::cerr << "ERROR: field " << nodeName
                  << " is missing lengthBits, lengthBytes, and value"
                  << std::endl;
        return -1;
    }

    std::string strValue(nodeValue);
    strRemoveHexPrefix(strValue);
    strRemoveNonHex(strValue);
    if (strValue.empty() || ((strValue.size() % 2) != 0))
    {
        std::cerr << "ERROR: field " << nodeName
                  << " has an invalid hex byte array" << std::endl;
        return -1;
    }

    const size_t lengthBytesFromValue = strValue.size() / 2;
    if (lengthBytesFromValue > (kPacketCapacityBits / 8))
    {
        std::cerr << "ERROR: field " << nodeName
                  << " is larger than the packet buffer" << std::endl;
        return -1;
    }

    return static_cast<int>(lengthBytesFromValue * 8);
}

int PktTransmitCfg::AddFieldElementToBuffer(const XMLElement *pFieldNode)
{
    const char *nodeName = pFieldNode->Attribute("name");
    if (!nodeName)
    {
        std::cerr << "ERROR: field missing name attribute" << std::endl;
        return 1;
    }

    const std::string fieldName(nodeName);
    ResolvedField resolved;
    std::string resolveError;
    if (!ResolveField(pFieldNode, fieldName, resolved, resolveError))
    {
        std::cerr << "ERROR: field " << fieldName << " " << resolveError
                  << std::endl;
        return 1;
    }

    const FieldRole fieldRole = resolved.role;
    const DerivedLookup derived = FindDerivedSpec(fieldRole);
    if (fieldRole != FieldRole::Count)
    {
        const auto roleIndex = static_cast<size_t>(fieldRole);
        if (m_seenFieldRoles.test(roleIndex))
        {
            std::cerr << "ERROR: duplicate field " << fieldName << std::endl;
            return 1;
        }
        m_seenFieldRoles.set(roleIndex);
    }

    const char *nodeType = pFieldNode->Attribute("type");
    if (!nodeType)
    {
        std::cerr << "ERROR: field " << fieldName << " missing type attribute"
                  << std::endl;
        return 1;
    }

    const DataType_t dataType = DataTypeFromString(nodeType);
    if (dataType == DataTypeUnknown)
    {
        std::cerr << "ERROR: field " << fieldName << " has unknown type "
                  << nodeType << std::endl;
        return 1;
    }

    const DataFormat_t dataFormat = GetFieldFormat(pFieldNode, dataType);
    if (dataFormat == DataFormatUnknown)
    {
        const char *nodeFormat = pFieldNode->Attribute("format");
        std::cerr << "ERROR: field " << fieldName << " has unknown format "
                  << (nodeFormat ? nodeFormat : "default") << std::endl;
        return 1;
    }

    const char *nodeValue = pFieldNode->Attribute("value");
    if (!nodeValue)
    {
        nodeValue = pFieldNode->GetText();
    }

    std::string strValue;
    bool autoDerived = false;

    if (!nodeValue)
    {
        const DerivedKind kind = (derived.spec != nullptr)
            ? derived.spec->kind
            : DerivedKind::None;
        switch (kind)
        {
        case DerivedKind::Length:
        case DerivedKind::UdpChecksum:
            strValue = "0";
            autoDerived = true;
            break;
        case DerivedKind::Ipv4HeaderChecksum:
            // Kept for compatibility with configs that provide value="0".
            strValue = "0";
            break;
        default:
            std::cerr << "ERROR: field " << fieldName
                      << " is missing a value attribute" << std::endl;
            return 1;
        }
    }
    else
    {
        strValue = std::string(nodeValue);
    }

    const int fieldLengthBits = GetFieldLength(pFieldNode);
    if (fieldLengthBits <= 0)
    {
        return 1;
    }

    const uint32_t lengthBits = static_cast<uint32_t>(fieldLengthBits);
    if ((m_packetLengthBits > kPacketCapacityBits) ||
        (lengthBits > (kPacketCapacityBits - m_packetLengthBits)))
    {
        std::cerr << "ERROR: field " << fieldName
                  << " does not fit in the packet buffer" << std::endl;
        return 1;
    }

    const uint32_t fieldStartBits = m_packetLengthBits;
    const uint32_t fieldStartBytes = fieldStartBits / 8;

    if ((derived.spec != nullptr) && (lengthBits != 16))
    {
        std::cerr << "ERROR: field " << fieldName
                  << " must be 16 bits wide" << std::endl;
        return 1;
    }

    for (size_t s = 0; s < kSectionCount; ++s)
    {
        if (kSections[s].anchorRole == fieldRole)
        {
            m_sections[s].anchorOffsetBits = fieldStartBits;
        }
    }

    if (fieldRole == FieldRole::Ipv4Ihl)
    {
        uint32_t ihl = 0;
        if (ParseUnsigned32(strValue, ihl) && (ihl <= 15))
        {
            m_ipv4Ihl = ihl;
        }
    }

    if ((derived.spec != nullptr) &&
        (autoDerived ||
            (derived.spec->kind == DerivedKind::Ipv4HeaderChecksum)))
    {
        m_sections[static_cast<size_t>(derived.section)]
            .derivedOffsetBits[derived.index] = fieldStartBits;
    }

    std::cout << "Field " << fieldName << " at offset " << fieldStartBits
              << " and length " << lengthBits << " bits" << std::endl;

    switch (dataType)
    {
    case DataTypeInteger:
    {
        if (lengthBits > 32)
        {
            std::cerr << "ERROR: field " << fieldName
                      << " is too wide for an integer" << std::endl;
            return 1;
        }

        int64_t value = 0;
        if (!ParseSigned64(strValue, value))
        {
            std::cerr << "ERROR: field " << fieldName
                      << " has an invalid integer value" << std::endl;
            return 1;
        }

        if (lengthBits < 32)
        {
            const int64_t minValue = -(int64_t(1) << (lengthBits - 1));
            const int64_t maxValue = (int64_t(1) << (lengthBits - 1)) - 1;
            if ((value < minValue) || (value > maxValue))
            {
                std::cerr << "ERROR: field " << fieldName
                          << " does not fit in " << lengthBits << " bits"
                          << std::endl;
                return 1;
            }
        }
        else if ((value < INT32_MIN) || (value > INT32_MAX))
        {
            std::cerr << "ERROR: field " << fieldName
                      << " does not fit in 32 bits" << std::endl;
            return 1;
        }

        const uint32_t mask = (lengthBits == 32)
            ? UINT32_MAX
            : ((uint32_t(1) << lengthBits) - 1);
        const uint32_t rawValue = static_cast<uint32_t>(value) & mask;
        const uint32_t leftAligned = rawValue << (32 - lengthBits);

        for (uint32_t srcBitPos = 0; srcBitPos < lengthBits; srcBitPos++)
        {
            if (leftAligned & (uint32_t(1) << (31 - srcBitPos)))
            {
                BitSet(m_packet, m_packetLengthBits);
            }
            else
            {
                BitClr(m_packet, m_packetLengthBits);
            }
            m_packetLengthBits++;
        }
    }
    break;

    case DataTypeUnsigned:
    {
        if (lengthBits > 32)
        {
            std::cerr << "ERROR: field " << fieldName
                      << " is too wide for an unsigned integer" << std::endl;
            return 1;
        }

        uint32_t value = 0;
        if (!ParseUnsigned32(strValue, value))
        {
            std::cerr << "ERROR: field " << fieldName
                      << " has an invalid unsigned value" << std::endl;
            return 1;
        }

        const uint32_t mask = (lengthBits == 32)
            ? UINT32_MAX
            : ((uint32_t(1) << lengthBits) - 1);
        if ((value & ~mask) != 0)
        {
            std::cerr << "ERROR: field " << fieldName
                      << " does not fit in " << lengthBits << " bits"
                      << std::endl;
            return 1;
        }

        const uint32_t leftAligned = value << (32 - lengthBits);
        for (uint32_t srcBitPos = 0; srcBitPos < lengthBits; srcBitPos++)
        {
            if (leftAligned & (uint32_t(1) << (31 - srcBitPos)))
            {
                BitSet(m_packet, m_packetLengthBits);
            }
            else
            {
                BitClr(m_packet, m_packetLengthBits);
            }
            m_packetLengthBits++;
        }
    }
    break;

    case DataTypeMacAddr:
    {
        if ((lengthBits != 48) || ((fieldStartBits % 8) != 0))
        {
            std::cerr << "ERROR: field " << fieldName
                      << " must be a byte-aligned 48-bit MAC address"
                      << std::endl;
            return 1;
        }

        MACAddress mac;
        if (mac.FromString(strValue.c_str()) != STATUS_OK)
        {
            std::cerr << "ERROR: field " << fieldName
                      << " has an invalid MAC address" << std::endl;
            return 1;
        }
        mac.ToByteArray(&m_packet[fieldStartBytes]);
        m_packetLengthBits += lengthBits;
    }
    break;

    case DataTypeIpv4Addr:
    {
        if ((lengthBits != 32) || ((fieldStartBits % 8) != 0))
        {
            std::cerr << "ERROR: field " << fieldName
                      << " must be a byte-aligned 32-bit IPv4 address"
                      << std::endl;
            return 1;
        }

        IPv4Address ipv4;
        if (ipv4.FromString(strValue.c_str()) != STATUS_OK)
        {
            std::cerr << "ERROR: field " << fieldName
                      << " has an invalid IPv4 address" << std::endl;
            return 1;
        }
        ipv4.ToByteArray(&m_packet[fieldStartBytes]);
        m_packetLengthBits += lengthBits;
    }
    break;

    case DataTypeIpv6Addr:
    {
        if ((lengthBits != 128) || ((fieldStartBits % 8) != 0))
        {
            std::cerr << "ERROR: field " << fieldName
                      << " must be a byte-aligned 128-bit IPv6 address"
                      << std::endl;
            return 1;
        }

        IPv6Address ipv6;
        if (ipv6.FromString(strValue.c_str()) != STATUS_OK)
        {
            std::cerr << "ERROR: field " << fieldName
                      << " has an invalid IPv6 address" << std::endl;
            return 1;
        }
        ipv6.ToByteArray(&m_packet[fieldStartBytes]);
        m_packetLengthBits += lengthBits;
    }
    break;

    case DataTypeByteArray:
    {
        if ((dataFormat != DataFormatHex) || ((lengthBits % 8) != 0) ||
            ((fieldStartBits % 8) != 0))
        {
            std::cerr << "ERROR: field " << fieldName
                      << " must be a byte-aligned hex byte array" << std::endl;
            return 1;
        }

        std::string hexValue = strValue;
        strRemoveHexPrefix(hexValue);
        strRemoveNonHex(hexValue);
        if (((hexValue.size() % 2) != 0) ||
            (hexValue.size() / 2 != (lengthBits / 8)))
        {
            std::cerr << "ERROR: field " << fieldName
                      << " value does not match its declared length"
                      << std::endl;
            return 1;
        }

        const uint32_t byteCount = lengthBits / 8;
        for (uint32_t i = 0; i < byteCount; i++)
        {
            uint8_t byteValue = 0;
            if (!ParseHexByte(hexValue, i * 2, byteValue))
            {
                std::cerr << "ERROR: field " << fieldName
                          << " has an invalid hex byte array" << std::endl;
                return 1;
            }
            m_packet[fieldStartBytes + i] = byteValue;
        }
        m_packetLengthBits += lengthBits;
    }
    break;

    default:
        std::cerr << "ERROR: field " << fieldName
                  << " uses an unsupported data type" << std::endl;
        return 1;
    }

    return 0;
}

int PktTransmitCfg::DeterminePacketLength(const XMLDocument *pDoc)
{
    const XMLElement *pTransmitNode = pDoc->FirstChildElement("transmit");
    if (pTransmitNode == nullptr)
    {
        std::cerr << "ERROR: transmit config has no <transmit> element"
                  << std::endl;
        return -1;
    }

    // tinyxml2 tolerates multiple top-level elements, so reject anything that
    // is not exactly one <transmit> root before building the packet.
    if (pDoc->FirstChildElement() != pTransmitNode)
    {
        std::cerr << "ERROR: the <transmit> element must be the only root "
                     "element"
                  << std::endl;
        return -1;
    }

    if (pTransmitNode->NextSiblingElement() != nullptr)
    {
        std::cerr << "ERROR: unexpected element after </transmit>" << std::endl;
        return -1;
    }

    uint64_t packetLengthBits = 0;
    const XMLElement *pFieldNode = pTransmitNode->FirstChildElement("field");
    while (pFieldNode)
    {
        const int bitsAdded = GetFieldLength(pFieldNode);
        if (bitsAdded <= 0)
        {
            return -1;
        }

        packetLengthBits += static_cast<uint64_t>(bitsAdded);
        if (packetLengthBits > kPacketCapacityBits)
        {
            std::cerr << "ERROR: packet is larger than "
                      << ETH_MAX_PKT_LEN_B << " bytes" << std::endl;
            return -1;
        }

        pFieldNode = pFieldNode->NextSiblingElement("field");
    }

    if ((packetLengthBits == 0) || ((packetLengthBits % 8) != 0))
    {
        std::cerr << "ERROR: total packet length must be a non-zero multiple "
                     "of 8 bits"
                  << std::endl;
        return -1;
    }

    return static_cast<int>(packetLengthBits / 8);
}

int PktTransmitCfg::FinalizeDerivedFields(void)
{
    static_assert(std::tuple_size_v<decltype(m_sections)> == kSectionCount);
    static_assert(std::tuple_size_v<decltype(m_sections[0].derivedOffsetBits)> ==
        kDerivedFieldCount);

    if ((m_packetLengthBits % 8) != 0)
    {
        std::cerr << "ERROR: packet is not byte aligned" << std::endl;
        return 1;
    }

    const uint32_t packetLengthBytes = m_packetLengthBits / 8;

    // Any section with a derived field requires its anchor field (for example,
    // "ipv4.version" for IPv4 length/checksum and "udp.src-port" for UDP).
    for (size_t s = 0; s < kSectionCount; ++s)
    {
        const SectionLayout &layout = m_sections[s];
        const bool hasDerived = std::any_of(layout.derivedOffsetBits.begin(),
            layout.derivedOffsetBits.end(),
            [](uint32_t offset) { return offset != kUnsetOffset; });
        if (hasDerived && (layout.anchorOffsetBits == kUnsetOffset))
        {
            std::cerr << "ERROR: " << RoleName(kSections[s].anchorRole)
                      << " field is required for automatic "
                      << kSections[s].name << " length or checksum computation"
                      << std::endl;
            return 1;
        }
    }

    for (size_t s = 0; s < kSectionCount; ++s)
    {
        const SectionSpec &section = kSections[s];
        const SectionLayout &layout = m_sections[s];
        const uint32_t anchorBits = layout.anchorOffsetBits;

        for (size_t d = 0; d < kDerivedFieldCount; ++d)
        {
            const uint32_t fieldBits = layout.derivedOffsetBits[d];
            if (fieldBits == kUnsetOffset)
            {
                continue;
            }

            const DerivedSpec &spec = section.derived[d];
            if ((anchorBits == kUnsetOffset) ||
                ((anchorBits % 8) != 0) || ((fieldBits % 8) != 0) ||
                (anchorBits / 8 >= packetLengthBytes))
            {
                std::cerr << "ERROR: cannot compute " << RoleName(spec.role)
                          << std::endl;
                return 1;
            }

            const uint32_t sectionStartBytes = anchorBits / 8;
            const uint32_t fieldStartBytes = fieldBits / 8;
            uint32_t spanBytes = 0;
            switch (spec.span)
            {
            case SpanKind::RestOfPacket:
                spanBytes = packetLengthBytes - sectionStartBytes;
                break;
            case SpanKind::IhlHeader:
                spanBytes = m_ipv4Ihl * 4;
                break;
            }

            if ((spanBytes < spec.minSpanBytes) ||
                ((spec.maxSpanBytes != 0) &&
                    (spanBytes > spec.maxSpanBytes)) ||
                (spanBytes > UINT16_MAX) ||
                (sectionStartBytes + spanBytes > packetLengthBytes) ||
                (fieldStartBytes < sectionStartBytes) ||
                (fieldStartBytes + 2 > sectionStartBytes + spanBytes))
            {
                std::cerr << "ERROR: invalid " << section.name
                          << " layout for " << RoleName(spec.role) << std::endl;
                return 1;
            }

            if (spec.kind == DerivedKind::Length)
            {
                WriteU16(m_packet, fieldStartBytes,
                    static_cast<uint16_t>(spanBytes));
                continue;
            }

            uint16_t partialChecksum = 0;
            if (spec.pseudoSection != SectionId::Count)
            {
                const uint32_t pseudoAnchorBits =
                    m_sections[static_cast<size_t>(spec.pseudoSection)]
                        .anchorOffsetBits;
                const SectionSpec &pseudoSection =
                    kSections[static_cast<size_t>(spec.pseudoSection)];
                if ((pseudoAnchorBits == kUnsetOffset) ||
                    ((pseudoAnchorBits % 8) != 0) ||
                    (pseudoAnchorBits / 8 + pseudoSection.dstAddrOffsetBytes + 4 >
                        packetLengthBytes))
                {
                    std::cerr << "ERROR: cannot build pseudo-header for "
                              << RoleName(spec.role) << std::endl;
                    return 1;
                }

                const uint32_t pseudoStartBytes = pseudoAnchorBits / 8;
                uint8_t pseudoHeader[12];
                memcpy(&pseudoHeader[0],
                    &m_packet[pseudoStartBytes + pseudoSection.srcAddrOffsetBytes],
                    4);
                memcpy(&pseudoHeader[4],
                    &m_packet[pseudoStartBytes + pseudoSection.dstAddrOffsetBytes],
                    4);
                pseudoHeader[8] = 0;
                pseudoHeader[9] = spec.pseudoProtocol;
                pseudoHeader[10] = static_cast<uint8_t>(spanBytes >> 8);
                pseudoHeader[11] = static_cast<uint8_t>(spanBytes & 0xFF);
                partialChecksum = checksum16(0, pseudoHeader,
                    sizeof(pseudoHeader));
            }

            m_packet[fieldStartBytes] = 0;
            m_packet[fieldStartBytes + 1] = 0;
            uint16_t checksum = checksum16(partialChecksum,
                &m_packet[sectionStartBytes], spanBytes);

            // A computed checksum of zero is transmitted as 0xFFFF for UDP.
            if ((spec.kind == DerivedKind::UdpChecksum) && (checksum == 0))
            {
                checksum = 0xFFFF;
            }
            WriteU16(m_packet, fieldStartBytes, checksum);
        }
    }

    return 0;
}

int PktTransmitCfg::BuildTransmitPacket(const XMLDocument *pDoc)
{
    const int totalPktLengthBytes = DeterminePacketLength(pDoc);
    if (totalPktLengthBytes <= 0)
    {
        return 1;
    }

    if (totalPktLengthBytes > ETH_MAX_PKT_LEN_B)
    {
        std::cerr << "ERROR: packet is larger than " << ETH_MAX_PKT_LEN_B
                  << " bytes" << std::endl;
        return 1;
    }

    const XMLElement *pTransmitNode = pDoc->FirstChildElement("transmit");
    const char *pName = pTransmitNode->Attribute("name");
    if ((pName == nullptr) || (pName[0] == '\0'))
    {
        std::cerr << "ERROR: transmit config missing name attribute"
                  << std::endl;
        return 1;
    }

    m_name = std::string(pName);

    uint32_t periodUS = 1000000;
    const char *period = pTransmitNode->Attribute("period");
    if (((period != nullptr) && !ParseUnsigned32(period, periodUS)) ||
        !SetPeriodUS(periodUS))
    {
        std::cerr << "ERROR: transmit config has an invalid period" << std::endl;
        return 1;
    }

    uint32_t threadCount = 1;
    const char *threads = pTransmitNode->Attribute("threads");
    if (((threads != nullptr) && !ParseUnsigned32(threads, threadCount)) ||
        !SetThreadCount(threadCount))
    {
        std::cerr << "ERROR: transmit config has an invalid thread count"
                  << std::endl;
        return 1;
    }

    uint64_t durationSeconds = 0;
    const char *duration = pTransmitNode->Attribute("duration");
    if (((duration != nullptr) &&
            !ParseUnsigned64(duration, durationSeconds)))
    {
        std::cerr << "ERROR: transmit config has an invalid duration"
                  << std::endl;
        return 1;
    }
    SetDurationSeconds(durationSeconds);

    uint64_t count = 0;
    const char *countAttr = pTransmitNode->Attribute("count");
    if (((countAttr != nullptr) && !ParseUnsigned64(countAttr, count)))
    {
        std::cerr << "ERROR: transmit config has an invalid count" << std::endl;
        return 1;
    }
    SetCount(count);

    std::cout << "Packet is expected to be " << totalPktLengthBytes
              << " bytes" << std::endl;

    m_packetLengthBitsExpected = static_cast<uint32_t>(totalPktLengthBytes) * 8;
    m_packetLengthBits = 0;
    m_sections.fill(SectionLayout {});
    m_ipv4Ihl = 5;
    m_seenFieldRoles.reset();
    memset(m_packet, 0, sizeof(m_packet));

    std::cout << "Parsing transmit config " << m_name << std::endl;

    const XMLElement *pFieldNode = pTransmitNode->FirstChildElement("field");
    while (pFieldNode)
    {
        if (AddFieldElementToBuffer(pFieldNode))
        {
            return 1;
        }

        pFieldNode = pFieldNode->NextSiblingElement("field");
    }

    if (m_packetLengthBits != m_packetLengthBitsExpected)
    {
        std::cerr << "ERROR: built packet length does not match the declared "
                     "packet length"
                  << std::endl;
        return 1;
    }

    return FinalizeDerivedFields();
}

int PktTransmitCfg::LoadFile(const std::string &filePath)
{
    XMLDocument doc;
    const XMLError xmlResult = doc.LoadFile(filePath.c_str());
    if (xmlResult != XML_SUCCESS)
    {
        std::cerr << "ERROR: failed to parse XML config " << filePath
                  << std::endl;
        doc.PrintError();
        return -1;
    }

    return BuildTransmitPacket(&doc);
}

const std::string & PktTransmitCfg::Name(void) const
{
    return m_name;
}

void PktTransmitCfg::Clear(void)
{
    m_name.clear();
    m_periodUS = 1000000;
    m_threadCount = 1;
    m_durationSeconds = 0;
    m_count = 0;
    m_packetLengthBits = 0;
    m_packetLengthBitsExpected = 0;
    m_sections.fill(SectionLayout {});
    m_ipv4Ihl = 5;
    m_seenFieldRoles.reset();
    memset(m_packet, 0, sizeof(m_packet));
}

uint32_t PktTransmitCfg::ThreadCount(void) const
{
    return m_threadCount;
}

uint32_t PktTransmitCfg::PeriodUS(void) const
{
    return m_periodUS;
}

uint64_t PktTransmitCfg::DurationSeconds(void) const
{
    return m_durationSeconds;
}

uint64_t PktTransmitCfg::Count(void) const
{
    return m_count;
}

bool PktTransmitCfg::SetThreadCount(uint32_t threadCount)
{
    if ((threadCount == 0) || (threadCount > kMaxThreads))
    {
        return false;
    }
    m_threadCount = threadCount;
    return true;
}

bool PktTransmitCfg::SetPeriodUS(uint32_t periodUS)
{
    if (periodUS == 0)
    {
        return false;
    }
    m_periodUS = periodUS;
    return true;
}

void PktTransmitCfg::SetDurationSeconds(uint64_t durationSeconds)
{
    m_durationSeconds = durationSeconds;
}

void PktTransmitCfg::SetCount(uint64_t count)
{
    m_count = count;
}

const uint8_t * PktTransmitCfg::Packet(void) const
{
    return m_packet;
}

uint32_t PktTransmitCfg::PacketLength(void) const
{
    return (m_packetLengthBits + 7) / 8;
}

std::ostream &operator<<(std::ostream &os, const PktTransmitCfg &txCfg)
{
    os << "Name:         " << txCfg.Name() << std::endl;
    os << "Period (us):  " << txCfg.PeriodUS() << std::endl;
    os << "Thread count: " << txCfg.ThreadCount() << std::endl;
    os << "Packet length (B): " << txCfg.PacketLength() << std::endl;
    os << "Packet:        " << std::endl;

    HexDump(txCfg.Packet(), txCfg.PacketLength(), os);

    os << std::endl;
    return os;
}
