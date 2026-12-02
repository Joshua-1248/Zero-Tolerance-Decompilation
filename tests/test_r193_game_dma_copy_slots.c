/* R193: reconstructed 68000 CTRL port starts a scheduled VRAM Copy. */
#include "native_game_r158.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
static void regw(ZTR158Game *g, unsigned r, unsigned d) {
    zt_r158_io_write(&g->cpu, 0xC00004u, 0x8000u | (r << 8u) | d, 2u);
}
static void cmd(ZTR158Game *g, unsigned code, unsigned addr) {
    zt_r158_io_write(&g->cpu, 0xC00004u,
                     ((code & 3u) << 14u) | (addr & 0x3FFFu), 2u);
    zt_r158_io_write(&g->cpu, 0xC00004u,
                     ((code & 0x3Cu) << 2u) | ((addr >> 14u) & 3u), 2u);
}
int main(void) {
    ZTR158Game *g=calloc(1,sizeof(*g)); assert(g);
    zt_native_menu_vdp_reset(&g->vdp);
    g->cpu.user=g;g->cpu.ram=g->ram;
    g->cpu.irq_at=INT64_MAX;g->cpu.step_limit=UINT64_MAX;
    g->frame_interval_cycles=ZT_R158_NTSC_FRAME_CYCLES;
    zt_r177_game_raster_bind(g);
    zt_native_menu_vdp_fifo_enable(&g->vdp);
    regw(g,1u,0x54u);regw(g,15u,1u);
    g->vdp.vram[0x100u]=0x11u;g->vdp.vram[0x101u]=0x22u;g->vdp.vram[0x102u]=0x33u;
    regw(g,19u,3u);regw(g,20u,0u);
    regw(g,21u,0u);regw(g,22u,1u);regw(g,23u,0xC0u);
    cmd(g,0x30u,0x7000u);
    assert(g->vdp.dma_copy_active && !g->vdp.dma_copy_pending);
    assert(!g->vdp.vram[0x7000u] && !g->vdp.dma_bytes_copy);
    assert(zt_r158_io_read(&g->cpu,0xC00004u,2u)&2u);
    g->cpu.cycles += 100; /* ~700 MCLK, first byte has drained */
    assert(zt_r158_io_read(&g->cpu,0xC00004u,2u)&2u);
    assert(g->vdp.vram[0x7000u]==0x11u && !g->vdp.vram[0x7001u]);
    g->cpu.cycles += 60; /* ~1120 MCLK, second byte has drained */
    assert(zt_r158_io_read(&g->cpu,0xC00004u,2u)&2u);
    assert(g->vdp.vram[0x7001u]==0x22u && !g->vdp.vram[0x7002u]);
    g->cpu.cycles += 50; /* ~1470 MCLK, copy finished */
    assert(!(zt_r158_io_read(&g->cpu,0xC00004u,2u)&2u));
    assert(g->vdp.vram[0x7002u]==0x33u && g->vdp.dma_bytes_copy==3u);
    assert(!g->vdp.dma_copy_active && !g->cpu.fault);
    free(g);
    puts("PASS R193 reconstructed 68000: partial VRAM Copy, DMA Busy and completion through CTRL port");
    return 0;
}
