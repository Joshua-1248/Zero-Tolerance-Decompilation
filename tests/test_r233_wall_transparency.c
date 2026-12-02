#include "native_window3d_r176.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static ZTR206WallTrace trace;
static uint8_t rom[2097152],raster[10240],protect[10240],cram[128],palette[320*224],under[320*224];
static uint16_t owner[320*224];
static uint32_t raw[320*224],out[512*160];
static uint32_t color(unsigned i){return 0xff000000u|((i&7u)*255u/7u)<<16;}
static unsigned off(unsigned c,unsigned y){return 80u*(c&~3u)+(c&3u)+4u*y;}
#define ARGS &trace,raster,rom,sizeof rom,cram,raw,owner,protect,palette,under,640,448,32,40,out,512u*160u,512,&st
int main(void){
    memset(owner,0xff,sizeof owner);memset(palette,0xff,sizeof palette);memset(under,0xff,sizeof under);
    for(unsigned i=0;i<64;i++)cram[i*2u+1u]=(uint8_t)((i&7u)*2u);
    ZTR206WallColumn *c=&trace.column[60];c->valid=1;c->height256=80u*256u;c->u256=0;c->u_step=256;
    for(unsigned i=0;i<256;i++)c->shade[i]=(uint8_t)i;
    /* left fine samples select lane 0 of 0x05, right samples lane 1 */
    memset(rom+0x12ef26u,0x05,512);
    unsigned o=off(60,40),src=(40u+40u)*320u+32u+120u;
    trace.wall[o]=1;raster[o]=0x22;
    for(unsigned lane=0;lane<2;lane++){owner[src+lane]=(uint16_t)o;palette[src+lane]=2;raw[src+lane]=color(2);under[src+lane]=(uint8_t)(3+lane);}
    ZTR176WindowStats st;unsigned a=80u*512u+240u;
    assert(!zt_r225_wall_overlay_at(ARGS));
    assert(out[a]==color(3)&&out[a+1u]==color(3));
    assert(out[a+2u]==color(5)&&out[a+3u]==color(5));
    /* Captured backdrop index zero is valid (ARGB opaque). */
    under[src]=0;assert(!zt_r225_wall_overlay_at(ARGS));assert(out[a]==color(0));
    under[src]=255;assert(!zt_r225_wall_overlay_at(ARGS));assert(!out[a]);
    under[src]=3;palette[src]=6;assert(!zt_r225_wall_overlay_at(ARGS));assert(!out[a]);
    palette[src]=2;raw[src]=color(6);assert(!zt_r225_wall_overlay_at(ARGS));assert(!out[a]);
    raw[src]=color(2);owner[src]=UINT16_MAX;assert(!zt_r225_wall_overlay_at(ARGS));assert(!out[a]);
    owner[src]=(uint16_t)o;protect[o]=1;assert(!zt_r225_wall_overlay_at(ARGS));assert(!out[a]);
    protect[o]=0;
    /* Test actual table remapping too: 0x75 maps to 0x05. */
    memset(rom+0x12ef26u,0x75,512);c->shade[0x75]=0x05;
    assert(!zt_r225_wall_overlay_at(ARGS));assert(out[a]==color(3));
    puts("PASS R233 transparent finer wall samples restore verified underlying palette, preserve all guards and opaque samples");
}
