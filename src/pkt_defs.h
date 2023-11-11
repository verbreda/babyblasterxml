#ifndef PKT_DEFS_H
#define PKT_DEFS_H

#include "common.h"
#include <vector>
#include <string>
#include "pkt_parser.h"
#include "tinyxml2.h"
using namespace tinyxml2;

#define DEFAULT_SRC_MAC "0a:0b:0c:0d:0e:02"
#define DEFAULT_DST_MAC "0a:0b:0c:0d:0e:01"
#define DEFAULT_PAYLOAD_LEN 108


struct PktDef
{
    std::string name;
    PktParser def;
    uint32_t periodUS;

    PktDef()
    {
        name = "";
        
        def.Clear();
        def.ethHdr.dstMac.FromString(DEFAULT_DST_MAC);
        def.ethHdr.srcMac.FromString(DEFAULT_SRC_MAC);
        def.ethHdr.ethType = ETH_TYPE_IPV4;
        def.ethHdr.vid = 1;
        def.ethHdr.pcp = 7;
        def.ethHdr.isTagged = true;
        def.ethHdr.isValid = true;
        def.ipHdr.srcAddress.FromString("192.168.1.1");
        def.ipHdr.dstAddress.FromString("239.0.0.1");
        def.ipHdr.isValid = true;
        def.udpHdr.srcPort = 1234;
        def.udpHdr.dstPort = 1234;
        def.udpHdr.isValid = true;
        def.pktLenB = 128;
        def.payloadLen = DEFAULT_PAYLOAD_LEN;

        periodUS = 1000000;
    }
};

class PktDefs : public std::vector<PktDef>
{
    public:
    PktDefs(){}
    ~PktDefs()
    {
    }

    Status_t LoadFromXml()
    {
        XMLDocument doc;
        if(doc.LoadFile( "pktdefs.xml" ) == 0)
        {
            return STATUS_OK;
        }
        else
        {
            return STATUS_ERROR;
        }
    }

    Status_t SaveToXml()
    {
        char tmpStr[32];

        XMLDocument doc;
        XMLElement *pRoot = doc.NewElement("Root");
        doc.InsertFirstChild(pRoot);

        XMLElement *pPktDefs = doc.NewElement("packetDefs");
        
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
            pPktDef->SetAttribute("srcIP", it->def.ipHdr.protocol);

            pPktDef->SetAttribute("dstUdpPort", it->def.udpHdr.dstPort);
            pPktDef->SetAttribute("srcUdpPort", it->def.udpHdr.srcPort);

            pPktDef->SetAttribute("pktLenB", it->def.pktLenB);
        }
        
        pRoot->InsertEndChild(pPktDefs);
        
        if(doc.SaveFile( "pktdefs.xml" ) == 0)
        {
            return STATUS_OK;
        }
        else
        {
            return STATUS_ERROR;
        }
    }
};

#endif