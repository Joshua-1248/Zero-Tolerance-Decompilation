/* One-sided texture steps within depth-approved sprite cells. */
#include "native_window3d_r176.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static ZTR206WallTrace trace;
static uint8_t rom[65536],cram[128],raster[10240],protect[10240],palette[320*224],under[320*224];
static uint32_t original[320*224],out[768*240];
static uint16_t owner[320*224];
static unsigned off(unsigned c,unsigned y){return 80u*(c&~3u)+(c&3u)+4u*y;}
static uint32_t color(unsigned i){return 0xff000000u|((i&7u)*255u/7u<<16);}
static void setup(unsigned first,unsigned last){
    memset(&trace,0,sizeof trace);memset(rom,0,sizeof rom);memset(raster,0x44,sizeof raster);
    memset(protect,0,sizeof protect);memset(owner,255,sizeof owner);memset(palette,255,sizeof palette);memset(under,255,sizeof under);
    for(unsigned i=0;i<64;i++)cram[2*i+1]=(i&7u)*2u;
    for(unsigned i=0;i<256;i++)rom[0x2000+i]=(uint8_t)i;
    trace.actor_count=1;trace.actors[0]=(ZTR207Actor){0x1000,8,10,1,2,100,0};
    for(unsigned i=0;i<2;i++){
        unsigned y=10+i,o=off(8,y),source=i?last:first;
        trace.transparent[o]=(ZTR207ActorSample){0x2000,1,(uint16_t)source,0x44,0x44,1};
        for(unsigned l=0;l<2;l++){unsigned p=(53+y)*320u+32+16+l;owner[p]=o;palette[p]=4;original[p]=color(4);}
    }
}
static unsigned draw(void){unsigned changed=0;memset(out,0,sizeof out);assert(!zt_r227_actor_overlay_at(&trace,raster,rom,sizeof rom,cram,original,owner,protect,palette,under,960,672,32,53,out,768u*240u,768,&changed));return changed;}
static uint32_t pixel(unsigned y,unsigned x){return out[y*768u+x];}
int main(void){
    setup(4,8);rom[0x1003]=0x77;rom[0x1009]=0x66;
    unsigned n=draw();assert(n==12); /* 6 host pixels across each of two edges */
    for(unsigned x=48;x<54;x++){assert(pixel(30,x)==color(7));assert(pixel(31,x)==0);assert(pixel(32,x)==0);assert(pixel(33,x)==0);assert(pixel(34,x)==0);assert(pixel(35,x)==color(6));assert(pixel(29,x)==0);assert(pixel(36,x)==0);}
    protect[off(8,11)]=2;assert(draw()==0); /* no use of rejected neighbor */
    setup(8,4);rom[0x1009]=0x77;rom[0x1003]=0x66;assert(draw()==0); /* reversed source step is not extrapolated */
    setup(0,4);rom[0x1000+31]=0x77;assert(draw()==0); /* no source wrap at top */
    setup(27,31);rom[0x1000+32]=0x77;assert(draw()==0); /* no spill into next packed pair */
    setup(4,8);trace.transparent[off(8,11)].source=40;rom[0x1003]=0x77;assert(draw()==0); /* different source pair */
    /* An opaque edge can also contract, revealing its verified previous
     * background color while the original center remains unchanged. */
    setup(4,8);
    for(unsigned t=4;t<=8;t++)rom[0x1000+t]=0x77;
    for(unsigned i=0;i<2;i++){
        unsigned y=10+i,o=off(8,y);
        trace.sample[o]=trace.transparent[o];trace.transparent[o].id=0;
        trace.sample[o].value=raster[o]=0x77;protect[o]=1;trace.actor_stores++;
        for(unsigned l=0;l<2;l++){unsigned p=(53+y)*320u+32+16+l;palette[p]=7;original[p]=color(7);}
    }
    assert(draw()==12);
    for(unsigned x=48;x<54;x++){assert(pixel(30,x)==color(4));assert(pixel(31,x)==color(7));assert(pixel(34,x)==color(7));assert(pixel(35,x)==color(4));assert(pixel(29,x)==0);assert(pixel(36,x)==0);}
    puts("PASS R254 one-sided outer rows, unchanged centers, protected neighbor, reversed step and texture bounds");
    return 0;
}
