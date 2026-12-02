/* R194: native reconstructed-68000 bus is held for source DMA. */
#include "native_game_r158.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
static void regw(ZTR158Game *g, unsigned r, unsigned val) {
    zt_r158_io_write(&g->cpu, 0xC00004u, 0x8000u | (r << 8u) | val, 2u);
}
static void cmd(ZTR158Game *g, unsigned code, unsigned dst) {
    zt_r158_io_write(&g->cpu, 0xC00004u,
                     ((code & 3u) << 14u) | (dst & 0x3FFFu), 2u);
    zt_r158_io_write(&g->cpu, 0xC00004u,
                     ((code & 0x3Cu) << 2u) | (dst >> 14u), 2u);
}
static void setup(ZTR158Game *g) {
    zt_native_menu_vdp_reset(&g->vdp);
    g->cpu.user=g;
    g->cpu.ram=g->ram;
    g->cpu.io_read=zt_r158_io_read;
    g->cpu.io_write=zt_r158_io_write;
    g->cpu.irq_at=INT64_MAX;
    g->cpu.step_limit=UINT64_MAX;
    g->frame_interval_cycles=ZT_R158_NTSC_FRAME_CYCLES;
    zt_r177_game_raster_bind(g);
    zt_native_menu_vdp_fifo_enable(&g->vdp);
    regw(g, 1u, 0x54u);
    regw(g, 15u, 2u);
}
static void begin(ZTR158Game *g, unsigned code, unsigned dst,
                  unsigned length, unsigned src_lo, unsigned src_hi) {
    regw(g, 19u, length & 255u);
    regw(g, 20u, (length >> 8u) & 255u);
    regw(g, 21u, src_lo & 255u);
    regw(g, 22u, (src_lo >> 8u) & 255u);
    regw(g, 23u, src_hi);
    cmd(g, code, dst);
}
int main(void) {
    ZTR158Game *g=calloc(1,sizeof(*g)); assert(g);
    setup(g);
    g->ram[0u]=0x12u;g->ram[1u]=0x34u;
    g->ram[2u]=0x56u;g->ram[3u]=0x78u;
    g->ram[4u]=0x9Au;g->ram[5u]=0xBCu;
    /* 0x7F0000 in reg23 selects work RAM bus mapping: $FF0000. */
    begin(g, 0x21u, 0x200u, 3u, 0x8000u, 0x7Fu);
    assert(g->vdp.vram[0x200u] == 0x12u && g->vdp.vram[0x201u] == 0x34u);
    assert(g->vdp.vram[0x202u] == 0x56u && g->vdp.vram[0x203u] == 0x78u);
    assert(g->vdp.vram[0x204u] == 0x9Au && g->vdp.vram[0x205u] == 0xBCu);
    assert(g->vdp.dma_words_68k == 3u && !g->vdp.dma_68k_active);
    assert(g->cpu.cycles >= 200 && !g->cpu.fault);
    assert(g->vdp.dma_68k_end == 1450u);
    assert(!(zt_r158_io_read(&g->cpu, 0xC00004u, 2u) & 2u));
    /* Repeating from a later CPU clock must wait until a *later* DMA slot. */
    int64_t before = g->cpu.cycles;
    begin(g, 0x25u, 0x20u, 1u, 0x8000u, 0x7Fu);
    assert(g->cpu.cycles > before && g->vdp.vsram[0x20u] == 0x12u);
    assert(g->vdp.vsram[0x21u] == 0x34u);
    assert(g->vdp.dma_words_68k == 4u && !g->cpu.fault);
    /* ROM data source also passes through the reconstructed 68000 reader. */
    uint8_t rom[16] = {0xCAu,0xFEu,0xBAu,0xBEu};
    g->cpu.rom=rom; g->cpu.rom_len=sizeof(rom);
    before=g->cpu.cycles;
    begin(g, 0x23u, 0u, 2u, 0u, 0u);
    assert(g->cpu.cycles > before && g->vdp.cram[0]==0xCAu);
    assert(g->vdp.cram[1]==0xFEu && g->vdp.cram[2]==0xBAu);
    assert(g->vdp.cram[3]==0xBEu);
    assert(g->vdp.dma_words_68k == 6u && !g->cpu.fault);
    /* Earlier FIFO writes are drained before source DMA bus acquisition. */
    cmd(g, 1u, 0x400u);
    zt_r158_io_write(&g->cpu,0xC00000u,0xAABB,2u);
    begin(g,0x21u,0x402u,1u,0x8000u,0x7Fu);
    assert(g->vdp.vram[0x400u] == 0xAAu && g->vdp.vram[0x401u] == 0xBBu);
    assert(g->vdp.vram[0x402u] == 0x12u && g->vdp.vram[0x403u] == 0x34u);
    assert(!g->vdp.fifo_count && !g->vdp.dma_68k_active && !g->cpu.fault);
    /* Genesis DMA from $C00000 (VDP-mapped for the CPU) addresses the
     * underlying work RAM, not the VDP's own port. This is also a guard
     * against recursive fifo_advance during the DMA source callback. */
    g->ram[0] = 0xCDu; g->ram[1] = 0xEFu;
    begin(g, 0x21u, 0x600u, 1u, 0u, 0x60u);
    assert(g->vdp.vram[0x600u] == 0xCDu &&
           g->vdp.vram[0x601u] == 0xEFu && !g->cpu.fault);
    /* 68K DMA source registers are WORD addresses. Source $FFFF
     * selects byte address $C1FFFE and the last RAM word, not $C0FFFF. */
    g->ram[0xFFFEu] = 0x67u;
    g->ram[0xFFFFu] = 0x89u;
    begin(g, 0x21u, 0x604u, 1u, 0xFFFFu, 0x60u);
    assert(g->vdp.vram[0x604u] == 0x67u &&
           g->vdp.vram[0x605u] == 0x89u && !g->cpu.fault);
    /* DMA from the special 68000 I/O region can reenter an I/O callback;
     * it must terminate instead of recursively stepping its own DMA. */
    before = g->cpu.cycles;
    begin(g, 0x21u, 0x608u, 1u, 0x8000u, 0x50u); /* source $A10000 */
    assert(g->cpu.cycles > before && !g->vdp.dma_68k_active &&
           !g->vdp.dma_68k_reading && !g->cpu.fault);
    free(g);
    puts("PASS R194 reconstructed 68000: ROM/RAM DMA bus wait, FIFO ordering, VRAM/CRAM/VSRAM");
    return 0;
}
