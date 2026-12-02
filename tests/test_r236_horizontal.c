#include "native_window3d_r176.h"
#include <assert.h>
#include <stdio.h>
static ZTR206WallTrace trace;
static double at(unsigned col,double q){double u,h,t;zt_r234_project_wall(&trace,col,q,&u,&h,&t);return u;}
int main(void){
    ZTR206WallColumn *a=&trace.column[60],*b=&trace.column[61];
    a->valid=b->valid=1;a->segment=b->segment=1;
    a->height256=b->height256=32*256u;
    /* Every packed pair, all fractional phases, and both slope signs. */
    for(unsigned p=0;p<64;p++)for(unsigned f=0;f<256;f++){
        a->u256=(uint16_t)(p*256u+f);b->valid=0;
        for(int step=-1024;step<=1024;step+=256){
            a->u_step=(int16_t)step;
            assert(at(60,-.25)==p*2+.5&&at(60,.25)==p*2+1.5);
            assert(at(60,-.5)>=p*2&&at(60,.5)<=128.0);
            assert(at(60,.49999)<p*2+2.0);
        }
    }
    /* A connected 2-pair gap, descending gap, same pair, and material seam. */
    a->u256=128;b->u256=640;a->u_step=512;b->valid=1;
    assert(at(60,.5)==3&&at(61,-.5)==3);
    assert(at(60,.375)==2.25&&at(61,-.375)==3.75);
    a->u256=640;b->u256=128;a->u_step=-512;
    assert(at(60,.5)==3&&at(61,-.5)==3);
    assert(at(60,.25)==5.5&&at(61,-.25)==.5);
    a->u256=b->u256=128;a->u_step=0;
    assert(at(60,.5)==1&&at(61,-.5)==1);
    assert(at(60,-.25)==.5&&at(60,.25)==1.5);
    a->u256=128;b->u256=640;a->u_step=512;b->tex[7]=1;
    assert(at(60,.5)==2&&at(61,-.5)==4);
    b->tex[7]=0;b->segment=2;
    assert(at(60,.5)==2&&at(61,-.5)==4);
    puts("PASS R236 ordered source-pair lanes across all phases/slopes, connected gaps, repeated pairs, reversed direction and material boundaries");
}
