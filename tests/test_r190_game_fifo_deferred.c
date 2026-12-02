/* R190: delayed FIFO effects through the reconstructed 68000 I/O bus. */
#include "native_game_r158.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

static void command(ZTR158Game *g, unsigned code, unsigned address) {
    zt_r158_io_write(&g->cpu,0xC00004u,((code&3u)<<14u)|(address&0x3FFFu),2u);
    zt_r158_io_write(&g->cpu,0xC00004u,((code&0x3Cu)<<2u)|((address>>14u)&3u),2u);
}
int main(void) {
    ZTR158Game *g=calloc(1,sizeof(*g)); assert(g);
    zt_native_menu_vdp_reset(&g->vdp);
    g->vdp.reg[1]=0x44u;
    g->cpu.user=g; g->cpu.ram=g->ram;
    g->cpu.irq_at=INT64_MAX; g->cpu.step_limit=UINT64_MAX;
    g->frame_interval_cycles=ZT_R158_NTSC_FRAME_CYCLES;
    zt_r177_game_raster_bind(g);
    zt_native_menu_vdp_fifo_enable(&g->vdp);
    command(g,1u,0x2800u);
    zt_r158_io_write(&g->cpu,0xC00000u,0xABCDu,2u);
    assert(g->vdp.vram[0x2800u]==0u && g->vdp.fifo_count==1u);
    assert((zt_r158_io_read(&g->cpu,0xC00004u,2u)&0x0200u)==0u);
    command(g,0u,0x2800u); /* CPU read before its earlier write drains */
    /* R203: a read waits for the earlier write and its own prefetch. */
    assert(zt_r158_io_read(&g->cpu,0xC00000u,2u)==0xABCDu);
    assert(g->cpu.cycles>0 && g->vdp.fifo_count==0u);
    g->cpu.cycles+=90;
    command(g,0u,0x2800u);
    assert(zt_r158_io_read(&g->cpu,0xC00000u,2u)==0xABCDu);
    assert(g->vdp.vram[0x2800u]==0xABu && g->vdp.vram[0x2801u]==0xCDu);
    assert(g->vdp.fifo_count==0u);

    /* No initialized audio in this ROM-free fixture: the 68K FIFO clock
     * must still increase monotonically when a new NTSC frame starts. */
    g->vblanks=1u; g->frame_start_cycles=g->cpu.cycles;
    command(g,5u,0x20u);
    zt_r158_io_write(&g->cpu,0xC00000u,0x0123u,2u);
    assert(g->vdp.fifo_count==1u);
    assert(g->vdp.fifo_ready[g->vdp.fifo_head] >= ZT_R164_FRAME_MCLK);
    assert(g->vdp.vsram[0x20u]==0u && g->vdp.vsram[0x21u]==0u);
    g->cpu.cycles+=90;
    (void)zt_r158_io_read(&g->cpu,0xC00004u,2u);
    assert(g->vdp.fifo_count==0u);
    assert(g->vdp.vsram[0x20u]==1u && g->vdp.vsram[0x21u]==0x23u);

    g->vblanks=2u; g->frame_start_cycles=g->cpu.cycles;
    command(g,1u,0x2000u);
    zt_r158_io_write(&g->cpu,0xC00000u,0x4567u,2u);
    assert(g->vdp.fifo_ready[g->vdp.fifo_head] >= 2u*ZT_R164_FRAME_MCLK);
    g->cpu.cycles+=90;
    (void)zt_r158_io_read(&g->cpu,0xC00004u,2u);
    assert(g->vdp.vram[0x2000u]==0x45u && g->vdp.vram[0x2001u]==0x67u);
    free(g);
    puts("PASS R190 reconstructed 68000 FIFO delayed writes and cross-frame clock");
    return 0;
}
