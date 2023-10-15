#ifndef DRAW_STATS_H
#define DRAW_STATS_H

#include "common.h"
#include "draw_common.h"
#include "netdatalist.h"


void DrawStatsHeaders(WINDOW * win);

void DrawStatsData(WINDOW *win, PktStats & totalStats);

#endif