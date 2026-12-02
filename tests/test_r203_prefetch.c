#include "native_menu_vdp.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
static void cmd(ZTNativeMenuVDP *v,unsigned code,unsigned a){
    zt_native_menu_vdp_control(v,(uint16_t)(((code&3u)<<14u)|(a&0x3fffu)));
    zt_native_menu_vdp_control(v,(uint16_t)(((code&0x3cu)<<2u)|(a>>14u)));
}
int main(void){
    ZTNativeMenuVDP *v=calloc(1,sizeof *v);assert(v);
    zt_native_menu_vdp_reset(v);zt_native_menu_vdp_fifo_enable(v);v->reg[1]=0x44;
    cmd(v,1,0x100);for(unsigned i=0;i<4;i++)zt_native_menu_vdp_fifo_write(v,(uint16_t)(0xabcd+i),0);
    uint64_t last=v->fifo_cursor;cmd(v,0,0x100);
    assert(v->fifo_count==4 && v->read_next>last && v->read_deadline>v->read_next);
    uint64_t first=v->read_next,end=v->read_deadline;
    zt_native_menu_vdp_fifo_advance(v,first);assert(!v->fifo_count && v->read_phase==1 && !v->read_valid && v->address==0x100);
    v->vram[0x101]=0x77; /* first byte was already latched */
    zt_native_menu_vdp_fifo_advance(v,end);assert(v->read_valid && v->address==0x102);
    v->vram[0x100]=0x99;
    assert(zt_native_menu_vdp_data_read(v)==0xabcd);
    assert(v->read_pending && v->read_address==0x102);
    assert(zt_native_menu_vdp_data_read(v)==0xabce && v->address==0x104);
    cmd(v,0,0x101);assert(zt_native_menu_vdp_data_read(v)==0x7799);
    cmd(v,8,0);v->cram[0]=0x0e;v->cram[1]=0xee;
    assert(v->read_next==v->read_deadline);assert(zt_native_menu_vdp_data_read(v)==0xafef);
    cmd(v,4,0x50);v->vsram[0]=2;v->vsram[1]=0xba;
    assert(zt_native_menu_vdp_data_read(v)==0xaaba);
    cmd(v,12,0x100);assert(zt_native_menu_vdp_data_read(v)==0xab77);
    cmd(v,0,0x100);zt_native_menu_vdp_fifo_advance(v,v->read_next);assert(v->read_phase==1);
    cmd(v,0,0x104);assert(!v->read_phase && zt_native_menu_vdp_data_read(v)==0xabcf);
    cmd(v,0,0xfffe);v->vram[0xfffe]=0x12;v->vram[0xffff]=0x34;
    assert(zt_native_menu_vdp_data_read(v)==0x1234 && v->address==0);
    free(v);puts("PASS R203 read prefetch: FIFO priority, two-slot latch, CRAM/VSRAM/byte, command cancellation, wrap");
}
