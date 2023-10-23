/*
  Copyright 2023 David A. Verbree (david@verbree.org)
  
  Permission is hereby granted, free of charge, to any person obtaining a copy 
  of this software and associated documentation files (the "Software"), to deal 
  in the Software without restriction, including without limitation the rights 
  to use, copy, modify, merge, publish, distribute, sublicense, and/or sell 
  copies of the Software, and to permit persons to whom the Software is 
  furnished to do so, subject to the following conditions:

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

#include <iostream>
#include <thread>
#include "port.h"
#include <unistd.h>
#include "common.h"
#include "netdatalist.h"
#include "arpdata.h"
#include "pkt_parser.h"
#include "port_list.h"
#include "data.h"

#include "pages.h"

void CaptureThread(void)
{
    uint8_t pPacket[ETH_MAX_PKT_LEN_B];
    
    PktParser parser;
    PortList * pPortList = GetPortList();
    PktStats *pStats = GetTotalStats();
    NetDataList *pList = GetNetDataList();
    ARPData * pARPData = GetARPData();

    while(IsRunning())
    {
        bool gotPacket = false;
        
        for(auto it = pPortList->begin(); it != pPortList->end(); it++)
        {
            if((*it)->isActive)
            {
                uint32_t packetLen = (*it)->PortRecvRawPacket(pPacket);
                
                if(packetLen > 0 )
                {
                    gotPacket = true;
                    if(parser.Parse(pPacket, packetLen) == STATUS_OK)
                    {
                        pList->AddOrUpdate(parser);
                        pStats->AddToStats(packetLen);
                        pStats->UpdateBandwidth(3000);
                        if(parser.arpHdr.isValid)
                        {

                            pARPData->AddMessage(parser.arpHdr);
                        }
                    }
                }
            }
        }
        if(gotPacket == false)
        {
            usleep(6000);
        }
    }

    for(auto it = pPortList->begin(); it != pPortList->end(); it++)
    {
        if((*it)->isActive)
        {
            (*it)->PortClose();
        }
    }
            
}


int main(int argc, char *argv[])
{
    Pages pages;

    std::thread captureThread(CaptureThread);
    std::thread guiThread(&Pages::GuiThread, &pages);

    captureThread.join();
    guiThread.join();


    return 0;
}
