#define _POSIX_C_SOURCE 200809L
#include "native_menu_vdp.h"
#include "native_vdp_beam_r172.h"
#include <assert.h>
#include <stdio.h>
#include <time.h>
static uint16_t source(void *u,uint32_t address){(void)u;return (uint16_t)(address^0x5a5au);}
static double now(void){struct timespec t;assert(!clock_gettime(CLOCK_MONOTONIC,&t));return t.tv_sec+t.tv_nsec/1e9;}
int main(void){
    static ZTNativeMenuVDP v;uint64_t sum=0,clock=0;
    zt_native_menu_vdp_reset(&v);zt_native_menu_vdp_fifo_enable(&v);
    v.fifo_vblank_origin=1;v.reg[1]=0x74;v.reg[12]=1;v.reg[15]=2;
    double t=now();
    for(unsigned i=0;i<240;i++){
        v.reg[19]=0;v.reg[20]=10;v.reg[21]=0x93;v.reg[22]=0x9c;v.reg[23]=0x7f;
        v.dma_68k_pending=1;v.command=0x21;v.address=(uint16_t)(32u+(i&1u)*5120u);
        uint64_t end=zt_native_menu_vdp_dma_68k_start(&v,source,NULL,clock);
        zt_native_menu_vdp_fifo_advance(&v,end);
        assert(!v.dma_68k_active&&end>clock&&end<clock+ZT_R172_FRAME_MCLK);
        sum+=end-clock;clock+=ZT_R172_FRAME_MCLK;
    }
    uint32_t hash=2166136261u;for(unsigned i=0;i<sizeof v.vram;i++)hash=(hash^v.vram[i])*16777619u;
    printf("240 x 2560-word VBlank DMA: %.3f ms total, %u words, %llu virtual MCLK, VRAM %08x\n",(now()-t)*1000,v.dma_words_68k,(unsigned long long)sum,hash);
}
