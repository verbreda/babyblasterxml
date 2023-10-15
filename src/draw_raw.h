#ifndef DRAW_RAW_H
#define DRAW_RAW_H

#include "common.h"
#include "draw_common.h"
#include "netdatalist.h"


void DrawRawHeaders(WINDOW * win, int startDataIndex);

void DrawRawData(WINDOW *win, int startDataIndex, 
    NetDataList & list);

#endif