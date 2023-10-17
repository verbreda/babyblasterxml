#ifndef DRAW_ARP_H
#define DRAW_ARP_H

#include "common.h"
#include "draw_common.h"
#include "netdatalist.h"
#include "arpdata.h"


void DrawARPHeaders(WINDOW * win, int startDataIdx);

void DrawARPData(WINDOW *win, int startDataIdx, ARPData & arpData);

#endif