#include "native_window3d_r176.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
static ZTR206WallColumn c;
int main(void){
    c.height256=128u*256u;
    double h=128,top=-24;
    c.direct_row[39]=32;c.direct_row[40]=33;c.direct_row[41]=33;
    assert(zt_r237_wall_v(&c,39.5,h,top)==31.5);
    assert(zt_r237_wall_v(&c,40.5,h,top)==32.5);
    assert(zt_r237_wall_v(&c,40,h,top)==32.0);
    assert(zt_r237_wall_v(&c,41,h,top)==32.5);
    assert(zt_r237_wall_v(&c,10.5,h,top)==17.25); /* unknown */
    /* Subcolumn height adjustment maps back to the same source anchor. */
    assert(zt_r237_wall_v(&c,41,256,-88)==32.5);
    c.direct_row[0]=1;c.direct_row[79]=64;
    assert(zt_r237_wall_v(&c,.01,h,top)>=0);
    assert(zt_r237_wall_v(&c,79.99,h,top)<64);
    c.scaler_height=64;
    assert(zt_r237_wall_v(&c,39.5,64,8)==31.5);
    c.direct_row[39]=1; /* table scaler ignores direct anchor */
    assert(zt_r237_wall_v(&c,39.5,64,8)==31.5);
    puts("PASS R237 direct source-row anchors, contiguous/repeated rows, subcolumn projection, clipping bounds and unknown/table fallback");
}
