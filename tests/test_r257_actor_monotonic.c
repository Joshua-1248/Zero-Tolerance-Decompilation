/* One-sided horizontal texture steps at verified packed sprite boundaries. */
#include "native_window3d_r176.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static ZTR206WallTrace trace;
static uint8_t rom[65536],cram[128],raster[10240],protect[10240],palette[320*224],under[320*224];
static uint32_t original[320*224],out[768*240];
static uint16_t owner[320*224];
static unsigned off(unsigned c,unsigned y){return 80u*(c&~3u)+(c&3u)+4u*y;}
static uint32_t color(unsigned i){return 0xff000000u|((i&7u)*255u/7u<<16);}
static void tex(unsigned pair,unsigned row,unsigned v,unsigned flip){rom[0x1000+(flip?15-pair:pair)*32+row]=(uint8_t)v;}
static void setup(unsigned first,unsigned last,unsigned flip){
    memset(&trace,0,sizeof trace);memset(rom,0,sizeof rom);memset(raster,0x44,sizeof raster);
    memset(protect,0,sizeof protect);memset(owner,255,sizeof owner);memset(palette,255,sizeof palette);memset(under,255,sizeof under);
    for(unsigned i=0;i<64;i++)cram[2*i+1]=(i&7u)*2u;
    for(unsigned i=0;i<256;i++)rom[0x2000+i]=(uint8_t)i;
    trace.actor_count=1;trace.actors[0]=(ZTR207Actor){0x1000,8,10,2,1,100,flip};
    for(unsigned i=0;i<2;i++){
        unsigned c=8+i,o=off(c,10),pair=i?last:first;
        trace.transparent[o]=(ZTR207ActorSample){0x2000,1,(uint16_t)((flip?15-pair:pair)*32+10),0x44,0x44,1};
        for(unsigned l=0;l<2;l++){unsigned p=63*320u+32+2*c+l;owner[p]=o;palette[p]=4;original[p]=color(4);}
    }
}
static unsigned draw(void){unsigned changed=0;memset(out,0,sizeof out);assert(!zt_r227_actor_overlay_at(&trace,raster,rom,sizeof rom,cram,original,owner,protect,palette,under,960,672,32,53,out,768u*240u,768,&changed));return changed;}
int main(void){
    for(unsigned flip=0;flip<2;flip++){
        /* Both packed pairs are valid but the second points backward in
         * display-oriented texture space. Do not interpolate that gap. */
        setup(8,4,flip);tex(7,10,0x77,flip);tex(5,10,0x66,flip);
        assert(draw()==0);
        /* Forward steps still reconstruct finer samples. */
        setup(4,8,flip);tex(5,10,0x77,flip);tex(7,10,0x66,flip);
        assert(draw()>0);
        /* Repeated packed pairs are legal; no artificial neighboring pair. */
        setup(4,4,flip);tex(3,10,0x77,flip);tex(5,10,0x66,flip);
        assert(draw()==0);
    }
    /* Reject backwards vertical stepping, but preserve forward steps. */
    setup(4,4,0);
    unsigned o=off(9,10);trace.transparent[o].id=0;
    for(unsigned l=0;l<2;l++)owner[63*320u+32+18+l]=UINT16_MAX;
    trace.transparent[off(8,10)].source=4*32+18;
    o=off(8,11);trace.transparent[o]=(ZTR207ActorSample){0x2000,1,4*32+10,0x44,0x44,1};
    for(unsigned l=0;l<2;l++){unsigned p=64*320u+32+16+l;owner[p]=o;palette[p]=4;original[p]=color(4);}
    tex(4,15,0x77,0);tex(4,13,0x66,0);
    assert(draw()==0);
    trace.transparent[off(8,10)].source=4*32+10;
    trace.transparent[o].source=4*32+18;
    assert(draw()>0);
    puts("PASS R257 monotonic sprite anchors: forward, mirrored, repeated, backwards and native ownership");
    return 0;
}
