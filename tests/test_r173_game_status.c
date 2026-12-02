#include "native_game_r158.h"
#include <assert.h>
#include <stdlib.h>
#include <stdio.h>
int main(void) {
    ZTR158Game *g=calloc(1,sizeof *g);
    assert(g);
    zt_native_menu_vdp_reset(&g->vdp);
    g->cpu.user = g;
    g->frame_interval_cycles = ZT_R158_NTSC_FRAME_CYCLES;
    g->frame_start_cycles = 0;
    g->cpu.cycles = 40;
    /* Simulate hardware VINT with IRQ disabled, via shared VDP event API. */
    g->vdp.reg[1] = 0;
    zt_native_menu_vdp_vblank(&g->vdp);
    assert(zt_r158_io_read(&g->cpu,0xC00005u,1u) & 0x80u);
    assert(zt_r158_io_read(&g->cpu,0xC00005u,1u) & 0x80u);
    /* A high-byte status read must NOT clear the 68000 VINT flag. */
    zt_native_menu_vdp_vblank(&g->vdp);
    assert((zt_r158_io_read(&g->cpu,0xC00004u,1u) & 0x36u)==0x36u);
    assert(zt_r158_io_read(&g->cpu,0xC00004u,2u) & 0x80u);
    g->vdp.reg[12] = 0x02u;
    zt_native_menu_vdp_vblank(&g->vdp);
    assert((zt_r158_io_read(&g->cpu,0xC00006u,2u) & 0x90u)==0x90u);
    assert((zt_r158_io_read(&g->cpu,0xC00006u,2u) & 0x90u)==0x90u);
    zt_native_menu_vdp_vint_ack(&g->vdp);
    assert((zt_r158_io_read(&g->cpu,0xC00006u,2u) & 0x90u)==0x10u);
    free(g);
    puts("PASS R173 original 68000 VDP status lanes, occurrence and field state");
    return 0;
}
