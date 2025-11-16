#ifndef TIGREX_H
#define TIGREX_H

#include "tigr.h"

void tigrThickLine(Tigr *bmp, int x0, int y0, int x1, int y1, int thickness, TPixel color);
void tigrFillTriangle(Tigr *bmp, int x1, int y1, int x2, int y2, int x3, int y3, TPixel color);
void tigrFillPolygon(Tigr *bmp, TigrPoint *points, int n, TPixel color);
void tigrPath(Tigr *bmp, TigrPoint *points, int n, TPixel color, int segments);
void tigrFillPath(Tigr *bmp, TigrPoint *points, int n, TPixel color, int segments);
void tigrThickPath(Tigr *bmp, TigrPoint *points, int n, TPixel color, int thickness, int segments);
void tigrAAThickLine(Tigr *bmp, float x0, float y0, float x1, float y1, float thickness, TPixel color);
void tigrAAThickPath(Tigr *bmp, TigrPoint *points, int n, TPixel color, float thickness, int segments);
void tigrAAFillPath(Tigr *bmp, TigrPoint *points, int n, TPixel color, int segments);


#endif
