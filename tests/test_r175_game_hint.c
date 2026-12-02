#include "native_game_r158.h"
#include "native_vdp_beam_r172.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

static unsigned cycle_for_line(unsigned target) {
    /* R172 synthetic beam is intentionally approximate; use its actual
     * mapping instead of embedding a separate timing assumption here. */
    for (unsigned cycle = 0u; cycle < ZT_R158_NTSC_FRAME_CYCLES; ++cycle) {
        ZTR172Beam b = zt_r172_beam(cycle, ZT_R158_NTSC_FRAME_CYCLES, 0x44u, 0u);
        if (b.raster == target && b.h_mclk < 300u) return cycle;
    }
    assert(0 && "target scanline missing from R172 beam");
    return 0u;
}

int main(void) {
    ZTR158Game *g = calloc(1, sizeof(*g));
    assert(g);
    zt_native_menu_vdp_reset(&g->vdp);
    g->cpu.user = g;
    g->frame_interval_cycles = ZT_R158_NTSC_FRAME_CYCLES;
    g->vdp.reg[1] = 0x44u;
    g->vdp.reg[10] = 2u;
    zt_native_menu_vdp_vblank(&g->vdp);
    zt_native_menu_vdp_hint_ack(&g->vdp);
    g->cpu.cycles = (int64_t)cycle_for_line(1u);
    (void)zt_r158_io_read(&g->cpu, 0xC00008u, 2u);
    assert(g->vdp.hint_next_line == 2u && !g->vdp.hint_pending);
    g->cpu.cycles = (int64_t)cycle_for_line(2u);
    (void)zt_r158_io_read(&g->cpu, 0xC00004u, 2u);
    assert(g->vdp.hint_next_line == 3u && g->vdp.hint_pending);
    unsigned n = g->vdp.hint_occurrences;
    (void)zt_r158_io_read(&g->cpu, 0xC00005u, 1u);
    assert(g->vdp.hint_occurrences == n && g->vdp.hint_pending);
    zt_native_menu_vdp_hint_ack(&g->vdp);
    g->cpu.cycles = (int64_t)cycle_for_line(3u);
    zt_r158_io_write(&g->cpu, 0xC00004u, 0x8A04u, 2u);
    assert(g->vdp.hint_counter == 1u && g->vdp.reg[10] == 4u);
    g->cpu.cycles = (int64_t)cycle_for_line(4u);
    (void)zt_r158_io_read(&g->cpu, 0xC00008u, 2u);
    assert(g->vdp.hint_counter == 0u && !g->vdp.hint_pending);
    g->cpu.cycles = (int64_t)cycle_for_line(5u);
    (void)zt_r158_io_read(&g->cpu, 0xC00008u, 2u);
    assert(g->vdp.hint_pending && g->vdp.hint_counter == 4u);
    free(g);
    puts("PASS R175 original 68000 port synchronizes H-INT counter with visible scanlines");
    return 0;
}
