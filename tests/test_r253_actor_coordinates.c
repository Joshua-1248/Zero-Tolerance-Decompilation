#define _POSIX_C_SOURCE 200809L
#include "native_window3d_r176.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
static ZTR206WallTrace trace;
static uint8_t rom[65536],cram[128],raster[10240],protect[10240];
static uint8_t palette[320*224],under[320*224];
static uint32_t original[320*224];
static uint16_t owner[320*224];
static unsigned off(unsigned c,unsigned y){return 80u*(c&~3u)+(c&3u)+4u*y;}
static unsigned rndstate=0x91ab2345u;
static unsigned rnd(void){rndstate^=rndstate<<13;rndstate^=rndstate>>17;rndstate^=rndstate<<5;return rndstate;}
static uint32_t color(unsigned i){unsigned v=i&7u;return 0xff000000u|(v*255u/7u<<16);}
static void fixture(unsigned mode,unsigned vx,unsigned vy){
    memset(&trace,0,sizeof trace);memset(raster,0x44,sizeof raster);memset(protect,0,sizeof protect);
    memset(owner,255,sizeof owner);memset(palette,255,sizeof palette);memset(under,255,sizeof under);
    memset(rom,0,sizeof rom);
    for(unsigned i=0;i<64;i++)cram[i*2u+1u]=(i&7u)*2u;
    for(unsigned i=0;i<256;i++)rom[0x2000+i]=i;
    for(unsigned i=0;i<512;i++)rom[0x1000+i]=(i%7u==0)?0:(uint8_t)((i%6u+1u)*17u);
    trace.actor_count=1;trace.actors[0]=(ZTR207Actor){0x1000,0,0,128,80,100,0};
    for(unsigned y=0;y<80;y++)for(unsigned c=0;c<128;c++){
        unsigned o=off(c,y);int active=mode==0?((c<9&&y<12)||(c>115&&y>67)||(c>57&&c<64&&y>34&&y<40)):mode==1?((c+y)%2u==0):mode==2?1:(rnd()%11u==0);
        if(!active)continue;
        unsigned source=(c*3u%16u)*32u+(y*3u%32u),v=rom[0x1000+source];
        if(v){trace.sample[o]=(ZTR207ActorSample){0x2000,1,(uint16_t)source,(uint8_t)v,0x44,1};raster[o]=(uint8_t)v;protect[o]=1;trace.actor_stores++;}
        else trace.transparent[o]=(ZTR207ActorSample){0x2000,1,(uint16_t)source,0x44,0x44,1};
        if(mode==3&&rnd()%13u==0)protect[o]|=2;
        for(unsigned lane=0;lane<2;lane++){
            unsigned p=(vy+y)*320u+vx+c*2u+lane,ci=lane?raster[o]&15u:raster[o]>>4;
            original[p]=color(ci);palette[p]=ci;owner[p]=(uint16_t)o;
            if(mode==3&&rnd()%7u==0)owner[p]=UINT16_MAX;
        }
    }
}
static int render(unsigned fw,unsigned fh,unsigned vx,unsigned vy,uint32_t *dst,unsigned w,unsigned h,unsigned stride,unsigned *changed){
    (void)w;
    return zt_r227_actor_overlay_at(&trace,raster,rom,sizeof rom,cram,original,owner,protect,palette,under,fw,fh,vx,vy,dst,(size_t)stride*h,stride,changed);
}
#ifdef R252_REFERENCE
int r252_ref_zt_r227_actor_overlay_at(const ZTR206WallTrace *,const uint8_t *,const uint8_t *,size_t,const uint8_t *,const uint32_t *,const uint16_t *,const uint8_t *,const uint8_t *,const uint8_t *,unsigned,unsigned,unsigned,unsigned,uint32_t *,size_t,unsigned,unsigned *);
static int reference(unsigned fw,unsigned fh,unsigned vx,unsigned vy,uint32_t *dst,unsigned w,unsigned h,unsigned stride,unsigned *changed){
    (void)w;return r252_ref_zt_r227_actor_overlay_at(&trace,raster,rom,sizeof rom,cram,original,owner,protect,palette,under,fw,fh,vx,vy,dst,(size_t)stride*h,stride,changed);
}
/* Vary every cached layer, including mirrored actors and both packed lanes.
 * Use real zero reads for skips, consistent packed values for prior stores,
 * and deliberately inconsistent guard records in a subset of cells. */
static void layered(unsigned vx,unsigned vy){
    fixture(2,vx,vy);
    trace.actor_count=4;
    trace.actors[0]=(ZTR207Actor){0x3000,0,0,128,80,110,1};
    trace.actors[1]=(ZTR207Actor){0x1000,0,0,128,80,100,0};
    trace.actors[2]=(ZTR207Actor){0x4000,0,0,128,80,90,1};
    trace.actors[3]=(ZTR207Actor){0x5000,0,0,128,80,80,0};
    for(unsigned i=0;i<512;i++){
        rom[0x3000+i]=i%4u==0?0x44:(uint8_t)((i%6u+1u)*17u);
        rom[0x4000+i]=i%4u==0?0:(uint8_t)((i%6u+1u)*17u);
        rom[0x5000+i]=i%4u==0?0:(uint8_t)((i%5u+2u)*17u);
    }
    for(unsigned y=0;y<80;y++)for(unsigned c=0;c<128;c++){
        unsigned o=off(c,y),source=((c*3u%16u)*32u+(y*4u%32u));
        if(trace.sample[o].id){
            trace.sample[o].id=2;trace.sample[o].under_valid=2;
            trace.prior[o]=(ZTR207ActorSample){0x2000,1,(uint16_t)source,0x44,0x22,1};
        }
        trace.transparent[o]=(ZTR207ActorSample){0x2000,4,(uint16_t)source,raster[o],raster[o],1};
        trace.transparent_prior[o]=(ZTR207ActorSample){0x2000,3,(uint16_t)source,raster[o],raster[o],1};
        if(rnd()%5u==0)trace.transparent[o].id=0;
        if(rnd()%7u==0)trace.transparent_prior[o].id=0;
        if(rnd()%19u==0)protect[o]|=2;
    }
}
static double now(void){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return t.tv_sec+t.tv_nsec*1e-9;}
#endif
static void skipped_only(void){
    fixture(0,32,53);memset(&trace.sample,0,sizeof trace.sample);memset(&trace.transparent,0,sizeof trace.transparent);memset(protect,0,sizeof protect);memset(raster,0x44,sizeof raster);trace.actor_stores=0;
    memset(owner,255,sizeof owner);rom[0x1000]=rom[0x1004]=0;rom[0x1001]=rom[0x1002]=rom[0x1003]=0x77;
    for(unsigned y=10;y<=11;y++){
        unsigned o=off(8,y);trace.transparent[o]=(ZTR207ActorSample){0x2000,1,(uint16_t)((y-10)*4),0x44,0x44,1};
        for(unsigned l=0;l<2;l++){unsigned p=(53+y)*320u+32+16+l;owner[p]=o;palette[p]=4;original[p]=color(4);}
    }
    unsigned w=1024,h=320,changed=0;uint32_t *dst=calloc((size_t)w*h,4);assert(dst);
    assert(!render(1280,896,32,53,dst,w,h,w,&changed));assert(changed>0);assert(!dst[10u*4u*w+8u*8u]);
    protect[off(8,11)]=2;memset(dst,0,(size_t)w*h*4);assert(!render(1280,896,32,53,dst,w,h,w,&changed));assert(!changed);
    free(dst);puts("PASS R250 skipped-only trace contributes verified finer edge; unknown foreground blocks it");
}
int main(void){
#ifdef R252_REFERENCE
    unsigned cases=0;
    for(unsigned i=0;i<260;i++){
        unsigned fw=i==0?321u:i==1?160u:321u+rnd()%2400u,fh=i==1?672u:225u+rnd()%1200u,vx=rnd()%65u,vy=rnd()%145u,x,y,w,h;
        if(i==256){fw=5120;fh=1440;vx=64;vy=144;} /* maximum width */
        if(i==257){fw=321;fh=11468;vx=0;vy=0;} /* maximum height */
        if(i==258){fw=5120;fh=11468;vx=32;vy=0;} /* both limits */
        if(i==259){fw=1;fh=672;vx=0;vy=144;} /* one host column */
        assert(!zt_r208_window_rect(fw,fh,vx,vy,&x,&y,&w,&h));unsigned stride=w+3u;
        if(i<128)fixture(i%4u,vx,vy);else layered(vx,vy);
        if(i>=192){
            /* Invalid immutable inputs must be rejected exactly as R252 did,
             * including bad art bounds, shade bounds, and mismatched raster. */
            if(i%4u==0)trace.actors[3].art=sizeof rom-1u;
            if(i%4u==1)trace.actors[1].w=0;
            for(unsigned o=0;o<10240;o++){
                if(o%13u==0)trace.sample[o].shade=sizeof rom-16u;
                if(o%17u==0)trace.transparent[o].source=512u;
                if(o%19u==0)trace.transparent_prior[o].value^=0x01u;
                if(o%23u==0)trace.sample[o].id=ZT_R207_MAX_ACTORS+1u;
            }
        }
        size_t size=(size_t)stride*h*4;uint32_t *a=malloc(size),*b=malloc(size);assert(a&&b);memset(a,0x5a,size);memset(b,0x5a,size);
        unsigned n,m;assert(!render(fw,fh,vx,vy,a,w,h,stride,&n));assert(!reference(fw,fh,vx,vy,b,w,h,stride,&m));assert(n==m&&!memcmp(a,b,size));free(a);free(b);cases++;
    }
    printf("PASS R253 exact R252 overlay parity across %u varied fits, offsets, occupancy, overlapping layers and guard cases\n",cases);
    for(unsigned mode=0;mode<3;mode++){
        unsigned w,h,x,y,n,m;assert(!zt_r208_window_rect(2057,1440,32,53,&x,&y,&w,&h));fixture(mode,32,53);
        uint32_t *a=calloc((size_t)w*h,4),*b=calloc((size_t)w*h,4);assert(a&&b);double old=0,new=0;
        for(unsigned i=0;i<12;i++){
            double t=now();assert(!reference(2057,1440,32,53,b,w,h,w,&m));old+=now()-t;
            t=now();assert(!render(2057,1440,32,53,a,w,h,w,&n));new+=now()-t;
        }
        assert(n==m&&!memcmp(a,b,(size_t)w*h*4));printf("benchmark mode=%u %ux%u R252=%.3f ms R253=%.3f ms ratio=%.3f\n",mode,w,h,old*1000/12,new*1000/12,new/old);free(a);free(b);
    }
#endif
    skipped_only();return 0;
}
