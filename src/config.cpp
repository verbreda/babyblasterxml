#include "config.h"
#include "tinyxml2.h"
#include "pkt_defs.h"

using namespace tinyxml2;

Status_t ConfigData::LoadFromXmlFile(std::string filePath)
{
    XMLDocument doc;
    if(doc.LoadFile(filePath.c_str()) == 0)
    {
        PacketDefs.clear();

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

            PacketDefs.push_back(pktDef);
        }

        return STATUS_OK;
    }
    else
    {
        return STATUS_ERROR;
    }
}

Status_t ConfigData::SaveToXmlFile(std::string filePath)
{
    char tmpStr[32];

    XMLDocument doc;
    
    XMLElement *pPktDefs = doc.NewElement("packetDefs");
    doc.InsertFirstChild(pPktDefs);
    
    for(auto it = PacketDefs.begin(); it != PacketDefs.end(); it++)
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
    
    
    if(doc.SaveFile(filePath.c_str()) == 0)
    {
        return STATUS_OK;
    }
    else
    {
        return STATUS_ERROR;
    }
}