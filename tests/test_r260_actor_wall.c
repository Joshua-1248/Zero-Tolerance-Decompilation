/* R260: a verified zero wall lane behind an opaque sprite can contain
 * an opaque texel at a finer sample; native centers and guards stay intact. */
#include "native_window3d_r176.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static ZTR206WallTrace trace;
static uint8_t rom[2097152],cram[128],raster[10240],protect[10240],palette[320*224],under[320*224];
static uint32_t original[320*224],out[768*240];
static uint16_t owner[320*224];
static unsigned off(unsigned c,unsigned y){return 80u*(c&~3u)+(c&3u)+4u*y;}
static uint32_t color(unsigned i){return 0xff000000u|((i&7u)*255u/7u<<16);}
static size_t src(unsigned lane,unsigned row){return (53u+row)*320u+32u+16u+lane;}
static uint32_t pixel(unsigned x,unsigned y){return out[y*768u+x];}
static void setup(void){
    memset(&trace,0,sizeof trace);memset(rom,0,sizeof rom);memset(raster,0,sizeof raster);
    memset(protect,0,sizeof protect);memset(owner,255,sizeof owner);memset(palette,255,sizeof palette);memset(under,255,sizeof under);
    for(unsigned i=0;i<64;i++)cram[2*i+1]=(i&7u)*2u;
    for(unsigned i=0;i<256;i++)rom[0x2000+i]=trace.column[8].shade[i]=(uint8_t)i;
    trace.actor_count=1;trace.actor_stores=2;trace.actors[0]=(ZTR207Actor){0x1000,8,30,1,2,100,0};
    ZTR206WallColumn *w=&trace.column[8];w->valid=1;w->segment=1;w->height256=32u*256u;w->scaler_height=32;
    rom[0x12ef26u+12u]=0x60; /* finer wall sample, high lane only */
    for(unsigned i=0;i<2;i++){
        unsigned y=30+i,o=off(8,y),t=4+4*i;
        trace.sample[o]=(ZTR207ActorSample){0x2000,1,(uint16_t)t,0x77,0,1};
        raster[o]=0x77;protect[o]=1;trace.wall[o]=1;
        for(unsigned l=0;l<2;l++){size_t p=src(l,y);owner[p]=o;palette[p]=7;under[p]=4;original[p]=color(7);}
    }
    for(unsigned i=4;i<=8;i++)rom[0x1000+i]=0x77;
}
static void draw(void){unsigned changed=0;memset(out,0,sizeof out);assert(!zt_r227_actor_overlay_at(&trace,raster,rom,sizeof rom,cram,original,owner,protect,palette,under,960,672,32,53,out,768u*240u,768,&changed));}
int main(void){
    setup();draw();assert(pixel(49,90)==color(6));assert(pixel(52,90)==color(4));
    assert(pixel(49,91)==color(7)&&pixel(52,91)==color(7));
    /* A conflicting native-center sample must not invent a wall. */
    rom[0x12ef26u+13u]=0x50;draw();assert(pixel(49,90)==color(4));
    /* Preserve the observed wall shade table, not raw art color. */
    setup();rom[0x12ef26u+12u]=0x20;trace.column[8].shade[0x20]=0x60;
    draw();assert(pixel(49,90)==color(6));
    trace.column[8].shade[0x20]=0;draw();assert(pixel(49,90)==color(4));
    setup();under[src(0,30)]=255;draw();assert(pixel(49,90)==color(6));
    setup();trace.wall[off(8,30)]=0;draw();assert(pixel(49,90)==color(4));
    setup();trace.sample[off(8,30)].under_valid=0;draw();assert(!pixel(49,90));
    setup();owner[src(0,30)]=UINT16_MAX;draw();assert(!pixel(49,90));
    setup();protect[off(8,30)]=3;draw();assert(!pixel(49,90));
    puts("PASS R260 zero-wall-lane restoration, native-center validation, transparency and foreground guards");return 0;
}
