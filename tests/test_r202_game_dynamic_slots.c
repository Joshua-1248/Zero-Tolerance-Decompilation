/* R202: CPU CTRL writes retime at the real adapter's sampled clock. */
#include "native_game_r158.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
static void regw(ZTR158Game *g, unsigned r, unsigned d) {
    zt_r158_io_write(&g->cpu, 0xc00004u, 0x8000u | (r << 8u) | d, 2u);
}
static void cmd(ZTR158Game *g, unsigned code, unsigned addr) {
    zt_r158_io_write(&g->cpu, 0xc00004u, ((code & 3u) << 14u) | (addr & 0x3fffu), 2u);
    zt_r158_io_write(&g->cpu, 0xc00004u, ((code & 0x3cu) << 2u) | (addr >> 14u), 2u);
}
int main(void) {
    ZTR158Game *g = calloc(1, sizeof(*g)); assert(g);
    zt_native_menu_vdp_reset(&g->vdp);
    g->cpu.user = g; g->cpu.ram = g->ram;
    g->cpu.irq_at = INT64_MAX; g->cpu.step_limit = UINT64_MAX;
    g->frame_interval_cycles = ZT_R158_NTSC_FRAME_CYCLES;
    zt_r177_game_raster_bind(g);
    zt_native_menu_vdp_fifo_enable(&g->vdp);
    g->vdp.fifo_vblank_origin = 1u;
    g->cpu.cycles = 20000; /* after the initial VBlank, on an active line */
    regw(g, 1, 0x14); regw(g, 15, 1);
    for (unsigned i = 0; i < 100; ++i) g->vdp.vram[0x100+i] = (uint8_t)(i+1);
    regw(g, 19, 100); regw(g, 20, 0); regw(g, 21, 0); regw(g, 22, 1); regw(g, 23, 0xc0);
    cmd(g, 0x30, 0x2000); cmd(g, 1, 0x3000);
    zt_r158_io_write(&g->cpu, 0xc00000u, 0x1234u, 2u);
    uint64_t old = g->vdp.fifo_ready[g->vdp.fifo_head];
    g->cpu.cycles += 14;
    regw(g, 1, 0x54);
    uint64_t now = (uint64_t)zt_r164_now_mclk(g);
    assert(g->vdp.dma_bytes_copy > 0 && g->vdp.dma_copy_active);
    assert(g->vdp.fifo_ready[g->vdp.fifo_head] > old);
    assert(g->vdp.dma_copy_ready > now);
    uint64_t changed = g->vdp.fifo_ready[g->vdp.fifo_head];
    regw(g, 7, 5); /* backdrop alone does not change the slot calendar */
    assert(g->vdp.fifo_ready[g->vdp.fifo_head] == changed);
    zt_native_menu_vdp_fifo_advance(&g->vdp, old);
    assert(g->vdp.dma_copy_active && g->vdp.fifo_count == 1 && !g->vdp.vram[0x3000]);
    zt_native_menu_vdp_fifo_advance(&g->vdp, changed);
    assert(!g->vdp.dma_copy_active && !g->vdp.fifo_count);
    assert(g->vdp.vram[0x3000] == 0x12 && g->vdp.vram[0x3001] == 0x34);
    assert(g->vdp.dma_bytes_copy == 100 && !g->cpu.fault);
    free(g);
    puts("PASS R202 playable CTRL mode change: elapsed clock, no DMA overtake, unrelated register stability");
    return 0;
}
