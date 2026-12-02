/* R178: Sprite status follows CPU raster time, not delayed host rendering
 * or a first VDP status read after sprite RAM has been modified. */
#include "native_game_r158.h"
#include "native_vdp_beam_r172.h"
#include <assert.h>
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void be16(uint8_t *ram, unsigned at, unsigned val) {
    ram[at & 65535u] = (uint8_t)(val >> 8u);
    ram[(at + 1u) & 65535u] = (uint8_t)val;
}
static void sprite(ZTNativeMenuVDP *v, unsigned id, unsigned y,
                   unsigned x, unsigned link, unsigned tile) {
    unsigned at = 0xe000u + id * 8u;
    be16(v->vram, at, 128u + y);
    v->vram[at + 2u] = 0;
    v->vram[at + 3u] = (uint8_t)link;
    be16(v->vram, at + 4u, tile);
    be16(v->vram, at + 6u, 128u + x);
}
static int64_t at_line(unsigned line) {
    /* Same R172 beam clock used by the playable CPU adapter. */
    for (int64_t cycles = 1; cycles < ZT_R158_NTSC_FRAME_CYCLES; cycles++) {
        ZTR172Beam beam = zt_r172_beam(cycles, ZT_R158_NTSC_FRAME_CYCLES,
                                       0x44u, 0u);
        if (beam.raster == line && beam.h_mclk >= 80u && beam.h_mclk < 120u)
            return cycles;
    }
    abort();
}
static void step_to(ZTR158Game *g, int64_t cycle) {
    assert(cycle > g->cpu.cycles);
    STEP(&g->cpu, 0x1234u, cycle - g->cpu.cycles);
    assert(!g->cpu.fault);
}
int main(void) {
    ZTR158Game *g = (ZTR158Game *)calloc(1, sizeof(*g));
    assert(g);
    zt_native_menu_vdp_reset(&g->vdp);
    g->vdp.reg[5] = 0x70u;  /* SAT at E000 */
    g->vdp.reg[1] = 0x44u;  /* 224-line active display */
    g->frame_interval_cycles = ZT_R158_NTSC_FRAME_CYCLES;
    g->cpu.irq_at = INT64_MAX;
    g->cpu.step_limit = UINT64_MAX;
    memset(g->vdp.vram + 32u, 0x11, 32u); /* tile 1, opaque */
    sprite(&g->vdp, 0, 20, 10, 1, 1);
    sprite(&g->vdp, 1, 20, 14, 0, 1);
    zt_r177_game_raster_bind(g);
    /* Advance CPU without a single VDP I/O read/write or host frame. */
    step_to(g, at_line(25u));
    assert(g->vdp.sprite_next_line >= 25u);
    assert(g->vdp.sprite_collision);
    /* Clear tiles after the collision occurred. A *deferred* scan would
     * miss the original event and fail the status read below. */
    /* The retail 68000 writes through its VDP data/control ports. */
    zt_r158_io_write(&g->cpu, 0xC00004u, 0x4020u, 2u); /* VRAM $0020 */
    zt_r158_io_write(&g->cpu, 0xC00004u, 0x0000u, 2u);
    for (unsigned i = 0u; i < 16u; ++i)
        zt_r158_io_write(&g->cpu, 0xC00000u, 0u, 2u);
    assert(g->vdp.vram[32u] == 0u);
    assert(zt_r158_io_read(&g->cpu, 0xC00005u, 1u) & 0x20u);
    assert(!(zt_r158_io_read(&g->cpu, 0xC00005u, 1u) & 0x20u));
    step_to(g, at_line(30u));
    assert(!(zt_r158_io_read(&g->cpu, 0xC00005u, 1u) & 0x20u));
    /* Host-only renders must not mutate sprite-event state. */
    uint32_t rgba[64];
    unsigned line_before = g->vdp.sprite_next_line;
    for (unsigned i = 0u; i < 5u; ++i)
        assert(zt_native_menu_vdp_frame(&g->vdp, rgba, 8u, 8u, 8u) == 0);
    assert(g->vdp.sprite_next_line == line_before);
    free(g);

    /* Blanked scanlines must not be scanned retroactively when the display
     * is switched back on midframe.  Earlier events never happened. */
    g = (ZTR158Game *)calloc(1, sizeof(*g));
    assert(g);
    zt_native_menu_vdp_reset(&g->vdp);
    g->vdp.reg[5] = 0x70u;
    g->vdp.reg[1] = 0x04u; /* Mode 5, display disabled */
    g->frame_interval_cycles = ZT_R158_NTSC_FRAME_CYCLES;
    g->cpu.irq_at = INT64_MAX;
    g->cpu.step_limit = UINT64_MAX;
    memset(g->vdp.vram + 32u, 0x11, 32u);
    sprite(&g->vdp, 0, 20, 10, 1, 1);
    sprite(&g->vdp, 1, 20, 14, 0, 1);
    zt_r177_game_raster_bind(g);
    step_to(g, at_line(32u));
    assert(g->vdp.sprite_next_line >= 32u);
    assert(!g->vdp.sprite_collision);
    /* Write VDP register 1 via the original 68000 control port. */
    zt_r158_io_write(&g->cpu, 0xC00004u, 0x8144u, 2u);
    step_to(g, at_line(35u));
    assert(!(zt_r158_io_read(&g->cpu, 0xC00005u, 1u) & 0x20u));
    free(g);

    /* The hardware's 16-sprite H32 scanline budget is also CPU-clocked,
     * independently of status reads. No two sprite images overlap. */
    g = (ZTR158Game *)calloc(1, sizeof(*g));
    assert(g);
    zt_native_menu_vdp_reset(&g->vdp);
    g->vdp.reg[5] = 0x70u;
    g->vdp.reg[1] = 0x44u;
    g->frame_interval_cycles = ZT_R158_NTSC_FRAME_CYCLES;
    g->cpu.irq_at = INT64_MAX;
    g->cpu.step_limit = UINT64_MAX;
    memset(g->vdp.vram + 32u, 0x11, 32u);
    for (unsigned i = 0u; i < 17u; ++i)
        sprite(&g->vdp, i, 40u, 10u + 8u * i, i == 16u ? 0u : i + 1u, 1u);
    zt_r177_game_raster_bind(g);
    step_to(g, at_line(50u));
    assert(g->vdp.sprite_overflow);
    assert(!g->vdp.sprite_collision);
    /* Clearing the sprite table after line 40 cannot undo the event. */
    memset(g->vdp.vram + 0xe000u, 0, 17u * 8u);
    assert(zt_r158_io_read(&g->cpu, 0xC00005u, 1u) & 0x40u);
    assert(!(zt_r158_io_read(&g->cpu, 0xC00005u, 1u) & 0x40u));
    free(g);
    puts("PASS R178 CPU-time sprite flags: no-port collision/overflow, post-event VRAM writes, disabled scanlines, read-to-clear, host-frame independence");
    return 0;
}
