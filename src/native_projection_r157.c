#include "native_projection_r157.h"
#include <limits.h>
#include <stdint.h>

static int32_t sign_long(uint32_t bits){
    return (int32_t)((int64_t)(bits&INT32_C(0x7fffffff))-
              ((bits&UINT32_C(0x80000000))?INT64_C(2147483648):0));
}
static int32_t asr6(int32_t v){
    return v>=0 ? v/64 : (int32_t)(-((-(int64_t)v+63)/64));
}
static int signed_word(uint16_t w){
    return w<0x8000u?(int)w:(int)w-65536;
}
int zt_r157_project_transformed(uint32_t forward_bits,uint32_t lateral_bits,
                                 ZTR157EndpointProjection *out){
    ZTR157EndpointProjection projected;
    int32_t shifted,horizontal,vertical;
    int divisor;
    if(!out)return -1;
    shifted=asr6(sign_long(forward_bits));
    divisor=signed_word((uint16_t)shifted);
    if(divisor<=0)return -2;  /* behind camera / DIVS zero: not visible */
    horizontal=sign_long(lateral_bits)/divisor;
    if(horizontal<-32768||horizontal>32767)return -2;
    vertical=INT32_C(65536)/divisor;
    if(vertical<=0||vertical>32767)return -2;
    projected.depth_word=divisor;
    projected.screen_x=signed_word((uint16_t)(horizontal+64));
    projected.pixel_height=(unsigned)vertical;
    *out=projected;
    return 0;
}
/* The original gameplay positions are 8.8 and the direction vectors use
 * 8.8 signed words. This helper quantizes *only a copied camera pose*;
 * intermediate 68000 MULS operands and ADD/SUB wrap as 32-bit values. */
static int quant_word(double v,int32_t *out){
    if(!(v>=-32768.0 && v<=32767.0))return -1;
    *out=(int32_t)v; /* 68000-style conversion from fixed source pixels */
    return 0;
}
int zt_r157_project_world(double px,double py,double dir_x,double dir_y,
                          double wall_x,double wall_y,
                          ZTR157EndpointProjection *out){
    int32_t dx,dy,fx,fy;
    uint32_t forward,lateral;
    if(!out || quant_word((wall_x-px)*256.0,&dx)||
       quant_word((wall_y-py)*256.0,&dy)||
       quant_word(dir_x*256.0,&fx)||quant_word(dir_y*256.0,&fy))return -1;
    forward=(uint32_t)((int64_t)dx*fx+(int64_t)dy*fy);
    lateral=(uint32_t)((int64_t)dy*fx-(int64_t)dx*fy);
    return zt_r157_project_transformed(forward,lateral,out);
}
