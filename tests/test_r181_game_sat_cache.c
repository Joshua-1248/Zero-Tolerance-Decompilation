/* R181: original reconstructed 68000 I/O path updates Mode-5 SAT cache. */
#include "native_game_r158.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void put16(uint8_t *b, unsigned a, unsigned val) {
    b[a] = (uint8_t)(val >> 8u);
    b[a+1u] = (uint8_t)val;
}
static void sprite(ZTR158Game *g, unsigned i, unsigned y, unsigned x,
                   unsigned link) {
    unsigned a=0xe000u+i*8u;
    put16(g->vdp.vram,a,128u+y);
    g->vdp.vram[a+2u]=0u;
    g->vdp.vram[a+3u]=(uint8_t)link;
    put16(g->vdp.vram,a+4u,1u);
    put16(g->vdp.vram,a+6u,128u+x);
}
static void cmd(ZTR158Game *g, unsigned code, unsigned addr) {
    uint32_t word=((code&3u)<<30u)|((addr&0x3fffu)<<16u)|
                  ((code&0x3cu)<<2u)|((addr>>14u)&3u);
    zt_r158_io_write(&g->cpu,0xc00004u,word>>16u,2u);
    zt_r158_io_write(&g->cpu,0xc00004u,word&0xffffu,2u);
}
static int collision(ZTR158Game *g) {
    zt_native_menu_vdp_vblank(&g->vdp);
    (void)zt_native_menu_vdp_status_read(&g->vdp);
    zt_native_menu_vdp_scan_sprites(&g->vdp,21u);
    return (zt_native_menu_vdp_status_read(&g->vdp)&0x20u)!=0;
}
int main(void) {
    ZTR158Game *g=calloc(1,sizeof(*g));
    assert(g);
    zt_native_menu_vdp_reset(&g->vdp);
    g->cpu.user=g;
    g->cpu.ram=g->ram;
    g->cpu.irq_at=INT64_MAX;
    g->cpu.step_limit=UINT64_MAX;
    g->vdp.reg[1]=0x44u;
    g->vdp.reg[5]=0x70u;
    memset(g->vdp.vram+32u,0x11,32u);
    sprite(g,0u,20u,12u,1u);
    sprite(g,1u,20u,14u,0u);
    /* Original 68000 VDP control/data pair caches the first four bytes. */
    cmd(g,1u,0xe000u);
    zt_r158_io_write(&g->cpu,0xc00000u,148u,2u);
    assert(g->vdp.sat_cache_live && g->vdp.sat_cache[1][1]==148u);
    assert(collision(g));
    /* VRAM-only changes don't affect Y, but an actual CPU write does. */
    put16(g->vdp.vram,0xe008u,228u);
    assert(collision(g));
    cmd(g,1u,0xe008u);
    zt_r158_io_write(&g->cpu,0xc00000u,228u,2u);
    assert(g->vdp.sat_cache[1][1]==228u);
    assert(!collision(g));
    /* 68000 RAM DMA into SAT propagates through the same cache. */
    g->ram[0u]=0u;g->ram[1u]=148u;
    zt_r158_io_write(&g->cpu,0xc00004u,0x8154u,2u); /* reg1 DMA + display enabled */
    zt_r158_io_write(&g->cpu,0xc00004u,0x9301u,2u); /* reg19 length 1 */
    zt_r158_io_write(&g->cpu,0xc00004u,0x9400u,2u);
    zt_r158_io_write(&g->cpu,0xc00004u,0x9500u,2u);
    zt_r158_io_write(&g->cpu,0xc00004u,0x9680u,2u);
    zt_r158_io_write(&g->cpu,0xc00004u,0x977fu,2u);
    cmd(g,0x21u,0xe008u);
    assert(g->vdp.sat_cache[1][1]==148u);
    assert(collision(g));
    assert(!g->cpu.fault);
    free(g);
    puts("PASS R181 playable original-68000 SAT write and RAM DMA cache integration");
    return 0;
}
