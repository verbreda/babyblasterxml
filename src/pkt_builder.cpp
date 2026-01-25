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

void PktBuilder::BuildPacket(PktParserCfg *pParser, PktData *pData)
{
    m_pktLength = 0;

    PktParserCfgNode *pNode = pParser->Start();

    while (pNode != NULL)
    {
        if (PktParserCfgFormat *pFormat =
                dynamic_cast<PktParserCfgFormat *>(pNode))
        {
            cout << "Building " << pFormat->Name() << " format" << endl;
            pNode = pFormat->Start();
        }
        else if (PktParserCfgField *pFieldPtr =
                     dynamic_cast<PktParserCfgField *>(pNode))
        {
            PktDataValue *pValue = pData->at(pFieldPtr->FullName());
            if(pValue)
            {
                //Copy pValue to pkt buffer
                //TODO need to handle bits
                //pValue->ToBuffer(m_pktBuffer, m_pktLengthBits);
            }
            else
            {
                //TODO Copy default value from pFieldPtr to buffer
                
            }
            //m_pktLength += pValue->lengthBits;
        }
        else if (PktParserCfgDecision *pDecisionPtr =
                     dynamic_cast<PktParserCfgDecision *>(pNode))
        {
            //check if either true or false node have data defined to determine
            //which path to take.
            
        }
    }
}

PktBuilder::PktBuilder()
{
    m_pktLength = 0;
}

std::ostream& operator<<(std::ostream& os, const PktBuilder& pktBuilder)
{
    os << "Packet length: " << pktBuilder.m_pktLength << std::endl;
    os << "Packet data: " << pktBuilder.m_pktLength << std::endl;
    for(uint32_t i = 0; i < pktBuilder.m_pktLength; i++)
    {
        os << std::hex << pktBuilder.m_pktBuffer[i] << " ";

        if(((i+1) % 16)==0)
        {
            os << std::endl;
        }
    }

    os << std::endl;

    return os;
}