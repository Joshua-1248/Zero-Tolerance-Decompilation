/* Check R170 control/status changes on the *playable* CPU I/O adapter. */
#include "native_game_r158.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    ZTR158Game *g = calloc(1,sizeof(*g));
    assert(g);
    zt_native_menu_vdp_reset(&g->vdp);
    g->cpu.user = g;
    g->cpu.ram = g->ram;
    g->cpu.irq_at = INT64_MAX;
    g->cpu.step_limit = UINT64_MAX;
    /* Set a complete VRAM write command to $E000. */
    zt_r158_io_write(&g->cpu,0xC00004u,0x6000u,2u);
    zt_r158_io_write(&g->cpu,0xC00004u,3u,2u);
    assert(g->vdp.command==1u && g->vdp.address==0xE000u);
    /* An interrupted first half changes low address bits even after status. */
    zt_r158_io_write(&g->cpu,0xC00004u,0x6050u,2u);
    assert(g->vdp.pending && g->vdp.address==0xE050u);
    uint16_t st=(uint16_t)zt_r158_io_read(&g->cpu,0xC00004u,2u);
    assert((st & 0x3600u)==0x3600u && !g->vdp.pending);
    zt_r158_io_write(&g->cpu,0xC00000u,0x1234u,2u);
    assert(g->vdp.vram[0xE050u]==0x12u && g->vdp.vram[0xE051u]==0x34u);
    /* High- and low-byte status reads cancel the same command latch. */
    zt_r158_io_write(&g->cpu,0xC00004u,0x6060u,2u);
    assert(g->vdp.pending);
    assert((zt_r158_io_read(&g->cpu,0xC00004u,1u)&0xFFu)==(st>>8u));
    assert(!g->vdp.pending);
    free(g);
    puts("PASS R170 playable CPU bus: partial command and status read");
    return 0;
}
