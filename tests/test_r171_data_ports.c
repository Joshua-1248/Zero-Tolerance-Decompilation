/* Mode-5 data-port behavior verified against Sega software manual and
 * Genesis Plus GX vdp_68k_data_r_m5. No retail ROM or FIFO timing needed. */
#include "native_menu_vdp.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void cmd(ZTNativeMenuVDP *v, unsigned code, unsigned addr) {
    zt_native_menu_vdp_control(v, (uint16_t)((code & 3u) << 14u | (addr & 0x3FFFu)));
    zt_native_menu_vdp_control(v, (uint16_t)((code & 0x3Cu) << 2u | ((addr >> 14u) & 3u)));
}
int main(void) {
    ZTNativeMenuVDP *v = calloc(1, sizeof(*v));
    assert(v);
    zt_native_menu_vdp_reset(v);
    cmd(v, 1u, 0xFFFEu);
    zt_native_menu_vdp_data_write(v, 0xAABB);
    assert(v->vram[0xfffeu] == 0xAA && v->vram[0xffffu] == 0xBB);
    cmd(v, 0u, 0xFFFEu);
    unsigned before = v->transfers;
    zt_native_menu_vdp_data_write(v, 0xCCDD);
    assert(v->address == 0u && v->vram[0xfffeu] == 0xAA &&
           v->vram[0xffffu] == 0xBB && v->transfers == before);
    /* A data write still clears half-command state. */
    cmd(v, 0u, 0x100u);
    zt_native_menu_vdp_control(v, 0x0005u);
    assert(v->pending);
    zt_native_menu_vdp_data_write(v, 0x1234);
    assert(!v->pending && v->address == 7u);
    /* VSRAM beyond 40 available words aliases the first entry on read. */
    v->vsram[0] = 0x02; v->vsram[1] = 0xBA;
    cmd(v, 4u, 0x0050u);
    assert(zt_native_menu_vdp_data_read(v) == 0x02BAu);
    assert(v->address == 0x52u);
    cmd(v, 4u, 0x007Eu);
    assert(zt_native_menu_vdp_data_read(v) == 0x02BAu);
    /* Undocumented byte-wide VRAM read, defined low byte only. */
    v->vram[0x400] = 0xCA; v->vram[0x401] = 0x5D;
    cmd(v, 12u, 0x0400u);
    assert(zt_native_menu_vdp_data_read(v) == 0x005Du);
    cmd(v, 12u, 0x0401u);
    assert(zt_native_menu_vdp_data_read(v) == 0x00CAu);
    free(v);
    puts("PASS R171: write-on-read address, VSRAM alias, undocumented VRAM 8-bit read");
}
