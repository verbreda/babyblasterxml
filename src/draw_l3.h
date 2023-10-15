#ifndef DRAW_L3_H
#define DRAW_L3_H

#include "common.h"
#include "draw_common.h"
#include "netdatalist.h"


void DrawL3Headers(WINDOW * win, int startDataIndex);

void DrawL3Data(WINDOW *win, int startDataIndex, 
    NetDataList & list);

#endif