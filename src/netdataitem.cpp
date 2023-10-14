#include "netdataitem.h"
#include <cstdlib>
#include <cstring>



void NetDataItem::SetParsedPkt(const PktParser & parsedPkt)
{
    m_mutex.lock();
    m_parsedPkt = parsedPkt;
    m_mutex.unlock();
}