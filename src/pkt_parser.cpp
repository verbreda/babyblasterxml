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

PktData *PktParser::ParsePkt(PktParserCfg *pParserCfg,
    uint32_t srcPortIdx,
    uint8_t *pPacket,
    uint32_t packetLen)
{
    PktData *pPktData = new PktData(srcPortIdx, pPacket, packetLen);

    const PktParserCfgNode *pNode = pParserCfg->Start();
    uint32_t totalBitOffset = 0;

    MACAddress macAddress;
    IPv4Address ipv4Address;
    IPv6Address ipv6Address;

    while (pNode != NULL)
    {
        uint32_t byteOffset = (totalBitOffset + 7) / 8;

        if (byteOffset > packetLen)
        {
            std::cerr << "ParsePkt bit offset " << totalBitOffset
                      << " exceeded packet length " << packetLen << std::endl;
            return NULL;
        }

        if (const PktParserCfgFormat *pFormat =
                dynamic_cast<const PktParserCfgFormat *>(pNode))
        {
            // cout << "Parsing " << pFormat->Name() << " format" << endl;
            pNode = pFormat->Start();
        }
        else if (const PktParserCfgField *pFieldPtr =
                     dynamic_cast<const PktParserCfgField *>(pNode))
        {
            uint32_t lengthBits = 0;

            if (pFieldPtr->LengthString() != "")
            {
                if (pPktData->count(pFieldPtr->LengthString()) == 0)
                {
                    std::cerr
                        << "ERROR: length field " << pFieldPtr->LengthString()
                        << " not found for field " << pFieldPtr->FullName()
                        << std::endl;
                    return NULL;
                }

                if (pFieldPtr->LengthNode()->NodeType() !=
                    PktParserCfgNodeTypeField)
                {
                    std::cerr << "ERROR: length node "
                              << pFieldPtr->LengthString()
                              << " is not a field node for field "
                              << pFieldPtr->FullName() << std::endl;
                    return NULL;
                }

                PktParserCfgField *pLengthFieldPtr =
                    dynamic_cast<PktParserCfgField *>(pFieldPtr->LengthNode());

                if (pLengthFieldPtr->DataType() != DataTypeUnsigned)
                {
                    std::cerr << "ERROR: length node field "
                              << pFieldPtr->LengthString()
                              << " is not of type unsigned for field "
                              << pFieldPtr->FullName() << std::endl;
                    return NULL;
                }

                PktDataValue val = pPktData->at(pFieldPtr->LengthString());
                uint32_t valUnsigned = val.ToU32();

                if (pFieldPtr->LengthString() == "ipv4.ihl")
                {

                    lengthBits = 8 * (valUnsigned - 5);
                }
                else if (pFieldPtr->LengthString() == "udp.length")
                {
                    lengthBits = 8 * (valUnsigned - 8);
                }
                else
                {
                    lengthBits = 8 * valUnsigned;
                }
            }
            else
            {
                lengthBits = pFieldPtr->BitCount();
            }

            PktDataValue pktData(pFieldPtr,
                pPktData->RawPkt(),
                totalBitOffset,
                lengthBits);

            pPktData->insert(pktData);

            totalBitOffset += lengthBits;
            pNode = pFieldPtr->Next();
        }
        else if (const PktParserCfgDecision *pDecisionPtr =
                     dynamic_cast<const PktParserCfgDecision *>(pNode))
        {
            if (pDecisionPtr->CompareFieldStr() != "")
            {
                if (pPktData->count(pDecisionPtr->CompareFieldStr()) == 0)
                {
                    std::cerr << "ERROR: decision compare data "
                              << pDecisionPtr->CompareFieldStr() << " not found"
                              << std::endl;
                    return NULL;
                }

                PktDataValue val =
                    pPktData->at(pDecisionPtr->CompareFieldStr());
                if (val == pDecisionPtr->CompareValue())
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
                std::cerr << "Invalid compare field" << std::endl;
                return NULL;
            }
        }
    }

    return pPktData;
}