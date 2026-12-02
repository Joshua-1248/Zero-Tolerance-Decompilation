/* R192: original reconstructed 68000 port observes partial DMA Fill. */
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
    ZTR158Game *g = calloc(1, sizeof(*g)); assert(g);
    zt_native_menu_vdp_reset(&g->vdp);
    g->cpu.user = g; g->cpu.ram = g->ram;
    g->cpu.irq_at = INT64_MAX; g->cpu.step_limit = UINT64_MAX;
    g->frame_interval_cycles = ZT_R158_NTSC_FRAME_CYCLES;
    zt_r177_game_raster_bind(g);
    zt_native_menu_vdp_fifo_enable(&g->vdp);
    regw(g, 1u, 0x54u); regw(g, 15u, 2u);
    regw(g, 19u, 3u); regw(g, 20u, 0u);
    regw(g, 21u, 0u); regw(g, 22u, 0u); regw(g, 23u, 0x80u);
    cmd(g, 0x21u, 0x5000u);
    zt_r158_io_write(&g->cpu, 0xC00000u, 0x1234u, 2u);
    assert(!g->vdp.dma_bytes_fill && !g->vdp.vram[0x5000u]);
    g->cpu.cycles += 100; /* ~700 MCLK: seed complete, no fill bytes */
    assert(zt_r158_io_read(&g->cpu, 0xC00004u, 2u) & 2u);
    assert(g->vdp.vram[0x5000u] == 0x34u);
    assert(!g->vdp.vram[0x5003u] && !g->vdp.dma_bytes_fill);
    g->cpu.cycles += 20; /* ~840 MCLK: first DMA byte */
    assert(zt_r158_io_read(&g->cpu, 0xC00004u, 2u) & 2u);
    assert(g->vdp.vram[0x5003u] == 0x12u && g->vdp.dma_bytes_fill == 1u);
    assert(!g->vdp.vram[0x5005u]);
    g->cpu.cycles += 60; /* ~1260 MCLK: full 3-byte fill done */
    assert(!(zt_r158_io_read(&g->cpu, 0xC00004u, 2u) & 2u));
    assert(g->vdp.vram[0x5005u] == 0x12u && g->vdp.vram[0x5007u] == 0x12u);
    assert(g->vdp.dma_bytes_fill == 3u && !g->vdp.fifo_fill_inflight);
    assert(!g->cpu.fault);
    free(g);
    puts("PASS R192 reconstructed 68000: partial FIFO-driven DMA Fill, busy and completion");
    return 0;
}
