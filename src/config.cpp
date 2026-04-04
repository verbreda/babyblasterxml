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

#include "config.h"
#include "theme.h"
#include "tinyxml2.h"
#include <string>

using namespace tinyxml2;

ConfigData::ConfigData()
{
    m_selectedThemeIndex = 0;
}

Status_t ConfigData::LoadTablesFromXmlFile(const std::string &filePath)
{
    XMLDocument doc;
    if (doc.LoadFile(filePath.c_str()) == 0)
    {
        XMLElement *pTables = doc.FirstChildElement("tables");

        if (pTables != NULL)
        {
            for (XMLElement *pTable = pTables->FirstChildElement("table");
                pTable != NULL;
                pTable = pTable->NextSiblingElement("table"))
            {
                std::string tableName = std::string(pTable->Attribute("name"));

                TableConfig *pTableCfg = new TableConfig(tableName);
                Tables.push_back(pTableCfg);

                for (XMLElement *pColumn = pTable->FirstChildElement("column");
                    pColumn != NULL;
                    pColumn = pColumn->NextSiblingElement("column"))
                {
                    uint32_t fieldWidth = pColumn->UnsignedAttribute("width");

                    XMLElement *pField1 = pColumn->FirstChildElement("field");

                    const char *label1 = pField1->Attribute("label");
                    const char *label1Align = pField1->Attribute("label-align");
                    const char *data1 = pField1->Attribute("data");
                    const char *data1Align = pField1->Attribute("data-align");

                    TableFieldDef *pNewTableField = NULL;

                    const XMLElement *pField2 = pField1->NextSiblingElement("field");
                    if (!pField2)
                    {
                        pNewTableField = pTableCfg->AddField(fieldWidth,
                            label1,
                            StrToAlign(std::string(label1Align)),
                            data1,
                            StrToAlign(std::string(data1Align)));
                    }
                    else
                    {
                        const char *label2 = pField2->Attribute("label");
                        const char *label2Align =
                            pField2->Attribute("label-align");
                        const char *data2 = pField2->Attribute("data");
                        const char *data2Align =
                            pField2->Attribute("data-align");

                        pNewTableField = pTableCfg->AddField(fieldWidth,
                            label1,
                            StrToAlign(std::string(label1Align)),
                            data1,
                            StrToAlign(std::string(data1Align)),
                            label2,
                            StrToAlign(std::string(label2Align)),
                            data2,
                            StrToAlign(std::string(data2Align)));
                    }

                    if (pNewTableField != NULL)
                    {
                        const char *label1ColorFg =
                            pField1->Attribute("label-color-fg");
                        const char *label1ColorBg =
                            pField1->Attribute("label-color-bg");
                        const char *data1ColorFg =
                            pField1->Attribute("data-color-fg");
                        const char *data1ColorBg =
                            pField1->Attribute("data-color-bg");
                        const char *label2ColorFg =
                            pField2->Attribute("label-color-fg");
                        const char *label2ColorBg =
                            pField2->Attribute("label-color-bg");
                        const char *data2ColorFg =
                            pField2->Attribute("data-color-fg");
                        const char *data2ColorBg =
                            pField2->Attribute("data-color-bg");

                        if (label1ColorFg != NULL)
                        {
                            pNewTableField->header1.fgColor =
                                StringToColor(std::string(label1ColorFg));
                        }
                        if (label1ColorBg != NULL)
                        {
                            pNewTableField->header1.bgColor =
                                StringToColor(std::string(label1ColorBg));
                        }
                        if (data1ColorFg != NULL)
                        {
                            pNewTableField->recordRow1.fgColor =
                                StringToColor(std::string(data1ColorFg));
                        }
                        if (data1ColorBg != NULL)
                        {
                            pNewTableField->recordRow1.bgColor =
                                StringToColor(std::string(data1ColorBg));
                        }
                        if (label2ColorFg != NULL)
                        {
                            pNewTableField->header2.fgColor =
                                StringToColor(std::string(label2ColorFg));
                        }
                        if (label2ColorBg != NULL)
                        {
                            pNewTableField->header2.bgColor =
                                StringToColor(std::string(label2ColorBg));
                        }
                        if (data2ColorFg != NULL)
                        {
                            pNewTableField->recordRow2.fgColor =
                                StringToColor(std::string(data2ColorFg));
                        }
                        if (data2ColorBg != NULL)
                        {
                            pNewTableField->recordRow2.bgColor =
                                StringToColor(std::string(data2ColorBg));
                        }
                    }
                    else
                    {
                        return STATUS_ERROR;
                    }
                }
            }
        }
        return STATUS_OK;
    }
    return STATUS_ERROR;
}

Status_t ConfigData::LoadFromXmlFile(const std::string &filePath)
{
    XMLDocument doc;
    if (doc.LoadFile(filePath.c_str()) == 0)
    {

        // PacketDefs.clear();

        // XMLElement * pPktDefs = doc.FirstChildElement("packetDefs");

        // if(pPktDefs != NULL)
        // {
        //     for(XMLElement *pPktDef = pPktDefs->FirstChildElement(); pPktDef
        //     != NULL; pPktDef = pPktDef->NextSiblingElement())
        //     {
        //         PktDef pktDef;
        //         pktDef.name = std::string(pPktDef->Attribute("name"));
        //         pktDef.def.ethHdr.dstMac.FromString(pPktDef->Attribute("dstMAC"));
        //         pktDef.def.ethHdr.srcMac.FromString(pPktDef->Attribute("srcMAC"));
        //         pktDef.def.ethHdr.ethType =
        //         pPktDef->UnsignedAttribute("ethType");
        //         pktDef.def.ethHdr.isCTagged =
        //         pPktDef->BoolAttribute("isVlanTagged"); pktDef.def.ethHdr.vid
        //         = pPktDef->UnsignedAttribute("vid", 1); pktDef.def.ethHdr.pcp
        //         = pPktDef->UnsignedAttribute("pcp", 0);
        //         pktDef.def.ethHdr.isRTagged =
        //         pPktDef->BoolAttribute("isRTagged");
        //         pktDef.def.ipHdr.dstAddress.FromString(pPktDef->Attribute("dstIP"));
        //         pktDef.def.ipHdr.srcAddress.FromString(pPktDef->Attribute("srcIP"));
        //         pktDef.def.ipHdr.protocol =
        //         pPktDef->UnsignedAttribute("protocol");
        //         pktDef.def.udpHdr.dstPort =
        //         pPktDef->UnsignedAttribute("dstUdpPort");
        //         pktDef.def.udpHdr.srcPort =
        //         pPktDef->UnsignedAttribute("srcUdpPort"); pktDef.def.pktLenB
        //         = pPktDef->UnsignedAttribute("pktLenB", 0);
        //         pktDef.def.payloadLen =
        //         pPktDef->UnsignedAttribute("payloadLenB", 0);

        //         if((pktDef.def.pktLenB == 0) && (pktDef.def.payloadLen == 0))
        //         {
        //             pktDef.def.pktLenB = pktDef.def.GetPktMinLen();
        //             pktDef.def.payloadLen = pktDef.def.GetPayloadMinLen();
        //         }
        //         else if(pktDef.def.pktLenB == 0)
        //         {
        //             pktDef.def.PayloadLenToPktLen();
        //         }
        //         else
        //         {
        //             pktDef.def.PktLenToPayloadLen();
        //         }

        //         pktDef.periodUS = pPktDef->UnsignedAttribute("periodUS",
        //         1000000); pktDef.noThreads =
        //         pPktDef->UnsignedAttribute("noThreads", 1);

        //         PacketDefs.push_back(pktDef);
        //     }
        // }

        XMLElement *pThemes = doc.FirstChildElement("themes");

        if (pThemes != NULL)
        {
            for (XMLElement *pTheme = pThemes->FirstChildElement();
                pTheme != NULL;
                pTheme = pTheme->NextSiblingElement())
            {
                Theme theme;
                theme.name = std::string(pTheme->Attribute("name"));

                for (uint32_t i = 0; i < THEME_COLOR_COUNT; i++)
                {
                    ThemeColor c = (ThemeColor)i;
                    const char *colorString = ThemeColorEnumToString(c);
                    theme.colors[i] = pTheme->UnsignedAttribute(colorString);
                }

                m_themes.AddOrReplace(theme);
            }
        }

        const XMLElement *pAppearance = doc.FirstChildElement("appearance");
        if (pAppearance != NULL)
        {
            m_selectedThemeIndex = m_themes.NameToIndex(
                std::string(pAppearance->Attribute("selectedTheme")));
        }

        return STATUS_OK;
    }
    else
    {
        return STATUS_ERROR;
    }
}

Status_t ConfigData::SaveToXmlFile(const std::string &filePath)
{
    XMLDocument doc;

    // XMLElement *pPktDefs = doc.NewElement("packetDefs");
    // doc.InsertEndChild(pPktDefs);

    // for(auto it = PacketDefs.begin(); it != PacketDefs.end(); it++)
    // {
    //     XMLElement *pPktDef = pPktDefs->InsertNewChildElement("pktDef");
    //     pPktDef->SetAttribute("name", it->name.c_str());
    //     pPktDef->SetAttribute("dstMAC",
    //     it->def.ethHdr.dstMac.ToString().c_str());
    //     pPktDef->SetAttribute("srcMAC",
    //     it->def.ethHdr.srcMac.ToString().c_str());
    //     pPktDef->SetAttribute("ethType", it->def.ethHdr.ethType);
    //     pPktDef->SetAttribute("isVlanTagged", it->def.ethHdr.isCTagged);
    //     pPktDef->SetAttribute("vid", it->def.ethHdr.vid);
    //     pPktDef->SetAttribute("pcp", it->def.ethHdr.pcp);
    //     pPktDef->SetAttribute("isRTagged", it->def.ethHdr.isRTagged);

    //     pPktDef->SetAttribute("dstIP",
    //     it->def.ipHdr.dstAddress.ToString().c_str());
    //     pPktDef->SetAttribute("srcIP",
    //     it->def.ipHdr.srcAddress.ToString().c_str());
    //     pPktDef->SetAttribute("protocol", it->def.ipHdr.protocol);

    //     pPktDef->SetAttribute("dstUdpPort", it->def.udpHdr.dstPort);
    //     pPktDef->SetAttribute("srcUdpPort", it->def.udpHdr.srcPort);

    //     pPktDef->SetAttribute("pktLenB", it->def.pktLenB);
    //     pPktDef->SetAttribute("payloadLenB", it->def.payloadLen);
    //     pPktDef->SetAttribute("periodUS", it->periodUS);

    //     pPktDef->SetAttribute("noThreads", it->noThreads);

    //     pPktDefs->InsertEndChild(pPktDef);
    // }

    XMLElement *pThemes = doc.NewElement("themes");
    doc.InsertEndChild(pThemes);

    for (uint32_t t = 0; t < m_themes.GetCount(); t++)
    {
        XMLElement *pTheme = pThemes->InsertNewChildElement("theme");
        pTheme->SetAttribute("name", m_themes.GetByIndex(t).name.c_str());

        for (uint32_t i = 0; i < THEME_COLOR_COUNT; i++)
        {
            ThemeColor c = (ThemeColor)i;
            const char *colorString = ThemeColorEnumToString(c);
            pTheme->SetAttribute(colorString, m_themes.GetByIndex(t).colors[i]);
        }

        pThemes->InsertEndChild(pTheme);
    }

    XMLElement *pAppearance = doc.NewElement("appearance");
    doc.InsertEndChild(pAppearance);
    pAppearance->SetAttribute("selectedTheme", GetSelectedThemeName().c_str());

    if (doc.SaveFile(filePath.c_str()) == 0)
    {
        return STATUS_OK;
    }
    else
    {
        return STATUS_ERROR;
    }
}