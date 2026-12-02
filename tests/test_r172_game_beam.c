#include "native_game_r158.h"
#include "native_vdp_beam_r172.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

static void check_io(ZTR158Game *g) {
    ZTR172Beam b=zt_r172_beam(g->cpu.cycles-g->frame_start_cycles,
                                 g->frame_interval_cycles,
                                 g->vdp.reg[1],g->vdp.reg[12]);
    uint16_t hv=(uint16_t)zt_r158_io_read(&g->cpu,0xC00008u,2u);
    uint16_t st=(uint16_t)zt_r158_io_read(&g->cpu,0xC00004u,2u);
    assert(hv==((uint16_t)b.v<<8u|b.h));
    assert((st & 0x0cu)==(unsigned)((b.vblank?8u:0u)|(b.hblank?4u:0u)));
    assert(zt_r158_io_read(&g->cpu,0xC00008u,1u)==b.v);
    assert(zt_r158_io_read(&g->cpu,0xC00009u,1u)==b.h);
}
int main(void) {
    ZTR158Game *g=calloc(1,sizeof *g);
    assert(g);
    zt_native_menu_vdp_reset(&g->vdp);
    g->cpu.user=g;
    g->frame_interval_cycles=128005u;
    g->frame_start_cycles=2000u;
    for(unsigned mode=0;mode<2u;++mode) {
        g->vdp.reg[12]=(uint8_t)mode;
        for(unsigned i=0;i<128005u;i+=37u) {
            g->cpu.cycles=2000u+i;
            check_io(g);
        }
    }
    /* The host's optional frame-budget control doesn't move H/V logic. */
    g->vdp.reg[12]=1u;
    g->frame_interval_cycles=150000u;
    g->cpu.cycles=2000u+44000u;
    check_io(g);
    free(g);
    puts("PASS R172 playable 68000 HV counter/status ports with NTSC timing");
    return 0;
}
