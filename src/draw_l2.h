#ifndef DRAW_L2_H
#define DRAW_L2_H

#include "common.h"
#include "draw_common.h"
#include "netdatalist.h"


void DrawL2Headers(WINDOW * win, int startDataIndex);

void DrawL2Data(WINDOW *win, int startDataIndex, 
    NetDataList & list);

#endif