/* R177 ROM-independent 68000 instruction-boundary raster synchronization.
 * The VDP's level-4 request is NOT delivered to a fabricated handler. */
#include "native_game_r158.h"
#include "native_vdp_beam_r172.h"
#include <assert.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void advance(ZTCpu *cpu, int64_t target) {
    assert(target > cpu->cycles);
    assert(target - cpu->cycles < INT_MAX);
    /* Exercise the same STEP macro as the generated original ROM functions. */
    STEP(cpu, 0x1234u, target - cpu->cycles);
}

static int64_t first_cycle_of_line(unsigned target) {
    for (int64_t cycle = 1; cycle < ZT_R158_NTSC_FRAME_CYCLES; ++cycle) {
        ZTR172Beam beam = zt_r172_beam(cycle, ZT_R158_NTSC_FRAME_CYCLES,
                                         0x44u, 0u);
        if (beam.raster == target && beam.h_mclk >= 80u && beam.h_mclk < 120u)
            return cycle;
    }
    assert(0 && "requested scanline was not reached");
    return -1;
}

int main(void) {
    ZTR158Game *g = calloc(1, sizeof(*g));
    assert(g);
    zt_native_menu_vdp_reset(&g->vdp);
    g->vdp.reg[0] = 0x10u; /* enable H-INT */
    g->vdp.reg[1] = 0x44u; /* 224-line visible display */
    g->vdp.reg[10] = 2u;  /* request on every third visible scanline */
    zt_native_menu_vdp_vblank(&g->vdp);
    zt_native_menu_vdp_hint_ack(&g->vdp);
    g->vdp.hint_occurrences = 0u; /* start accounting at new frame */
    g->frame_interval_cycles = ZT_R158_NTSC_FRAME_CYCLES;
    g->cpu.irq_at = INT64_MAX;
    g->cpu.step_limit = UINT64_MAX;
    zt_r177_game_raster_bind(g);
    assert(g->cpu.raster_hook != NULL);

    /* No VDP I/O calls in this sequence: only original 68000 instructions. */
    advance(&g->cpu, first_cycle_of_line(0u));
    assert(g->vdp.hint_next_line == 1u && g->vdp.hint_counter == 1u);
    advance(&g->cpu, first_cycle_of_line(1u));
    assert(g->vdp.hint_next_line == 2u && g->vdp.hint_counter == 0u);
    assert(g->vdp.hint_pending == 0u);
    advance(&g->cpu, first_cycle_of_line(2u));
    assert(g->vdp.hint_next_line == 3u);
    assert(g->vdp.hint_pending == 1u && g->vdp.hint_occurrences == 1u);
    assert(zt_native_menu_vdp_hint_irq(&g->vdp));

    /* Pending remains latched independent of the register-0 IRQ enable. */
    g->vdp.reg[0] = 0;
    assert(g->vdp.hint_pending && !zt_native_menu_vdp_hint_irq(&g->vdp));
    g->vdp.reg[0] = 0x10u;
    zt_native_menu_vdp_hint_ack(&g->vdp);
    assert(!g->vdp.hint_pending);

    /* Extra host presentation does not advance the original VDP clock. */
    uint16_t previous_line = g->vdp.hint_next_line;
    uint32_t previous_events = g->vdp.hint_occurrences;
    uint32_t pixels[64];
    for (unsigned i = 0; i < 5u; ++i)
        assert(zt_native_menu_vdp_frame(&g->vdp, pixels, 8u, 8u, 8u) == 0);
    assert(g->vdp.hint_next_line == previous_line &&
           g->vdp.hint_occurrences == previous_events);

    advance(&g->cpu, first_cycle_of_line(5u));
    assert(g->vdp.hint_next_line == 6u);
    assert(g->vdp.hint_occurrences == 2u && g->vdp.hint_pending);
    zt_native_menu_vdp_hint_ack(&g->vdp);

    /* An instruction covering more than one nominal scanline must catch up
     * without duplicating or losing H-INT countdown events. */
    advance(&g->cpu, first_cycle_of_line(16u));
    assert(g->vdp.hint_next_line == 17u);
    assert(g->vdp.hint_occurrences == 5u);
    assert(g->vdp.hint_pending);
    assert(!g->cpu.fault);
    free(g);
    puts("PASS R177 original CPU-time raster: no-port H-INT, masking, host-frame independence, catch-up");
    return 0;
}
