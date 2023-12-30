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

#include "streamitem.h"
#include <cstdlib>
#include <cstring>



void StreamItem::SetParsedPkt(const PktParser & parsedPkt)
{
    m_mutex.lock();
    m_parsedPkt = parsedPkt;
    m_mutex.unlock();
}

int StreamItem::Compare(StreamSort sortType, StreamItem &other)
{
    int retval = 0;
    uint16_t thisport = 0xffff;
    uint16_t otherport = 0xffff;

    switch(sortType)
    {
        case SORT_BANDWIDTH:
        if(WireBandwidth() > other.WireBandwidth())
        {
            retval = -1;
        }
        else if(WireBandwidth() < other.WireBandwidth())
        {
            retval = 1;
        }
        break;

        case SORT_DST_IP:
        if((m_parsedPkt.ipHdr.isValid) && 
            (!other.m_parsedPkt.ipHdr.isValid))
        {
            retval = -1;
        }
        else if((!m_parsedPkt.ipHdr.isValid) && 
            (other.m_parsedPkt.ipHdr.isValid))
        {
            retval = 1;
        }
        else if((m_parsedPkt.ipHdr.isValid) && 
            (other.m_parsedPkt.ipHdr.isValid) && 
            (m_parsedPkt.ipHdr.dstAddress < other.m_parsedPkt.ipHdr.dstAddress))
        {
            retval = -1;
        }
        else if((m_parsedPkt.ipHdr.isValid) && 
            (other.m_parsedPkt.ipHdr.isValid) && 
            (m_parsedPkt.ipHdr.dstAddress > other.m_parsedPkt.ipHdr.dstAddress))
        {
            retval = 1;
        }
        break;

        case SORT_DST_MAC:
        if(m_parsedPkt.ethHdr.dstMac < other.m_parsedPkt.ethHdr.dstMac)
        {
            retval = -1;
        }
        else if(m_parsedPkt.ethHdr.dstMac > other.m_parsedPkt.ethHdr.dstMac)
        {
            retval = 1;
        }
        break;

        case SORT_DST_PORT:
        
        if(m_parsedPkt.udpHdr.isValid)
        {
            thisport = m_parsedPkt.udpHdr.dstPort;
        }
        else if(m_parsedPkt.tcpHdr.isValid)
        {
            thisport = m_parsedPkt.tcpHdr.dstPort;
        }
        
        if(other.m_parsedPkt.udpHdr.isValid)
        {
            otherport = other.m_parsedPkt.udpHdr.dstPort;
        }
        else if(other.m_parsedPkt.tcpHdr.isValid)
        {
            otherport = other.m_parsedPkt.tcpHdr.dstPort;
        }

        if((thisport != 0xffff) && (otherport == 0xffff))
        {
            retval = -1;
        }
        else if((thisport == 0xffff) && (otherport != 0xffff))
        {
            retval = 1;
        }
        else if((thisport != 0xffff) && (otherport != 0xffff))
        {
            if(thisport < otherport)
            {
                retval = -1;
            }
            else if(thisport > otherport)
            {
                retval = 1;
            }
        }

        break;

        default:
        break;
    };

    return retval;
}