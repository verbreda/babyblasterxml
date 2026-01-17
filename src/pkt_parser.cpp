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

#include "pkt_parser.h"
#include "pkt_data.h"
#include <iostream>
using namespace std;

bool PktParser::BitIsSet(const uint8_t *pRawPkt, uint32_t bitPos)
{
    uint32_t byteOffset = bitPos / 8;
    uint32_t bitOffset  = bitPos % 8;
    uint8_t byteValue   = pRawPkt[byteOffset];
    uint8_t bitValue    = byteValue >> (7 - bitOffset);
    return ((0x1 & bitValue) == 0x1);
}

uint32_t PktParser::ExtractBitsAsU32(const uint8_t *pRawPkt,
    uint32_t startBitPos,
    uint32_t noBits)
{
    uint32_t bitPos = startBitPos;
    uint32_t result = 0;
    while (noBits)
    {
        result <<= 1;
        if (BitIsSet(pRawPkt, bitPos))
        {
            result |= 0x1;
        }

        bitPos++;
        noBits--;
    }
    return result;
}

int32_t PktParser::ExtractBitsAsS32(const uint8_t *pRawPkt,
    uint32_t startBitPos,
    uint32_t noBits)
{
    uint32_t bitPos = startBitPos;
    int32_t result  = 0;
    bool isNegative = BitIsSet(pRawPkt, bitPos);
    while (noBits)
    {
        result <<= 1;
        if (BitIsSet(pRawPkt, bitPos))
        {
            result |= 0x1;
        }

        bitPos++;
        noBits--;
    }

    if (isNegative)
    {
        // Sign extend
        uint32_t signExtensionMask = 0xFFFFFFFF
                                     << (32 - (bitPos - startBitPos));
        result |= signExtensionMask;
    }

    return result;
}

PktData * PktParser::ParsePkt(PktParserCfg *pParserCfg,
    uint32_t srcPortIdx,
    uint8_t *pPacket,
    uint32_t packetLen)
{
    PktData *pPktData = new PktData(pPacket, packetLen);

    pPktData->insert(
        pair<string, PktDataValue *>("src-port-idx",
            new PktDataValue(srcPortIdx)),
            true);

    const uint8_t *pRawPkt = pPktData->RawPkt();

    PktParserCfgNode *pNode = pParserCfg->Start();
    uint32_t totalBitOffset = 0;

    MACAddress macAddress;
    IPv4Address ipv4Address;
    IPv6Address ipv6Address;

    while (pNode != NULL)
    {
        uint32_t byteOffset      = totalBitOffset / 8;
        uint32_t bitInByteOffset = totalBitOffset % 8;

        // cout << "Parser at offset " << totalBitOffset << " bits -- node " <<
        // pNode->FullName() << endl;

        if (byteOffset >= packetLen)
        {
            cerr << "ParsePkt bit offset " << totalBitOffset
                 << " exceeded packet length " << packetLen << endl;
            return NULL;
        }

        if (PktParserCfgFormat *pFormat =
                dynamic_cast<PktParserCfgFormat *>(pNode))
        {
            // cout << "Parsing " << pFormat->Name() << " format" << endl;
            pNode = pFormat->Start();
        }
        else if (PktParserCfgField *pFieldPtr =
                     dynamic_cast<PktParserCfgField *>(pNode))
        {
            uint32_t lengthBits = 0;

            if (pFieldPtr->LengthString() != "")
            {
                PktDataValue *pVal = pPktData->at(pFieldPtr->LengthString());

                PktParserCfgField *pLengthFieldPtr =
                    dynamic_cast<PktParserCfgField *>(pFieldPtr->LengthNode());

                if (!pLengthFieldPtr)
                {
                    cerr << "ERROR: invalid length field node for field "
                         << pFieldPtr->FullName() << endl;
                    return NULL;
                }
                else if (pLengthFieldPtr->DataType() != DataTypeUnsigned)
                {
                    cerr << "ERROR: length node field "
                         << pLengthFieldPtr->FullName()
                         << " is not of type unsigned" << endl;
                    return NULL;
                }

                if (pFieldPtr->LengthString() == "ipv4.ihl")
                {
                    lengthBits = 8 * (pVal->valUnsigned - 5);
                }
                else if (pFieldPtr->LengthString() == "udp.length")
                {
                    lengthBits = 8 * (pVal->valUnsigned - 8);
                }
                else
                {
                    lengthBits = 8 * pVal->valUnsigned;
                }
            }
            else
            {
                lengthBits = pFieldPtr->LengthBits();
            }

            switch (pFieldPtr->DataType())
            {
            case DataTypeInteger:
            {
                if (lengthBits > 0)
                {
                    PktDataValue *pNewPktDataValue = new PktDataValue(
                        ExtractBitsAsS32(pRawPkt, totalBitOffset, lengthBits),
                        pFieldPtr->DataFormat());

                    pNewPktDataValue->SetColor(pFieldPtr->Color());

                    pPktData->insert(
                        pair<string, PktDataValue *>(pFieldPtr->FullName(),
                            pNewPktDataValue),
                        pFieldPtr->IsHashed());
                }
            }
            break;

            case DataTypeUnsigned:
            {
                if (lengthBits > 0)
                {
                    PktDataValue *pNewPktDataValue = new PktDataValue(
                        ExtractBitsAsU32(pRawPkt, totalBitOffset, lengthBits),
                        pFieldPtr->DataFormat());

                    pNewPktDataValue->SetColor(pFieldPtr->Color());

                    pPktData->insert(
                        pair<string, PktDataValue *>(pFieldPtr->FullName(),
                            pNewPktDataValue),
                        pFieldPtr->IsHashed());
                }
            }
            break;

            case DataTypeMacAddr:
            {
                if (bitInByteOffset != 0)
                {
                    cerr << "Cannot extract MAC address from non-byte-aligned "
                            "offset"
                         << endl;
                    return NULL;
                }
                else if (lengthBits != MAC_ADDR_LEN_BITS)
                {
                    cerr << "MAC address length bits must be "
                         << MAC_ADDR_LEN_BITS << endl;
                    return NULL;
                }
                macAddress.FromByteArray(&pRawPkt[byteOffset]);
                PktDataValue *pNewPktDataValue = new PktDataValue(macAddress);

                pNewPktDataValue->SetColor(pFieldPtr->Color());

                pPktData->insert(
                    pair<string, PktDataValue *>(pFieldPtr->FullName(),
                        pNewPktDataValue),
                    pFieldPtr->IsHashed());
            }
            break;

            case DataTypeIpv4Addr:
            {
                if (bitInByteOffset != 0)
                {
                    cerr << "Cannot extract IPv4 address from non-byte-aligned "
                            "offset"
                         << endl;
                    return NULL;
                }
                else if (lengthBits != IPV4_ADDR_LEN_BITS)
                {
                    cerr << "IPv4 address length bits must be "
                         << IPV4_ADDR_LEN_BITS << endl;
                    return NULL;
                }

                ipv4Address.FromByteArray(&pRawPkt[byteOffset]);
                PktDataValue *pNewPktDataValue = new PktDataValue(ipv4Address);

                pNewPktDataValue->SetColor(pFieldPtr->Color());
                
                pPktData->insert(
                    pair<string, PktDataValue *>(pFieldPtr->FullName(),
                        pNewPktDataValue),
                    pFieldPtr->IsHashed());
            }
            break;

            case DataTypeIpv6Addr:
            {
                if (bitInByteOffset != 0)
                {
                    cerr << "Cannot extract IPv6 address from non-byte-aligned "
                            "offset"
                         << endl;
                    return NULL;
                }
                else if (lengthBits != IPV6_ADDR_LEN_BITS)
                {
                    cerr << "IPv6 address length bits must be "
                         << IPV6_ADDR_LEN_BITS << endl;
                    return NULL;
                }

                PktDataValue *pNewPktDataValue = new PktDataValue(ipv6Address);

                pNewPktDataValue->SetColor(pFieldPtr->Color());

                ipv6Address.FromByteArray(&pRawPkt[byteOffset]);
                pPktData->insert(
                    pair<string, PktDataValue *>(pFieldPtr->FullName(),
                        pNewPktDataValue),
                    pFieldPtr->IsHashed());
            }
            break;

            case DataTypeByteArray:
            {
                if (bitInByteOffset != 0)
                {
                    cerr << "Cannot extract hex buffer from non-byte-aligned "
                            "offset"
                         << endl;
                    return NULL;
                }

                if (lengthBits == 0)
                {
                    uint32_t lengthBytes = packetLen - byteOffset;
                    lengthBits           = lengthBytes * 8;
                }

                PktDataValue *pNewPktDataValue =
                    new PktDataValue(&pRawPkt[byteOffset], lengthBits);

                pNewPktDataValue->SetColor(pFieldPtr->Color());

                pPktData->insert(
                    pair<string, PktDataValue *>(pFieldPtr->FullName(),
                        pNewPktDataValue),
                    pFieldPtr->IsHashed());
            }
            break;

            default:
                cerr << "Invalid node data type" << endl;
                return NULL;
                break;
            };

            totalBitOffset += lengthBits;
            pNode = pFieldPtr->Next();
        }
        else if (PktParserCfgDecision *pDecisionPtr =
                     dynamic_cast<PktParserCfgDecision *>(pNode))
        {
            if (pDecisionPtr->CompareFieldStr() != "")
            {
                PktDataValue *pVal =
                    pPktData->at(pDecisionPtr->CompareFieldStr());
                if (*pVal == pDecisionPtr->CompareValue())
                {
                    pNode = pDecisionPtr->TrueNext();
                }
                else
                {
                    pNode = pDecisionPtr->FalseNext();
                }
            }
            else
            {
                cerr << "Invalid compare field" << endl;
                return NULL;
            }
        }
    }

    return pPktData;
}