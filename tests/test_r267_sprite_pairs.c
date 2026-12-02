/* Verified packed sprite repeat runs: remove stripes without averaging colors. */
#include "native_window3d_r176.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static ZTR206WallTrace t;
static uint8_t rom[65536],cram[128],raster[10240],protect[10240],palette[320*224],under[320*224];
static uint32_t original[320*224],out[768*240];
static uint16_t owner[320*224];
static unsigned off(unsigned c,unsigned y){return 80u*(c&~3u)+(c&3u)+4u*y;}
static uint32_t color(unsigned i){return 0xff000000u|((i&7u)*255u/7u<<16);}
static void setup(unsigned flip,unsigned value){
    memset(&t,0,sizeof t);memset(rom,0,sizeof rom);memset(raster,0,sizeof raster);
    memset(protect,0,sizeof protect);memset(owner,255,sizeof owner);memset(palette,255,sizeof palette);memset(under,255,sizeof under);
    for(unsigned i=0;i<64;i++)cram[2*i+1]=(i&7u)*2u;
    for(unsigned i=0;i<256;i++)rom[0x2000+i]=(uint8_t)i;
    unsigned source=(flip?11u:4u)*32u+10u;rom[0x1000+source]=(uint8_t)value;
    t.actor_count=1;t.actors[0]=(ZTR207Actor){0x1000,8,10,4,1,100,flip};
    for(unsigned c=8;c<12;c++){
        unsigned o=off(c,10);raster[o]=(uint8_t)value;protect[o]=1;t.actor_stores++;
        t.sample[o]=(ZTR207ActorSample){0x2000,1,(uint16_t)source,(uint8_t)value,0,0};
        for(unsigned l=0;l<2;l++){unsigned p=63*320u+32+2*c+l,ci=l?value&15u:value>>4;owner[p]=o;palette[p]=(uint8_t)ci;original[p]=color(ci);}
    }
}
static void draw(int enhanced){unsigned changed=0;memset(out,0,sizeof out);
#ifdef R267_PARENT
    (void)enhanced;
    assert(!zt_r227_actor_overlay_at(&t,raster,rom,sizeof rom,cram,original,owner,protect,palette,under,960,672,32,53,out,768u*240u,768,&changed));
#else
    assert(!(enhanced?zt_r267_actor_overlay_at:zt_r227_actor_overlay_at)(&t,raster,rom,sizeof rom,cram,original,owner,protect,palette,under,960,672,32,53,out,768u*240u,768,&changed));
#endif
}
static uint32_t at(unsigned x){return out[31*768u+x];}
int main(void){
    for(unsigned flip=0;flip<2;flip++){
        setup(flip,0x26);draw(0);for(unsigned i=0;i<8;i++)assert(at(48+3*i+1)==color((i&1)?6:2));
        draw(1);for(unsigned i=0;i<24;i++)assert(at(48+i)==color(i<12?2:6));
        /* A protected intervening column breaks the run; isolated final
         * column keeps its original alternating lanes. */
        protect[off(10,10)]=3;draw(1);assert(!at(60)&&!at(65));
        assert(at(67)==color(2)&&at(70)==color(6));
        /* Foreign ownership remains protected in the destination. */
        setup(flip,0x26);owner[63*320u+32+17]=UINT16_MAX;draw(1);assert(!at(52));
        /* Do not relocate a partially transparent packed pair. */
        setup(flip,0x20);draw(0);uint32_t expected[24];for(unsigned i=0;i<24;i++)expected[i]=at(48+i);
        draw(1);for(unsigned i=0;i<24;i++)assert(at(48+i)==expected[i]);
    }
    puts("PASS R267 source-aware opaque repeated pairs, mirrored order, protected/transparent fallback and original disabled mode");return 0;
}
