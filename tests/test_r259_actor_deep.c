/* Three original depth-approved opaque writes: restore the third layer
 * when both nearer textures become transparent at a finer edge. */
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
static void tex(unsigned id,unsigned pair,unsigned row,unsigned v,unsigned flip){rom[0x1000+id*512+(flip?15-pair:pair)*32+row]=(uint8_t)v;}
static void setup(unsigned flip){
    memset(&trace,0,sizeof trace);memset(rom,0,sizeof rom);memset(raster,0x44,sizeof raster);
    memset(protect,0,sizeof protect);memset(owner,255,sizeof owner);memset(palette,255,sizeof palette);memset(under,255,sizeof under);
    for(unsigned i=0;i<64;i++)cram[2*i+1]=(i&7u)*2u;
    for(unsigned i=0;i<256;i++)rom[0x2000+i]=(uint8_t)i;
    trace.actor_count=3;trace.actor_stores=6;
    for(unsigned i=0;i<3;i++)trace.actors[i]=(ZTR207Actor){0x1000+i*512,8,10,2,1,100+(int)i,flip};
    for(unsigned i=0;i<2;i++){
        unsigned c=8+i,o=off(c,10),pair=i?6:4;
        uint16_t source=(uint16_t)((flip?15-pair:pair)*32+10);
        trace.sample[o]=(ZTR207ActorSample){0x2000,3,source,0x77,0x66,2};
        trace.prior[o]=(ZTR207ActorSample){0x2000,2,source,0x66,0x55,2};
        trace.prior_deep[o]=(ZTR207ActorSample){0x2000,1,source,0x55,0x44,1};
        raster[o]=0x77;protect[o]=1;
        for(unsigned a=0;a<3;a++)tex(a,pair,10,0x55+0x11*a,flip);
        for(unsigned l=0;l<2;l++){unsigned p=63*320u+32+2*c+l;owner[p]=o;palette[p]=7;original[p]=color(7);}
    }
    tex(0,3,10,0x03,flip);tex(0,7,10,0x20,flip);
}
static void draw(void){unsigned changed=0;memset(out,0,sizeof out);assert(!zt_r227_actor_overlay_at(&trace,raster,rom,sizeof rom,cram,original,owner,protect,palette,under,960,672,32,53,out,768u*240u,768,&changed));}
static uint32_t pixel(unsigned x,unsigned y){return out[y*768u+x];}
int main(void){
    for(unsigned flip=0;flip<2;flip++){
        setup(flip);draw();assert(pixel(48,31)==color(3));assert(pixel(59,31)==color(2));
        assert(pixel(49,31)==color(7)&&pixel(58,31)==color(7));
        tex(0,3,10,0,flip);draw();assert(pixel(48,31)==color(4));
        trace.prior_deep[off(8,10)].under_valid=2;draw();assert(pixel(48,31)==color(5));
        trace.prior_deep[off(8,10)].value=0x11;draw();assert(pixel(48,31)==color(6));
        setup(flip);protect[off(8,10)]=3;draw();assert(!pixel(48,31));
    }
    puts("PASS R259 third opaque layer, background reveal, deeper fallback, provenance and foreground guards");return 0;
}
