#include "tigr.h"
#include "tigrEX.h"
#include <math.h>

extern const unsigned char tigr_font[];
extern int tigr_font_size;

float lerp(float a,float b, float t){
	return a + (b-a)*t;
}

//old curve
void curve(Tigr *dest, TigrPoint a, TigrPoint b, TigrPoint c, int segments, TPixel color){
    for(int i = 0; i<segments; i++){
        float j = (float)i/segments;
        float k = ((float)i+1)/segments;
        tigrLine(dest,lerp(lerp(a.x,b.x,j),lerp(b.x,c.x,j),j), lerp(lerp(a.y,b.y,j),lerp(b.y,c.y,j),j), lerp(lerp(a.x,b.x,k),lerp(b.x,c.x,k),k), lerp(lerp(a.y,b.y,k),lerp(b.y,c.y,k),k), color);
    }
}


TigrPoint point_line(TigrPoint p, TigrPoint a, TigrPoint b) {
    double vx = b.x - a.x;
    double vy = b.y - a.y;
    double v_sq_len = vx * vx + vy * vy;

    if (v_sq_len == 0.0) { //unlikely but just in case
        return a;
    }

    double w_dot_v = (p.x - a.x) * vx + (p.y - a.y) * vy;
    
    double t = w_dot_v / v_sq_len;

    if (t < 0.0) {
        t = 0.0; 
    } else if (t > 1.0) {
        t = 1.0;
    }
    TigrPoint p_closest = {
        a.x + t * vx,
        a.y + t * vy
    };

    return p_closest;
}

float point_line_t(TigrPoint p, TigrPoint a, TigrPoint b) {
    double vx = b.x - a.x;
    double vy = b.y - a.y;
    double v_sq_len = vx * vx + vy * vy;

    if (v_sq_len == 0.0) { //unlikely but just in case
        return 0;
    }

    double w_dot_v = (p.x - a.x) * vx + (p.y - a.y) * vy;
    
    double t = w_dot_v / v_sq_len;

    if (t < 0.0) {
        t = 0.0; 
    } else if (t > 1.0) {
        t = 1.0;
    }
    return t;
}
double distance(TigrPoint a, TigrPoint b) {
    double dx = b.x - a.x;
    double dy = b.y - a.y;
    return hypot(dx, dy);
}


int main()//int argc, char *argv[])
{
    Tigr *screen = tigrWindow(320, 240, "PixelPen - Path Test", TIGR_AUTO | TIGR_RETINA);

    TigrPoint path[] = {
        {20, 60},
        {60, 20},  
        {100, 60}, 
        {140, 100},
        {180, 60},
        {220, 20},
        {260, 60}
    };
    int n_points = sizeof(path) / sizeof(TigrPoint);

    TigrPoint closed_path[] = {
        {20, 150},
        {60, 120},
        {100, 150},
        {140, 180},
        {180, 150},
        {100, 120},
        {20, 150}
    };
    int n_closed_points = sizeof(closed_path) / sizeof(TigrPoint);

    TigrPoint testcurve[] = {
       {x:10,y:10},
       {x:10,y:10},
       {x:800,y:800}
    };
    int n_testcurve = sizeof(testcurve) / sizeof(TigrPoint);

    int Mx,My,Mb,Mx1,My1;
    char Mbpressed = 0;
    //TigrPoint a = {x:10,y:10};
    //TigrPoint b = {x:10,y:10};
    //TigrPoint c = {x:800,y:800};

    while (!tigrClosed(screen))
    {
        tigrMouse(screen,&Mx,&My,&Mb);


        tigrClear(screen, tigrRGB(0x80, 0x90, 0xa0));
        tigrPlot(screen,20,20, tigrRGB(0xff,0,0));
        // Draw the open path with thickness
        tigrThickPath(screen, path, n_points, tigrRGB(0xff, 0xff, 0xff), 5, 50);
        tigrFillTriangle(screen, 300,300, 500,300, 400,390,tigrRGB(0xff, 0x00, 0x00));
        // Draw the filled path
        tigrAAFillPath(screen, closed_path, n_closed_points, tigrRGBA(0x00, 0xff, 0x00, 128), 20);
        // Also draw the outline of the filled path
        //tigrAAThickPath(screen, closed_path, n_closed_points, tigrRGB(0x00, 0x00, 0x00),5, 20);

        tigrAAThickLine(screen,200,200,400,500,1.5,tigrRGB(0x40, 0xf0, 0x00));
        tigrThickLine(screen,200,100,400,400,2,tigrRGB(0x40, 0xf0, 0x00));

         if(Mb&1){
            testcurve[1].x = Mx;
            testcurve[1].y = My;
        }
        if(Mb&2){
            if(!Mbpressed){
                Mbpressed = 1;
                Mx1 = Mx;
                My1 = My;
            }
            tigrRect(screen, Mx1, My1, Mx-Mx1, My-My1, tigrRGB(0x00, 0xff, 0x00));
        }else{
            Mbpressed = 0;
        }
        //curve(screen,a,b,c,10,tigrRGB(0x00, 0x00, 0xff));
        tigrAAThickPath(screen, testcurve, n_testcurve, tigrRGB(0x00, 0x00, 0x00),5, 20);
        tigrUpdate(screen);
    }

    tigrFree(screen);
    return 0;
}