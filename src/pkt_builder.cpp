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
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 ******************************************************************************/

 #include "pkt_builder.h"
 #include "pkt_parser.h"
 #include "pkt_data.h"
 #include <iomanip>

static bool HasDataForNode(PktData *pData, PktParserCfgNode *pNode)
{
    while (pNode != NULL)
    {
        if (PktParserCfgFormat *pFormat =
                dynamic_cast<PktParserCfgFormat *>(pNode))
        {
            pNode = pFormat->Start();
        }
        else if (PktParserCfgField *pFieldPtr =
                     dynamic_cast<PktParserCfgField *>(pNode))
        {
            PktDataValue value;
            if(STATUS_OK == pData->GetDataByKey(pFieldPtr->FullName(), value))
            {
                return value.IsValid();
            }
            else
            {
                value = pFieldPtr->DefaultValue();
                if(!value.IsValid())
                {
                    return false;
                }
            }

            pNode = pFieldPtr->Next();
        }
        else if (PktParserCfgDecision *pDecisionPtr =
                     dynamic_cast<PktParserCfgDecision *>(pNode))
        {
            // for a decision node, if either branch has data return true
            if (HasDataForNode(pData, pDecisionPtr->TrueNext()))
            {
                return true;
            }
            if (HasDataForNode(pData, pDecisionPtr->FalseNext()))
            {
                return true;
            }
            return false;
        }
        else
        {
            return false;
        }
    }

    return false;
}


void AutoFill(PktParserCfg *pParser, PktData *pData)
{
    PktDataValue udpLengthVal;
    PktDataValue udpPayloadVal;
    if((STATUS_OK != pData->GetDataByKey("udp.length", udpLengthVal)) &&
    (STATUS_OK == pData->GetDataByKey("udp.payload", udpPayloadVal)))
    {
        PktParserCfgField *pField = pParser->FindFieldByName("udp.length");
        if(pField == NULL)
        {
            std::cerr << "ERROR: could not find udp.length field in parser cfg" << std::endl;
            return;
        }

        uint32_t udpPayloadSizeB = udpPayloadVal.BitCount()/8;
        PktDataValue udpLengthVal(udpPayloadSizeB+8, pField->LengthBits(),
            pField->DataType(), pField->DataFormat());
        pData->insert(KeyValuePair("udp.length", udpLengthVal), false);
    }

    PktDataValue ipTotalLengthVal;
    if((STATUS_OK != pData->GetDataByKey("ipv4.total-length", ipTotalLengthVal)) &&
    (STATUS_OK == pData->GetDataByKey("udp.length", udpLengthVal)))
    {
        PktParserCfgField *pField = pParser->FindFieldByName("ipv4.total-length");
        if(pField == NULL)
        {
            std::cerr << "ERROR: could not find ipv4.total-length field in parser cfg" << std::endl;
            return;
        }

        PktParserCfgField *pIhlField = pParser->FindFieldByName("ipv4.ihl");
        if(pIhlField == NULL)
        {
            std::cerr << "ERROR: could not find ipv4.ihl field in parser cfg" << std::endl;
            return;
        }


        PktDataValue ipIhlVal;
        if(STATUS_OK != pData->GetDataByKey("ipv4.ihl", ipIhlVal))
        {
            ipIhlVal = pIhlField->DefaultValue();
        }

        uint32_t ipHeaderLengthB = ipIhlVal.ToU32() * 4;
        uint32_t udpLengthB = udpLengthVal.ToU32();
        uint32_t ipTotalLengthB = ipHeaderLengthB + udpLengthB;
        PktDataValue ipTotalLengthVal(ipTotalLengthB, pField->LengthBits(),
            pField->DataType(), pField->DataFormat());
        pData->insert(KeyValuePair("ipv4.total-length", ipTotalLengthVal), false);

    }

}

void PktBuilder::BuildPacket(PktParserCfg *pParser, PktData *pData)
{
    m_pktLengthBits = 0;

    AutoFill(pParser, pData);

    PktParserCfgNode *pNode = pParser->Start();

    while (pNode != NULL)
    {
        if (PktParserCfgFormat *pFormat =
                dynamic_cast<PktParserCfgFormat *>(pNode))
        {
            std::cout << "Building " << pFormat->Name() << " format" << std::endl;
            pNode = pFormat->Start();
        }
        else if (PktParserCfgField *pFieldPtr =
                     dynamic_cast<PktParserCfgField *>(pNode))
        {
            PktDataValue value;

            if(STATUS_OK != pData->GetDataByKey(pFieldPtr->FullName(), value))
            {
                value = pFieldPtr->DefaultValue();
            }

            if(value.IsValid())
            {
                m_pktLengthBits = value.ToByteArray(m_pktBuffer, m_pktLengthBits);
            }
            else
            {
                std::cerr << "WARNING: no value for field " << pFieldPtr->FullName() <<
                " and no default value defined" << std::endl;

            }
            pNode = pFieldPtr->Next();
        }
        else if (PktParserCfgDecision *pDecisionPtr =
                     dynamic_cast<PktParserCfgDecision *>(pNode))
        {
            if (pDecisionPtr->CompareFieldStr() != "")
            {
                PktDataValue val;
                pData->GetDataByKey(pDecisionPtr->CompareFieldStr(), val);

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
                return;
            }

        }
    }
}

PktBuilder::PktBuilder()
{
    m_pktLengthBits = 0;
}

std::ostream& operator<<(std::ostream& os, const PktBuilder& pktBuilder)
{
    os << "Packet length: " << pktBuilder.m_pktLengthBits << std::endl;
    os << "Packet data: " <<  std::endl;

    HexDump(pktBuilder.m_pktBuffer,
        (pktBuilder.m_pktLengthBits + 7) / 8, os);

    return os;
}