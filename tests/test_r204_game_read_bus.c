#include "native_game_r158.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
static void cmd(ZTR158Game *g,unsigned code,unsigned a){
    zt_r158_io_write(&g->cpu,0xc00004,((code&3u)<<14u)|(a&0x3fffu),2);
    zt_r158_io_write(&g->cpu,0xc00004,((code&0x3cu)<<2u)|(a>>14u),2);
}
int main(void){
    ZTR158Game *g=calloc(1,sizeof *g);assert(g);
    zt_native_menu_vdp_reset(&g->vdp);g->vdp.reg[1]=0x44;
    g->cpu.user=g;g->cpu.ram=g->ram;g->cpu.irq_at=INT64_MAX;g->cpu.step_limit=UINT64_MAX;
    g->frame_interval_cycles=ZT_R158_NTSC_FRAME_CYCLES;
    zt_r177_game_raster_bind(g);zt_native_menu_vdp_fifo_enable(&g->vdp);
    cmd(g,1,0x100);
    for(unsigned i=0;i<4;i++)zt_r158_io_write(&g->cpu,0xc00000,0xf111+i,2);
    g->vdp.cram[0]=0x02;g->vdp.cram[1]=0x24;
    g->vdp.cram[2]=0x04;g->vdp.cram[3]=0x46;
    cmd(g,8,0);assert(g->vdp.fifo_count==4);
    assert(zt_r158_io_read(&g->cpu,0xc00000,1)==0xf3);
    assert(!g->vdp.fifo_count && g->cpu.cycles>0);
    assert(zt_r158_io_read(&g->cpu,0xc00001,1)==0x57);
    g->vdp.vram[0x400]=0xca;g->vdp.vram[0x401]=0x5d;
    cmd(g,12,0x400);assert(zt_r158_io_read(&g->cpu,0xc00002,2)==0xf15d);
    g->vdp.vsram[0]=0x02;g->vdp.vsram[1]=0xba;
    cmd(g,4,0);assert(zt_r158_io_read(&g->cpu,0xc00000,2)==0xf2ba);
    assert(!g->cpu.fault);free(g);
    puts("PASS R204 playable bus: pending FIFO, CPU byte lanes, CRAM/VSRAM/byte VRAM");
}
