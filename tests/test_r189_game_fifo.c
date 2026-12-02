/* R189 playable 68000 I/O bus wait-state integration, ROM independent. */
#include "native_game_r158.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
int main(void) {
    ZTR158Game *g=calloc(1,sizeof(*g)); assert(g);
    zt_native_menu_vdp_reset(&g->vdp);
    g->vdp.reg[1]=0x44u;
    g->cpu.user=g; g->cpu.ram=g->ram;
    g->cpu.irq_at=INT64_MAX; g->cpu.step_limit=UINT64_MAX;
    g->frame_interval_cycles=ZT_R158_NTSC_FRAME_CYCLES;
    zt_r177_game_raster_bind(g);
    zt_native_menu_vdp_fifo_enable(&g->vdp);
    zt_r158_io_write(&g->cpu,0xC00004u,0x4000u,2u);
    zt_r158_io_write(&g->cpu,0xC00004u,0x0000u,2u);
    for(unsigned i=0;i<4u;i++) zt_r158_io_write(&g->cpu,0xC00000u,0x1000u+i,2u);
    assert(g->cpu.cycles==0);
    assert(zt_r158_io_read(&g->cpu,0xC00004u,2u)&0x0100u);
    zt_r158_io_write(&g->cpu,0xC00000u,0x1234u,2u);
    assert(g->cpu.cycles>=70 && g->cpu.cycles<=77);
    assert(g->vdp.fifo_stalls==1u && !g->cpu.fault);
    /* Reading status does not discard pending writes. */
    assert(zt_r158_io_read(&g->cpu,0xC00004u,2u)&0x0100u);
    g->cpu.cycles+=200;
    assert((zt_r158_io_read(&g->cpu,0xC00004u,2u)&0x0100u)==0u);
    /* R190: fifth DATA word is accepted after the wait but its memory
     * write must still wait for the following VDP access slots. */
    assert(g->vdp.vram[0]==0x10u && g->vdp.vram[8]==0u);
    g->cpu.cycles+=200;
    (void)zt_r158_io_read(&g->cpu,0xC00004u,2u);
    assert(g->vdp.vram[8]==0x12u);
    free(g);
    puts("PASS R189 68000 I/O fifth-write waits on FIFO, status follows CPU time");
    return 0;
}
