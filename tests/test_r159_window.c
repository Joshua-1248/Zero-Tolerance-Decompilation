#include "native_window_scale_r159.h"
#include <assert.h>
#include <stdio.h>
static void check(unsigned w,unsigned h,unsigned x,unsigned y,unsigned dw,unsigned dh){
    ZTR159Viewport p={0};assert(zt_r159_viewport(w,h,&p)==0);
    assert(p.x==x&&p.y==y&&p.width==dw&&p.height==dh);
}
int main(void){
    check(640,448,0,0,640,448);
    check(1920,1080,189,0,1542,1080);
    check(2560,1440,251,0,2057,1440);
    check(800,600,0,20,800,560);
    check(320,224,0,0,320,224);
    check(1000,1000,0,150,1000,700);
    check(100,50,14,0,71,50);
    {ZTR159Viewport p;assert(zt_r159_viewport(0,448,&p)<0);}
    puts("R159 letterbox/resize calculations PASS");return 0;
}
