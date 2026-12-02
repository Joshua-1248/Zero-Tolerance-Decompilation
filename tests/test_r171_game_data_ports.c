/* Exercise BYTE/WORD reads through the playable 68000 bus adapter. */
#include "native_game_r158.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    ZTR158Game *g=calloc(1,sizeof(*g)); assert(g);
    zt_native_menu_vdp_reset(&g->vdp);
    g->cpu.user=g;
    g->vdp.vram[0x200]=0x12u;g->vdp.vram[0x201]=0x34u;
    g->vdp.vram[0x202]=0x56u;g->vdp.vram[0x203]=0x78u;
    /* Word and byte reads each consume one data-port access. */
    zt_r158_io_write(&g->cpu,0xC00004u,0x0200u,2u);
    zt_r158_io_write(&g->cpu,0xC00004u,0u,2u);
    assert(zt_r158_io_read(&g->cpu,0xC00000u,1u)==0x12u);
    assert(g->vdp.address==0x202u);
    assert(zt_r158_io_read(&g->cpu,0xC00001u,1u)==0x78u);
    assert(g->vdp.address==0x204u);
    /* Read-mode write increments the address without touching VRAM. */
    zt_r158_io_write(&g->cpu,0xC00000u,0xABCDu,2u);
    assert(g->vdp.address==0x206u && g->vdp.vram[0x204]==0u);
    free(g);
    puts("PASS R171 playable bus: VDP data port BYTE lanes and write-on-read");
}
