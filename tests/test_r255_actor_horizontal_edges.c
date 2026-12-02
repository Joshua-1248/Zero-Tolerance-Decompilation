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
static uint32_t pixel(unsigned y,unsigned x){return out[y*768u+x];}
int main(void){
    for(unsigned flip=0;flip<2;flip++){
        setup(4,6,flip);tex(3,10,0x07,flip);tex(7,10,0x60,flip);
        assert(draw()==6);
        for(unsigned y=30;y<33;y++){
            assert(pixel(y,48)==color(7));assert(pixel(y,59)==color(6));
            for(unsigned x=49;x<59;x++)assert(pixel(y,x)==0);
            assert(pixel(y,47)==0);assert(pixel(y,60)==0);
        }
        protect[off(9,10)]=2;assert(draw()==0);
        setup(4,6,flip);trace.transparent[off(9,10)].source++;
        tex(3,10,0x07,flip);tex(7,11,0x60,flip);assert(draw()==0);
        setup(6,4,flip);tex(7,10,0x77,flip);tex(3,10,0x66,flip);assert(draw()==0);
        setup(0,2,flip);tex(15,10,0x77,flip);assert(draw()==0);
        setup(13,15,flip);tex(0,10,0x77,flip);assert(draw()==0);
        /* Contract opaque outer lanes to their verified underlying color. */
        setup(4,6,flip);tex(4,10,0x77,flip);tex(6,10,0x77,flip);tex(5,10,0x77,flip);
        for(unsigned i=0;i<2;i++){
            unsigned c=8+i,o=off(c,10);trace.sample[o]=trace.transparent[o];trace.transparent[o].id=0;
            trace.sample[o].value=raster[o]=0x77;protect[o]=1;trace.actor_stores++;
            for(unsigned l=0;l<2;l++){unsigned p=63*320u+32+2*c+l;palette[p]=7;original[p]=color(7);}
        }
        assert(draw()==6);
        for(unsigned y=30;y<33;y++){
            assert(pixel(y,48)==color(4));assert(pixel(y,59)==color(4));
            for(unsigned x=49;x<59;x++)assert(pixel(y,x)==color(7));
            assert(pixel(y,47)==0);assert(pixel(y,60)==0);
        }
    }
    puts("PASS R255 horizontal outer lanes, mirrored sampling, native centers, protected neighbors and texture bounds");
    return 0;
}
