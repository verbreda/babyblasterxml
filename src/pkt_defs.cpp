/*
The MIT License (MIT)

Copyright (c) 2023 David Verbree

Permission is hereby granted, free of charge, to any person obtaining a copy of 
this software and associated documentation files (the "Software"), to deal in 
the Software without restriction, including without limitation the rights to 
use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies of
the Software, and to permit persons to whom the Software is furnished to do so, 
subject to the following conditions:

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


#include "pkt_defs.h"


#include "common.h"
#include <vector>
#include <string>
#include "pkt_parser.h"
#include "tinyxml2.h"
using namespace tinyxml2;

PktDefs::PktDefs()
{
    LoadFromXml();
}

PktDefs::~PktDefs()
{
    m_selectedIdx = 0;
}

uint32_t PktDefs::SelectedIdx() 
{ 
    return m_selectedIdx; 
}

Status_t PktDefs::LoadFromXml()
{
    XMLDocument doc;
    if(doc.LoadFile( "pktdefs.xml" ) == 0)
    {
        clear();
        XMLElement * pPktDefs = doc.FirstChildElement("packetDefs");
        for(XMLElement *pPktDef = pPktDefs->FirstChildElement(); pPktDef != NULL; pPktDef = pPktDef->NextSiblingElement())
        {
            PktDef pktDef;
            pktDef.name = pPktDef->Attribute("name");
            pktDef.def.ethHdr.dstMac.FromString(pPktDef->Attribute("dstMAC"));
            pktDef.def.ethHdr.srcMac.FromString(pPktDef->Attribute("srcMAC"));
            pktDef.def.ethHdr.ethType = pPktDef->UnsignedAttribute("ethType");
            pktDef.def.ethHdr.isTagged = pPktDef->BoolAttribute("isVlanTagged");
            pktDef.def.ethHdr.vid = pPktDef->UnsignedAttribute("vid");
            pktDef.def.ethHdr.pcp = pPktDef->UnsignedAttribute("pcp");
            pktDef.def.ipHdr.dstAddress.FromString(pPktDef->Attribute("dstIP"));
            pktDef.def.ipHdr.srcAddress.FromString(pPktDef->Attribute("srcIP"));
            pktDef.def.ipHdr.protocol = pPktDef->UnsignedAttribute("protocol");
            pktDef.def.udpHdr.dstPort = pPktDef->UnsignedAttribute("dstUdpPort");
            pktDef.def.udpHdr.srcPort = pPktDef->UnsignedAttribute("srcUdpPort");

            pktDef.def.pktLenB = pPktDef->UnsignedAttribute("pktLenB");
            pktDef.periodUS = pPktDef->UnsignedAttribute("periodUS");

            push_back(pktDef);
        }

        return STATUS_OK;
    }
    else
    {
        return STATUS_ERROR;
    }
}

Status_t PktDefs::SaveToXml()
{
    char tmpStr[32];

    XMLDocument doc;
    
    XMLElement *pPktDefs = doc.NewElement("packetDefs");
    doc.InsertFirstChild(pPktDefs);
    
    for(auto it = begin(); it != end(); it++)
    {
        XMLElement *pPktDef = pPktDefs->InsertNewChildElement("pktDef");
        pPktDef->SetAttribute("name", it->name.c_str());
        it->def.ethHdr.dstMac.ToString(tmpStr);
        pPktDef->SetAttribute("dstMAC", tmpStr);
        it->def.ethHdr.srcMac.ToString(tmpStr);
        pPktDef->SetAttribute("srcMAC", tmpStr);
        pPktDef->SetAttribute("ethType", it->def.ethHdr.ethType);
        pPktDef->SetAttribute("isVlanTagged", it->def.ethHdr.isTagged);
        pPktDef->SetAttribute("vid", it->def.ethHdr.vid);
        pPktDef->SetAttribute("pcp", it->def.ethHdr.pcp);

        it->def.ipHdr.dstAddress.ToString(tmpStr);
        pPktDef->SetAttribute("dstIP", tmpStr);
        it->def.ipHdr.srcAddress.ToString(tmpStr);
        pPktDef->SetAttribute("srcIP", tmpStr);
        pPktDef->SetAttribute("protocol", it->def.ipHdr.protocol);

        pPktDef->SetAttribute("dstUdpPort", it->def.udpHdr.dstPort);
        pPktDef->SetAttribute("srcUdpPort", it->def.udpHdr.srcPort);

        pPktDef->SetAttribute("pktLenB", it->def.pktLenB);
        pPktDef->SetAttribute("periodUS", it->periodUS);

        pPktDefs->InsertEndChild(pPktDef);
    }
    
    
    if(doc.SaveFile( "pktdefs.xml" ) == 0)
    {
        return STATUS_OK;
    }
    else
    {
        return STATUS_ERROR;
    }
}
