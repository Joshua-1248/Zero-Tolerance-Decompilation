/* R188 playable 68000 bus integration for noncanonical Mode-5 DMA commands.
 * No cartridge ROM required: tests reconstructed CPU I/O dispatch only. */
#include "native_game_r158.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void regw(ZTR158Game *g, unsigned r, unsigned d) {
    zt_r158_io_write(&g->cpu, 0xC00004u, 0x8000u | (r<<8u) | d, 2u);
}
static void cmd(ZTR158Game *g, unsigned code, unsigned address) {
    uint32_t c=((code&3u)<<30u)|((address&0x3FFFu)<<16u)|
               ((code&0x3Cu)<<2u)|((address>>14u)&3u);
    zt_r158_io_write(&g->cpu,0xC00004u,(uint16_t)(c>>16u),2u);
    zt_r158_io_write(&g->cpu,0xC00004u,(uint16_t)c,2u);
    assert(!g->vdp.pending);
}
static void dma(ZTR158Game *g, unsigned mode, unsigned n, unsigned src) {
    regw(g,1u,0x10u); regw(g,15u,2u);
    regw(g,19u,n); regw(g,20u,0u);
    regw(g,21u,src&255u); regw(g,22u,(src>>8u)&255u);
    regw(g,23u,mode<<6u);
}
static uint16_t be16(const uint8_t *p, unsigned a) {
    return (uint16_t)(((unsigned)p[a]<<8u)|p[a+1u]);
}
int main(void) {
    ZTR158Game *g=calloc(1,sizeof(*g));assert(g);
    zt_native_menu_vdp_reset(&g->vdp);
    g->cpu.user=g; g->cpu.ram=g->ram;
    g->cpu.irq_at=INT64_MAX;g->cpu.step_limit=UINT64_MAX;

    g->vdp.vram[0x400u]=0x11u; g->vdp.vram[0x401u]=0x22u;
    g->vdp.vram[0x402u]=0x33u;
    dma(g,3u,3u,0x400u);
    cmd(g,0x31u,0x600u);
    assert(g->vdp.vram[0x600u]==0x11u && g->vdp.vram[0x602u]==0x22u);
    assert(g->vdp.vram[0x604u]==0x33u && g->vdp.dma_bytes_copy==3u);

    /* Preload FIFO latch with four normal words via actual CPU data writes. */
    cmd(g,0x01u,0x3000u);
    zt_r158_io_write(&g->cpu,0xC00000u,0x0123u,2u);
    zt_r158_io_write(&g->cpu,0xC00000u,0x0456u,2u);
    zt_r158_io_write(&g->cpu,0xC00000u,0x0789u,2u);
    zt_r158_io_write(&g->cpu,0xC00000u,0x0ABCu,2u);
    assert(g->vdp.fifo_index==0u && g->vdp.fifo_data[1]==0x0456u);

    dma(g,2u,2u,0x0010u);
    cmd(g,0x23u,0x7Au);
    assert(g->vdp.dma_fill_pending);
    zt_r158_io_write(&g->cpu,0xC00000u,0x0EEEu,2u);
    assert(be16(g->vdp.cram,0x7Au)==0x0EEEu);
    assert(be16(g->vdp.cram,0x7Cu)==0x0456u);
    assert(be16(g->vdp.cram,0x7Eu)==0x0456u);
    assert(g->vdp.address==0x80u && !g->cpu.fault);
    free(g);
    puts("PASS R188 playable 68000 I/O: copy CD4 alias and CRAM DMA Fill FIFO-data source");
    return 0;
}
