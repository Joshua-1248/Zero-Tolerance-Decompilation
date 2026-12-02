/* R170: ROM-free checks of Genesis Mode-5 VDP half-commands, interrupted
 * commands, register decoding, read/write gating and status semantics. */
#include "native_menu_vdp.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

static void regw(ZTNativeMenuVDP *v, unsigned r, unsigned data) {
    zt_native_menu_vdp_control(v, (uint16_t)(0x8000u | r << 8u | data));
}
static void command(ZTNativeMenuVDP *v, unsigned code, unsigned a) {
    uint32_t full = (code & 3u) << 30u | (a & 0x3FFFu) << 16u |
                    (code & 0x3Cu) << 2u | a >> 14u;
    zt_native_menu_vdp_control(v, (uint16_t)(full >> 16u));
    zt_native_menu_vdp_control(v, (uint16_t)full);
}
int main(void) {
    ZTNativeMenuVDP *v = malloc(sizeof(*v));
    assert(v);
    zt_native_menu_vdp_reset(v);
    /* Bit 13 is ignored on register writes; reg 15 sets increment. */
    zt_native_menu_vdp_control(v, 0xAF02u);
    assert(v->reg[15] == 2u && !v->pending && v->command == 0u);
    /* VDP only has registers 0-23; register 31 must be ignored. */
    zt_native_menu_vdp_control(v, 0xBF9Bu);
    assert(v->reg[31u] == 0u && !v->pending);
    regw(v,15u,2u);
    command(v,1u,0xC120u);
    assert(v->address == 0xC120u && v->command == 1u);
    /* First control half is active before the second half is received. */
    zt_native_menu_vdp_control(v,0x4030u);
    assert(v->pending && v->address == 0xC030u && v->command == 1u);
    assert(zt_native_menu_vdp_status_read(v) == 0x3600u);
    assert(!v->pending && v->address == 0xC030u);
    zt_native_menu_vdp_data_write(v,0xA1B2u);
    assert(v->vram[0xC030u]==0xA1u && v->vram[0xC031u]==0xB2u);
    /* Data read or write also cancels a partial command. */
    command(v,0u,0xC030u);
    zt_native_menu_vdp_control(v,0x0030u); /* low code bits change to read */
    assert(v->pending && v->command == 0u);
    assert(zt_native_menu_vdp_data_read(v)==0xA1B2u);
    assert(!v->pending);
    /* Normal second word may look like a register write; pending wins. */
    command(v,1u,0x1000u);
    regw(v,15u,2u);
    zt_native_menu_vdp_control(v,0x4044u);
    assert(v->pending);
    zt_native_menu_vdp_control(v,0x8F02u);
    assert(!v->pending && v->reg[15] == 2u);
    assert(v->address == 0x8044u);
    /* Register write with no pending state resets the old access code. */
    regw(v,7u,0x2Du);
    assert(v->reg[7] == 0x2Du && v->command == 0u && !v->pending);
    /* Reading DATA with a write code leaves address and contents alone. */
    command(v,1u,0x0100u);
    uint16_t a=v->address;
    assert(zt_native_menu_vdp_data_read(v)==0u && v->address==a);
    /* DMA-fill busy status is visible until the initial data word arrives. */
    regw(v,1u,0x10u);
    regw(v,19u,2u); regw(v,20u,0u); regw(v,23u,0x80u);
    command(v,0x21u,0x0400u);
    assert(v->dma_fill_pending);
    assert(zt_native_menu_vdp_status_read(v)==0x3602u);
    assert(v->dma_fill_pending);
    zt_native_menu_vdp_data_write(v,0xCAFEu);
    assert(!v->dma_fill_pending && zt_native_menu_vdp_status_read(v)==0x3600u);
    free(v);
    puts("PASS R170: half-commands, status cancellation, register bit13, read/write gating, DMA fill status");
    return 0;
}
