#include "native_menu_vdp.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
static void cmd(ZTNativeMenuVDP *v,unsigned code,unsigned a){
    zt_native_menu_vdp_control(v,(uint16_t)(((code&3u)<<14u)|(a&0x3fffu)));
    zt_native_menu_vdp_control(v,(uint16_t)(((code&0x3cu)<<2u)|(a>>14u)));
}
static void put(ZTNativeMenuVDP *v,uint16_t w){
    if(v->fifo_timed) zt_native_menu_vdp_fifo_write(v,w,v->fifo_now);
    else zt_native_menu_vdp_data_write(v,w);
}
static uint16_t source(void *user,uint32_t a){(void)user;return (uint16_t)(0xe100u+a);}
static void check(int timed){
    ZTNativeMenuVDP *v=calloc(1,sizeof *v);assert(v);
    zt_native_menu_vdp_reset(v);if(timed)zt_native_menu_vdp_fifo_enable(v);
    cmd(v,1,0x100);put(v,0xf111);put(v,0x8000);put(v,0x1200);put(v,0x3400);
    assert(v->fifo_index==0);
    v->cram[0]=0xff;v->cram[1]=0xff; /* only 9 color bits physically exist */
    cmd(v,8,0);assert(zt_native_menu_vdp_data_read(v)==0xffff);
    v->cram[2]=0xf1;v->cram[3]=0x11;
    cmd(v,8,2);assert(zt_native_menu_vdp_data_read(v)==0xf111);
    v->vsram[0]=0x02;v->vsram[1]=0xba;
    cmd(v,4,0x50);assert(zt_native_menu_vdp_data_read(v)==0xf2ba);
    v->vram[0x400]=0xca;v->vram[0x401]=0x5d;
    cmd(v,12,0x400);assert(zt_native_menu_vdp_data_read(v)==0xf15d);
    cmd(v,12,0x401);assert(zt_native_menu_vdp_data_read(v)==0xf1ca);
    cmd(v,1,0x200);put(v,0xabcd);assert(v->fifo_index==1);
    cmd(v,8,2);assert(zt_native_menu_vdp_data_read(v)==0x8000);
    cmd(v,0,0x400);assert(zt_native_menu_vdp_data_read(v)==0xca5d);
    if(timed){
        cmd(v,12,0x400);zt_native_menu_vdp_fifo_advance(v,v->read_deadline);
        assert(v->read_valid && v->read_latch==0x805d);
        v->fifo_data[1]=0x7700; /* inspect snapshot semantics independent of new commands */
        assert(zt_native_menu_vdp_data_read(v)==0x805d);
        assert(zt_native_menu_vdp_data_read(v)==0x7700);
    }
    zt_native_menu_vdp_reset(v);if(timed)zt_native_menu_vdp_fifo_enable(v);
    v->reg[1]=0x14;v->reg[19]=5;v->reg[23]=0;
    cmd(v,0x21,0x1000);assert(v->dma_68k_pending);
    if(timed){uint64_t end=zt_native_menu_vdp_dma_68k_start(v,source,NULL,0);zt_native_menu_vdp_fifo_advance(v,end);}
    else assert(!zt_native_menu_vdp_dma_68k(v,source,NULL));
    assert(v->fifo_index==1 && v->fifo_data[1]==0xe102 && v->fifo_data[0]==0xe108);
    cmd(v,12,0x1000);assert(zt_native_menu_vdp_data_read(v)==0xe100);
    zt_native_menu_vdp_reset(v);cmd(v,12,0);assert(zt_native_menu_vdp_data_read(v)==0);
    free(v);
}
int main(void){check(0);check(1);puts("PASS R204 read bus: 9/11/8-bit masks, ring rotation, snapshot, reset, source DMA history");}
