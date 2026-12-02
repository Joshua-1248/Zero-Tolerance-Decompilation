#include "native_game_r158.h"
#include "native_vdp_beam_r172.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static void word(uint8_t *p,unsigned at,unsigned val) {
    p[at]=(uint8_t)(val>>8);p[at+1]=(uint8_t)val;
}
int main(void) {
    ZTR158Game *g=calloc(1,sizeof(*g));
    assert(g);
    zt_native_menu_vdp_reset(&g->vdp);
    g->cpu.user=g;
    g->frame_interval_cycles=ZT_R158_NTSC_FRAME_CYCLES;
    g->vdp.reg[5]=0x70u;
    g->vdp.reg[1]=0x44u;
    memset(g->vdp.vram+32,0x11,32);
    /* Two overlapping opaque sprites at scanline 20. */
    word(g->vdp.vram,0xe000u,148u);
    g->vdp.vram[0xe003]=1;
    word(g->vdp.vram,0xe004,1);
    word(g->vdp.vram,0xe006,138u);
    word(g->vdp.vram,0xe008u,148u);
    word(g->vdp.vram,0xe00cu,1);
    word(g->vdp.vram,0xe00eu,142u);
    int found=0;
    for (unsigned cycles=1000u;cycles<ZT_R158_NTSC_FRAME_CYCLES;cycles+=100u) {
        ZTR172Beam b=zt_r172_beam(cycles,ZT_R158_NTSC_FRAME_CYCLES,0,0);
        if (b.raster==25u) {g->cpu.cycles=cycles;found=1;break;}
    }
    assert(found);
    assert(zt_r158_io_read(&g->cpu,0xC00005u,1u)&0x20u);
    assert(!(zt_r158_io_read(&g->cpu,0xC00005u,1u)&0x20u));
    zt_native_menu_vdp_vblank(&g->vdp);
    assert(zt_r158_io_read(&g->cpu,0xC00005u,1u)&0x80u);
    assert(zt_r158_io_read(&g->cpu,0xC00005u,1u)&0x80u);
    zt_native_menu_vdp_vint_ack(&g->vdp);
    assert(!(zt_r158_io_read(&g->cpu,0xC00005u,1u)&0x80u));
    free(g);
    puts("PASS R174 original 68000 bus sprite status and VINT acknowledge");
    return 0;
}
