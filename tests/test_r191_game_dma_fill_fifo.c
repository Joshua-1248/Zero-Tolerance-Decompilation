/* R191: the playable reconstructed 68000 I/O path must not commit
 * DMA Fill before the seed's VDP FIFO drain. No retail ROM required. */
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
    cmd(g, 1u, 0x4000u);
    zt_r158_io_write(&g->cpu, 0xC00000u, 0x1122u, 2u);
    regw(g, 19u, 2u); regw(g, 20u, 0u);
    regw(g, 21u, 0u); regw(g, 22u, 0u); regw(g, 23u, 0x80u);
    cmd(g, 0x21u, 0x4000u);
    zt_r158_io_write(&g->cpu, 0xC00000u, 0xAABBu, 2u);
    assert(g->vdp.fifo_count == 2u && g->vdp.fifo_fill_inflight == 1u);
    assert(g->vdp.vram[0x4000u] == 0u && g->vdp.dma_bytes_fill == 0u);
    assert(zt_r158_io_read(&g->cpu, 0xC00004u, 2u) & 0x0002u);

    /* 90 CPU cycles exceed the first 510-master-clock write, but are
     * short of the Fill seed's 970-master-clock drain. */
    g->cpu.cycles += 90;
    assert(zt_r158_io_read(&g->cpu, 0xC00004u, 2u) & 0x0002u);
    assert(g->vdp.vram[0x4000u] == 0x11u && g->vdp.vram[0x4001u] == 0x22u);
    assert(g->vdp.dma_bytes_fill == 0u && g->vdp.fifo_fill_inflight == 1u);

    g->cpu.cycles += 90;
    assert((zt_r158_io_read(&g->cpu, 0xC00004u, 2u) & 0x0002u) != 0u);
    assert(g->vdp.vram[0x4000u] == 0xBBu && g->vdp.vram[0x4001u] == 0xAAu);
    assert(g->vdp.vram[0x4003u] == 0xAAu && g->vdp.vram[0x4005u] == 0u);
    assert(g->vdp.dma_bytes_fill == 1u && g->vdp.fifo_count == 0u);
    g->cpu.cycles += 60;
    assert((zt_r158_io_read(&g->cpu, 0xC00004u, 2u) & 0x0002u) == 0u);
    assert(g->vdp.vram[0x4005u] == 0xAAu && g->vdp.dma_bytes_fill == 2u);
    assert(!g->cpu.fault);
    free(g);
    puts("PASS R191 reconstructed 68000: FIFO-drained DMA Fill ordering and busy flag");
    return 0;
}
