#define _POSIX_C_SOURCE 200809L
#include <assert.h>
#include <stdio.h>
#include <time.h>
#include "../src/native_menu_vdp.c"
/* Old R212 scan, kept only as a differential oracle. */
static uint64_t old_next(const ZTNativeMenuVDP *v,uint64_t clock,unsigned refresh){
    unsigned h40=v->reg[12]&1u,n=h40?204u:166u, lost=refresh?(h40?6u:5u):0u;
    const uint16_t *slots=h40?zt_fifo_h40_slots:zt_fifo_h32_slots;
    uint64_t pos=clock%ZT_R172_FRAME_MCLK;
    if(v->fifo_vblank_origin)pos=(pos+zt_r172_raster_origin(v->reg[12]))%ZT_R172_FRAME_MCLK;
    unsigned line=(unsigned)(pos/3420u),off=(unsigned)(pos%3420u),visible=v->reg[1]&8u?240u:224u;
    for(;;){
        if(line%262u<visible && (v->reg[1]&0x40u)){
            for(unsigned i=0;i<(h40?18u:16u);i++)if(slots[i]>off)return clock+slots[i]-off;
        }else for(unsigned i=0;i<n;i++){
            if(lost && (2u*i*lost+n)/(2u*n)!=(2u*(i+1u)*lost+n)/(2u*n))continue;
            unsigned slot=(i+1u)*3420u/(n+1u);
            if(slot>off)return clock+slot-off;
        }
        clock+=3420u-off;++line;off=0u;
    }
}
static double now(void){struct timespec t;assert(!clock_gettime(CLOCK_MONOTONIC,&t));return t.tv_sec+t.tv_nsec/1e9;}
int main(void){
    static ZTNativeMenuVDP v;uint64_t checks=0;
    for(unsigned h=0;h<2;h++)for(unsigned display=0;display<2;display++)for(unsigned vis=0;vis<2;vis++)for(unsigned origin=0;origin<2;origin++)for(unsigned refresh=0;refresh<2;refresh++){
        v.reg[12]=h;v.reg[1]=(display?0x40u:0u)|(vis?8u:0u);v.fifo_vblank_origin=origin;
        unsigned lines[]={0,1,223,224,239,240,261};
        for(unsigned l=0;l<sizeof lines/sizeof *lines;l++)for(unsigned off=0;off<3420;off++){
            uint64_t clock=1000u*ZT_R172_FRAME_MCLK+lines[l]*3420u+off;
            if(origin)clock-=zt_r172_raster_origin(v.reg[12]);
            assert(zt_fifo_next_slot_kind(&v,clock,refresh)==old_next(&v,clock,refresh));checks++;
        }
    }
    printf("PASS R213 %llu exact slot comparisons, all horizontal clocks at selected active/blank/frame boundaries\n",(unsigned long long)checks);
    v.reg[1]=0;v.reg[12]=1;v.fifo_vblank_origin=1;
    uint64_t a=0,b=0;double t=now();
    for(unsigned i=0;i<2000000u;i++)a=old_next(&v,a,1);
    double old=now()-t;t=now();
    for(unsigned i=0;i<2000000u;i++)b=zt_fifo_next_slot_kind(&v,b,1);
    double fast=now()-t;assert(a==b);
    printf("PASS R213 slot benchmark 2M accesses old %.3f ms new %.3f ms ratio %.2fx identical endpoint %llu\n",old*1000,fast*1000,old/fast,(unsigned long long)a);
}
