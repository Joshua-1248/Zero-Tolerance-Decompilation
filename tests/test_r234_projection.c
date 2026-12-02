#include "native_window3d_r176.h"
#include <assert.h>
#include <stdio.h>
static ZTR206WallTrace trace;
int main(void){
    ZTR206WallColumn *a=&trace.column[60],*b=&trace.column[61];
    a->valid=b->valid=1;a->segment=b->segment=1;
    a->height256=7u*256u+192u;b->height256=9u*256u+64u;
    a->height_step=384;a->scaler_height=6;b->scaler_height=8;
    double u,h,t;
    zt_r234_project_wall(&trace,60,0,&u,&h,&t);assert(h==6&&t==37);
    zt_r234_project_wall(&trace,60,.5,&u,&h,&t);assert(h==7&&t==36.5);
    zt_r234_project_wall(&trace,61,-.5,&u,&h,&t);assert(h==7&&t==36.5);
    b->segment=2;zt_r234_project_wall(&trace,60,.5,&u,&h,&t);assert(h==6.75);
    a->scaler_height=0;zt_r234_project_wall(&trace,60,0,&u,&h,&t);assert(h==7.75&&t==36.125);
    puts("PASS R234 verified scaler height anchors, continuous same-segment midpoint, disconnected and unknown fallbacks");
}
