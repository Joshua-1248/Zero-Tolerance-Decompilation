/* R196: native 68000-source DMA internal bus mapping. */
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
/* Exercise both the actual clocked adapter and its legacy untimed mode. */
static void check_word(ZTR158Game *g, unsigned src, unsigned expected) {
    begin(g, 0x21u, 0x500u, 1u, (src >> 1u) & 0xFFFFu, src >> 17u);
    assert(g->vdp.vram[0x500u] == (expected >> 8u));
    assert(g->vdp.vram[0x501u] == (expected & 255u));
    assert(!g->cpu.fault && !g->vdp.dma_68k_active);
}
static void exercise(unsigned timed) {
    ZTR158Game *g=calloc(1,sizeof(*g)); assert(g);
    setup(g);
    if (!timed) g->vdp.fifo_timed = 0;
    g->ram[0]=0x12; g->ram[1]=0x34;
    g->z80_ram[0]=0xDE; g->z80_ram[1]=0xAD;
    for (unsigned req=0; req<2; ++req) {
        for (unsigned reset=0; reset<2; ++reset) {
            g->z80_busreq=req; g->z80_reset=reset;
            check_word(g, 0xA00000u, req && !reset ? 0xFFFFu : 0x1234u);
        }
    }
    g->ram[0x4000]=0xAB; g->ram[0x4001]=0xCD;
    g->z80_busreq=0; g->z80_reset=0;
    check_word(g, 0xA04000u, 0xABCDu); /* YM port is not sampled */
    g->z80_busreq=1;
    check_word(g, 0xA04000u, 0xFFFFu);
    check_word(g, 0xA10000u, 0xA0A0u); /* version byte on both lanes */
    g->pad_th[0]=1; g->pad_buttons[0]=1;
    check_word(g, 0xA10002u, 0x7E7Eu);
    g->pad_th[0]=0;
    check_word(g, 0xA10002u, 0x3232u);
    g->ram[0x20]=0x56; g->ram[0x21]=0x78;
    check_word(g, 0xA10020u, 0x5678u);
    g->ram[0x1100]=0xBE; g->ram[0x1101]=0xEF;
    check_word(g, 0xA11100u, 0xBEEFu); /* NOT ordinary bus request register */
    g->ram[0xFFFE]=0xCA; g->ram[0xFFFF]=0xFE;
    /* Cross the Z80/I/O boundary, keeping the same 128 KiB bank. */
    begin(g, 0x21u, 0x520u, 2u, 0x7FFFu, 0x50u);
    assert(g->vdp.vram[0x520u]==0xFF && g->vdp.vram[0x521u]==0xFF);
    assert(g->vdp.vram[0x522u]==0xA0 && g->vdp.vram[0x523u]==0xA0);
    /* Cross the bank end, wrapping to the Z80 region rather than A20000. */
    begin(g, 0x21u, 0x530u, 2u, 0xFFFFu, 0x50u);
    assert(g->vdp.vram[0x530u]==0xCA && g->vdp.vram[0x531u]==0xFE);
    assert(g->vdp.vram[0x532u]==0xFF && g->vdp.vram[0x533u]==0xFF);
    assert(!g->cpu.fault && !g->vdp.dma_68k_active);
    free(g);
}
int main(void) {
    exercise(1); exercise(0);
    puts("PASS R196 DMA internal bus mapping: Z80 grant/reset, I/O byte lanes, RAM aliases, bank wrap");
    return 0;
}
