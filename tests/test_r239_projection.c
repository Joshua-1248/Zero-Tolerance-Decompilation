#include "native_window3d_r176.h"
#include <assert.h>
#include <stdio.h>
static ZTR206WallTrace trace;
static double height(unsigned col,double q,double *top){double u,h;zt_r234_project_wall(&trace,col,q,&u,&h,top);return h;}
int main(void){
    ZTR206WallColumn *a=&trace.column[60],*b=&trace.column[61];
    a->valid=b->valid=1;a->segment=b->segment=1;
    a->height256=8*256u;b->height256=12*256u;a->height_step=4*256;b->height_step=4*256;
    a->scaler_height=8;b->scaler_height=12;
    a->pitch=b->pitch=8;a->offset=b->offset=4;
    double t,t2;
    for(int i=-4;i<=4;i++){
        assert(height(60,i/16.0,&t)==8&&t==37.0625);
        assert(height(61,i/16.0,&t)==12&&t==35.5625);
    }
    assert(height(60,.375,&t)==9);
    assert(height(61,-.375,&t)==11);
    assert(height(60,.5,&t)==10&&height(61,-.5,&t2)==10&&t==t2);
    /* Reverse slope, distinct material and isolated edges. */
    a->height256=12*256u;b->height256=8*256u;a->height_step=-4*256;b->height_step=-4*256;
    a->scaler_height=12;b->scaler_height=8;
    assert(height(60,.375,&t)==11&&height(61,-.375,&t)==9);
    assert(height(60,.5,&t)==10&&height(61,-.5,&t2)==10&&t==t2);
    b->segment=2;assert(height(60,.25,&t)==12&&height(60,.5,&t)==10);
    a->scaler_height=0;a->height256=12*256u+128;
    assert(height(60,-.25,&t)==12.5&&height(60,.25,&t)==12.5);
    puts("PASS R239 paired vertical anchors, pitched and reversed slopes, connected gap continuity, direct and disconnected paths");
}
