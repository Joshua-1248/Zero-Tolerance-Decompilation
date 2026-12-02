/* R169 ROM-independent integration of original-game I/O with shared VDP DMA. */
#include "native_game_r158.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void setup(ZTR158Game *g) {
    memset(g,0,sizeof(*g));
    zt_native_menu_vdp_reset(&g->vdp);
    g->cpu.user = g;
    g->cpu.ram = g->ram;
    g->cpu.irq_at = INT64_MAX;
    g->cpu.step_limit = UINT64_MAX;
}
static void register_write(ZTR158Game *g,unsigned r,unsigned data) {
    zt_r158_io_write(&g->cpu,0xC00004u,0x8000u|(r<<8u)|data,2u);
}
static void command_write(ZTR158Game *g,unsigned cmd,unsigned addr) {
    uint32_t command = ((cmd&3u)<<30u)|((addr&0x3fffu)<<16u)|
                       ((cmd&0x3cu)<<2u)|((addr>>14u)&3u);
    zt_r158_io_write(&g->cpu,0xC00004u,command>>16u,2u);
    zt_r158_io_write(&g->cpu,0xC00004u,command&0xffffu,2u);
}
int main(void) {
    ZTR158Game *g = calloc(1,sizeof(*g));
    assert(g);
    setup(g);
    g->ram[0]=0x12u;g->ram[1]=0x34u;
    g->ram[2]=0x56u;g->ram[3]=0x78u;
    register_write(g,1u,0x10u);
    register_write(g,15u,2u);
    register_write(g,19u,2u);register_write(g,20u,0u);
    register_write(g,21u,0u);register_write(g,22u,0x80u);register_write(g,23u,0x7fu);
    command_write(g,0x21u,0x101u); /* 68K work RAM source FF0000, odd VRAM destination */
    assert(g->vdp.vram[0x100]==0x34u && g->vdp.vram[0x101]==0x12u);
    assert(g->vdp.vram[0x102]==0x78u && g->vdp.vram[0x103]==0x56u);
    assert(g->vdp.address==0x105u && g->vdp.dma_words_68k==2u && !g->cpu.fault);
    register_write(g,19u,3u);register_write(g,20u,0u);
    register_write(g,23u,0x80u);
    command_write(g,0x21u,0x200u);
    assert(g->vdp.dma_fill_pending);
    zt_r158_io_write(&g->cpu,0xC00000u,0xAABB,2u);
    assert(g->vdp.vram[0x200]==0xbbu && g->vdp.vram[0x201]==0xaau);
    assert(g->vdp.vram[0x203]==0xaau && g->vdp.vram[0x205]==0xaau);
    assert(g->vdp.vram[0x207]==0xaau && g->vdp.address==0x208u);
    register_write(g,19u,3u);register_write(g,20u,0u);
    register_write(g,21u,0u);register_write(g,22u,2u);
    register_write(g,23u,0xc0u);
    command_write(g,0x30u,0x300u);
    assert(g->vdp.vram[0x300]==0xbbu && g->vdp.vram[0x302]==0xaau);
    assert(g->vdp.vram[0x304]==0u && g->vdp.dma_bytes_copy==3u);
    free(g);
    puts("PASS R169 original-game I/O: 68000 source/odd VRAM, fill, copy");
    return 0;
}
