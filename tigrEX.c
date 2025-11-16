#include "tigrEX.h"
#include <stdlib.h>
#include <math.h>
#include <float.h>

typedef struct { float x; float y; } TigrPointF;

// utility function to sort three points by y
static void sortVertices(int *x1, int *y1, int *x2, int *y2, int *x3, int *y3) {
    int tX, tY;
    if (*y1 > *y2) {
        tX = *x1;
        tY = *y1;
        *x1 = *x2;
        *y1 = *y2;
        *x2 = tX;
        *y2 = tY;
    }
    if (*y1 > *y3) {
        tX = *x1;
        tY = *y1;
        *x1 = *x3;
        *y1 = *y3;
        *x3 = tX;
        *y3 = tY;
    }
    if (*y2 > *y3) {
        tX = *x2;
        tY = *y2;
        *x2 = *x3;
        *y2 = *y3;
        *x3 = tX;
        *y3 = tY;
    }
}

void tigrFillTriangle(Tigr *bmp, int x1, int y1, int x2, int y2, int x3, int y3, TPixel color) {
    sortVertices(&x1, &y1, &x2, &y2, &x3, &y3);

    if (y1 == y3) {
        return;
    }

    int total_height = y3 - y1;

    for (int i = 0; i < total_height; i++) {
        int y = y1 + i;
        int second_half = i > y2 - y1 || y2 == y1;
        int segment_height = second_half ? y3 - y2 : y2 - y1;

        if (segment_height == 0) {
            continue;
        }

        float alpha = (float)i / total_height;
        float beta = (float)(i - (second_half ? y2 - y1 : 0)) / segment_height;

        int A_x = x1 + (x3 - x1) * alpha;
        int B_x = second_half ? x2 + (x3 - x2) * beta : x1 + (x2 - x1) * beta;

        if (A_x > B_x) {
            int temp = A_x;
            A_x = B_x;
            B_x = temp;
        }

        tigrLine(bmp, A_x, y, B_x, y, color);
    }
}

void tigrThickLine(Tigr *bmp, int x0, int y0, int x1, int y1, int thickness, TPixel color) {
    int dx = abs(x1 - x0), sx = x0 < x1 ? 1 : -1;
    int dy = -abs(y1 - y0), sy = y0 < y1 ? 1 : -1;
    int err = dx + dy, e2;
    int r = thickness / 2;

    for (;;) {
        tigrFillCircle(bmp, x0, y0, r, color);
        if (x0 == x1 && y0 == y1) break;
        e2 = 2 * err;
        if (e2 >= dy) {
            err += dy;
            x0 += sx;
        }
        if (e2 <= dx) {
            err += dx;
            y0 += sy;
        }
    }
}

void tigrFillPolygon(Tigr *bmp, TigrPoint *points, int n, TPixel color) {
    if (n < 3) {
        return;
    }

    float minY = FLT_MAX, maxY = -FLT_MAX;
    for (int i = 0; i < n; i++) {
        if (points[i].y < minY) {
            minY = points[i].y;
        }
        if (points[i].y > maxY) {
            maxY = points[i].y;
        }
    }

    for (float y = minY; y < maxY; y++) {
        float intersections[n];
        int num_intersections = 0;

        for (int i = 0; i < n; i++) {
            TigrPoint p1 = points[i];
            TigrPoint p2 = points[(i + 1) % n];

            if (p1.y == p2.y) {
                continue;
            }

            if (y < fmin(p1.y, p2.y) || y >= fmax(p1.y, p2.y)) {
                continue;
            }

            float x = (y - p1.y) * (p2.x - p1.x) / (p2.y - p1.y) + p1.x;
            intersections[num_intersections++] = x;
        }

        for (int i = 0; i < num_intersections - 1; i++) {
            for (int j = 0; j < num_intersections - i - 1; j++) {
                if (intersections[j] > intersections[j + 1]) {
                    float temp = intersections[j];
                    intersections[j] = intersections[j + 1];
                    intersections[j + 1] = temp;
                }
            }
        }

        for (int i = 0; i < num_intersections; i += 2) {
            if (i + 1 < num_intersections) {
                tigrLine(bmp, (int)intersections[i], (int)y, (int)intersections[i + 1], (int)y, color);
            }
        }
    }
}

static float lerp(float a,float b, float t){
	return a + (b-a)*t;
}

void tigrPath(Tigr *bmp, TigrPoint *points, int n, TPixel color, int segments) {
    if (n < 3 || (n - 1) % 2 != 0) {
        return;
    }

    for (int i = 0; i < (n - 1) / 2; i++) {
        TigrPoint p0 = points[i*2];
        TigrPoint p1 = points[i*2+1];
        TigrPoint p2 = points[i*2+2];

        for(int j = 0; j<segments; j++){
            float t0 = (float)j/segments;
            float t1 = ((float)j+1)/segments;
            float x0 = lerp(lerp(p0.x,p1.x,t0),lerp(p1.x,p2.x,t0),t0);
            float y0 = lerp(lerp(p0.y,p1.y,t0),lerp(p1.y,p2.y,t0),t0);
            float x1 = lerp(lerp(p0.x,p1.x,t1),lerp(p1.x,p2.x,t1),t1);
            float y1 = lerp(lerp(p0.y,p1.y,t1),lerp(p1.y,p2.y,t1),t1);
            tigrLine(bmp, x0, y0, x1, y1, color);
        }
    }
}

void tigrFillPath(Tigr *bmp, TigrPoint *points, int n, TPixel color, int segments) {
    if (n < 3 || (n - 1) % 2 != 0) {
        return;
    }

    int num_curves = (n - 1) / 2;
    int num_path_points = num_curves * segments + 1;
    TigrPoint *path_points = malloc(num_path_points * sizeof(TigrPoint));
    if (!path_points) {
        return;
    }

    int point_index = 0;
    for (int i = 0; i < num_curves; i++) {
        TigrPoint p0 = points[i*2];
        TigrPoint p1 = points[i*2+1];
        TigrPoint p2 = points[i*2+2];

        for(int j = 0; j < segments; j++){
            float t = (float)j/segments;
            float x = lerp(lerp(p0.x,p1.x,t),lerp(p1.x,p2.x,t),t);
            float y = lerp(lerp(p0.y,p1.y,t),lerp(p1.y,p2.y,t),t);
            path_points[point_index].x = (int)x;
            path_points[point_index].y = (int)y;
            point_index++;
        }
    }
    TigrPoint last_p = points[n-1];
    path_points[point_index].x = last_p.x;
    path_points[point_index].y = last_p.y;
    point_index++;

    tigrFillPolygon(bmp, path_points, point_index, color);

    free(path_points);
}

void tigrThickPath(Tigr *bmp, TigrPoint *points, int n, TPixel color, int thickness, int segments) {
    if (n < 3 || (n - 1) % 2 != 0) {
        return;
    }

    for (int i = 0; i < (n - 1) / 2; i++) {
        TigrPoint p0 = points[i*2];
        TigrPoint p1 = points[i*2+1];
        TigrPoint p2 = points[i*2+2];

        float x_prev = p0.x;
        float y_prev = p0.y;

        for(int j = 1; j <= segments; j++){
            float t = (float)j/segments;
            float x = lerp(lerp(p0.x,p1.x,t),lerp(p1.x,p2.x,t),t);
            float y = lerp(lerp(p0.y,p1.y,t),lerp(p1.y,p2.y,t),t);
            
            tigrThickLine(bmp, x_prev, y_prev, x, y, thickness, color);

            x_prev = x;
            y_prev = y;
        }
    }
}

static void plot_pixel_aa(Tigr *bmp, int x, int y, float intensity, TPixel color) {
    if (x < 0 || y < 0 || x >= bmp->w || y >= bmp->h) {
        return;
    }
    TPixel *dest = &bmp->pix[y * bmp->w + x];
    
    unsigned int alpha = (unsigned int)(intensity * color.a);
    unsigned int blend_alpha = (alpha * 257) >> 8;

    dest->r = (unsigned char)(((color.r * blend_alpha) + (dest->r * (256 - blend_alpha))) >> 8);
    dest->g = (unsigned char)(((color.g * blend_alpha) + (dest->g * (256 - blend_alpha))) >> 8);
    dest->b = (unsigned char)(((color.b * blend_alpha) + (dest->b * (256 - blend_alpha))) >> 8);
    dest->a = (unsigned char)(((color.a * blend_alpha) + (dest->a * (256 - blend_alpha))) >> 8);
}

static float fpart(float x) {
    return x - floorf(x);
}

static float rfpart(float x) {
    return 1.0f - fpart(x);
}

static void draw_wu_line(Tigr *bmp, int x0, int y0, int x1, int y1, TPixel color) {
    bool steep = abs(y1 - y0) > abs(x1 - x0);

    if (steep) {
        int temp;
        temp = x0; x0 = y0; y0 = temp;
        temp = x1; x1 = y1; y1 = temp;
    }

    if (x0 > x1) {
        int temp;
        temp = x0; x0 = x1; x1 = temp;
        temp = y0; y0 = y1; y1 = temp;
    }

    float dx = x1 - x0;
    float dy = y1 - y0;
    float gradient = (dx == 0) ? 1.0f : dy / dx;

    float xend = x0;
    float yend = y0 + gradient * (xend - x0);
    float xgap = rfpart(x0 + 0.5f);
    int xpxl1 = (int)xend;
    int ypxl1 = (int)floorf(yend);

    if (steep) {
        plot_pixel_aa(bmp, ypxl1,     xpxl1, rfpart(yend) * xgap, color);
        plot_pixel_aa(bmp, ypxl1 + 1, xpxl1,  fpart(yend) * xgap, color);
    } else {
        plot_pixel_aa(bmp, xpxl1, ypxl1,    rfpart(yend) * xgap, color);
        plot_pixel_aa(bmp, xpxl1, ypxl1 + 1, fpart(yend) * xgap, color);
    }
    float intery = yend + gradient;

    xend = x1;
    yend = y1 + gradient * (xend - x1);
    xgap = fpart(x1 + 0.5f);
    int xpxl2 = (int)xend;
    int ypxl2 = (int)floorf(yend);

    if (steep) {
        plot_pixel_aa(bmp, ypxl2,     xpxl2, rfpart(yend) * xgap, color);
        plot_pixel_aa(bmp, ypxl2 + 1, xpxl2,  fpart(yend) * xgap, color);
    } else {
        plot_pixel_aa(bmp, xpxl2, ypxl2,    rfpart(yend) * xgap, color);
        plot_pixel_aa(bmp, xpxl2, ypxl2 + 1, fpart(yend) * xgap, color);
    }

    for (int x = xpxl1 + 1; x < xpxl2; x++) {
        if (steep) {
            plot_pixel_aa(bmp, floorf(intery),     x, rfpart(intery), color);
            plot_pixel_aa(bmp, floorf(intery) + 1, x,  fpart(intery), color);
        } else {
            plot_pixel_aa(bmp, x, floorf(intery),     rfpart(intery), color);
            plot_pixel_aa(bmp, x, floorf(intery) + 1,  fpart(intery), color);
        }
        intery += gradient;
    }
}

void tigrAAThickLine(Tigr *bmp, float x0, float y0, float x1, float y1, float thickness, TPixel color) {
    if (thickness <= 0.0f) {
        return;
    }

    if (thickness <= 1.0f) {
        draw_wu_line(bmp, roundf(x0), roundf(y0), roundf(x1), roundf(y1), color);
        return;
    }

    float half_width = (thickness - 1.0f) / 2.0f;
    if (half_width < 0) half_width = 0;

    float dx = x1 - x0;
    float dy = y1 - y0;
    float len_sq = dx * dx + dy * dy;

    int min_x = fmax(0, floorf(fmin(x0, x1) - thickness));
    int max_x = fmin(bmp->w - 1, ceilf(fmax(x0, x1) + thickness));
    int min_y = fmax(0, floorf(fmin(y0, y1) - thickness));
    int max_y = fmin(bmp->h - 1, ceilf(fmax(y0, y1) + thickness));

    for (int py = min_y; py <= max_y; py++) {
        for (int px = min_x; px <= max_x; px++) {
            float dist;
            if (len_sq == 0.0f) {
                dist = sqrtf((px - x0) * (px - x0) + (py - y0) * (py - y0));
            } else {
                float t = ((px - x0) * dx + (py - y0) * dy) / len_sq;
                if (t < 0.0f) {
                    dist = sqrtf((px - x0) * (px - x0) + (py - y0) * (py - y0));
                } else if (t > 1.0f) {
                    dist = sqrtf((px - x1) * (px - x1) + (py - y1) * (py - y1));
                } else {
                    float proj_x = x0 + t * dx;
                    float proj_y = y0 + t * dy;
                    dist = sqrtf((px - proj_x) * (px - proj_x) + (py - proj_y) * (py - proj_y));
                }
            }
            float coverage = 0.0f;
            if (dist <= half_width) {
                coverage = 1.0f;
            } else if (dist <= half_width + 1.0f) {
                coverage = (half_width + 1.0f) - dist;
            }

            if (coverage > 0.0f) {
                plot_pixel_aa(bmp, px, py, coverage, color);
            }
        }
    }
}

void tigrAAThickPath(Tigr *bmp, TigrPoint *points, int n, TPixel color, float thickness, int segments) {
    if (n < 3 || (n - 1) % 2 != 0) {
        return;
    }

    for (int i = 0; i < (n - 1) / 2; i++) {
        TigrPoint p0 = points[i*2];
        TigrPoint p1 = points[i*2+1];
        TigrPoint p2 = points[i*2+2];

        float x_prev = p0.x;
        float y_prev = p0.y;

        for(int j = 1; j <= segments; j++){
            float t = (float)j/segments;
            float x = lerp(lerp(p0.x,p1.x,t),lerp(p1.x,p2.x,t),t);
            float y = lerp(lerp(p0.y,p1.y,t),lerp(p1.y,p2.y,t),t);
            
            tigrAAThickLine(bmp, x_prev, y_prev, x, y, thickness, color);

            x_prev = x;
            y_prev = y;
        }
    }
}

static void tigrAAFillPolygon(Tigr *bmp, TigrPointF *points, int n, TPixel color) {
    if (n < 3) return;

    int ss = 2; //super sampling might need to change this

    float min_x = points[0].x, max_x = points[0].x;
    float min_y = points[0].y, max_y = points[0].y;
    for (int i = 1; i < n; i++) {
        min_x = fmin(min_x, points[i].x);
        max_x = fmax(max_x, points[i].x);
        min_y = fmin(min_y, points[i].y);
        max_y = fmax(max_y, points[i].y);
    }

    int bbox_x = fmax(0, floor(min_x));
    int bbox_y = fmax(0, floor(min_y));
    int bbox_w = fmin(bmp->w, ceil(max_x)) - bbox_x;
    int bbox_h = fmin(bmp->h, ceil(max_y)) - bbox_y;
    if (bbox_w <= 0 || bbox_h <= 0) return;

    Tigr* ss_bmp = tigrBitmap(bbox_w * ss, bbox_h * ss);
    if (!ss_bmp) return;
    tigrClear(ss_bmp, tigrRGBA(0,0,0,0));

    TigrPoint *ss_points = malloc(n * sizeof(TigrPoint));
    if (!ss_points) { tigrFree(ss_bmp); return; }
    for (int i = 0; i < n; i++) {
        ss_points[i].x = roundf((points[i].x - bbox_x) * ss);
        ss_points[i].y = roundf((points[i].y - bbox_y) * ss);
    }

    tigrFillPolygon(ss_bmp, ss_points, n, tigrRGB(255, 255, 255));

    for (int y = 0; y < bbox_h; y++) {
        for (int x = 0; x < bbox_w; x++) {
            int total_lum = 0;
            for (int sy = 0; sy < ss; sy++) {
                for (int sx = 0; sx < ss; sx++) {
                    TPixel p = tigrGet(ss_bmp, x * ss + sx, y * ss + sy);
                    total_lum += p.r;
                }
            }
            float coverage = (float)total_lum / (255.0f * ss * ss);
            if (coverage > 0) {
                plot_pixel_aa(bmp, bbox_x + x, bbox_y + y, coverage, color);
            }
        }
    }

    free(ss_points);
    tigrFree(ss_bmp);
}

void tigrAAFillPath(Tigr *bmp, TigrPoint *points, int n, TPixel color, int segments) {
    if (n < 3 || (n - 1) % 2 != 0) {
        return;
    }

    int num_curves = (n - 1) / 2;
    int num_path_points = num_curves * segments + 1;
    TigrPointF *path_points = malloc(num_path_points * sizeof(TigrPointF));
    if (!path_points) {
        return;
    }

    int point_index = 0;
    for (int i = 0; i < num_curves; i++) {
        TigrPoint p0 = points[i*2];
        TigrPoint p1 = points[i*2+1];
        TigrPoint p2 = points[i*2+2];

        for(int j = 0; j < segments; j++){
            float t = (float)j/segments;
            float x = lerp(lerp(p0.x,p1.x,t),lerp(p1.x,p2.x,t),t);
            float y = lerp(lerp(p0.y,p1.y,t),lerp(p1.y,p2.y,t),t);
            path_points[point_index].x = x;
            path_points[point_index].y = y;
            point_index++;
        }
    }
    TigrPoint last_p = points[n-1];
    path_points[point_index].x = last_p.x;
    path_points[point_index].y = last_p.y;
    point_index++;

    tigrAAFillPolygon(bmp, path_points, point_index, color);

    free(path_points);
}