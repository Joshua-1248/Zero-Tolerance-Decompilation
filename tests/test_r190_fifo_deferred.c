/* R190: CPU DATA-port words commit on FIFO drain, not at the 68K write.
 * All tests are ROM-independent, and untimed fixture behavior stays intact. */
#include "native_menu_vdp.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

static void reg(ZTNativeMenuVDP *v, unsigned r, unsigned n) {
    zt_native_menu_vdp_control(v, (uint16_t)(0x8000u | r<<8u | n));
}
static void cmd(ZTNativeMenuVDP *v, unsigned code, unsigned addr) {
    zt_native_menu_vdp_control(v, (uint16_t)(((code&3u)<<14u)|(addr&0x3FFFu)));
    zt_native_menu_vdp_control(v, (uint16_t)(((code&0x3Cu)<<2u)|((addr>>14u)&3u)));
}
int main(void) {
    ZTNativeMenuVDP *v=calloc(1,sizeof(*v)); assert(v);
    zt_native_menu_vdp_reset(v); reg(v,1u,0x44u);
    reg(v,15u,2u); cmd(v,1u,0x3000u);
    zt_native_menu_vdp_fifo_enable(v);
    assert(zt_native_menu_vdp_fifo_write(v,0x1122u,0u)==0u);
    assert(v->address==0x3002u && v->fifo_ready[0]==510u);
    assert(v->vram[0x3000u]==0u && v->transfers==0u);
    /* The first queued command/address must survive later register writes
     * and unrelated commands submitted before it drains. */
    reg(v,15u,4u); cmd(v,3u,0x7Eu);
    assert(zt_native_menu_vdp_fifo_write(v,0x0EEEu,0u)==0u);
    assert(v->address==0x82u && v->cram[0x7Eu]==0u);
    zt_native_menu_vdp_fifo_advance(v,509u);
    assert(v->vram[0x3000u]==0u && v->cram[0x7Eu]==0u);
    zt_native_menu_vdp_fifo_advance(v,510u);
    assert(v->vram[0x3000u]==0x11u && v->vram[0x3001u]==0x22u);
    assert(v->cram[0x7Eu]==0u && v->transfers==1u);
    zt_native_menu_vdp_fifo_advance(v,809u);
    assert(v->cram[0x7Eu]==0u);
    zt_native_menu_vdp_fifo_advance(v,810u);
    assert(v->cram[0x7Eu]==0x0Eu && v->cram[0x7Fu]==0xEEu);
    assert(v->transfers==2u && (zt_native_menu_vdp_status_read(v)&0x0200u));

    /* A queued SAT write must not affect the internal Y/size/link cache
     * until the word reaches its scheduled VRAM access slot. */
    zt_native_menu_vdp_reset(v); reg(v,1u,0x44u);
    reg(v,5u,0x20u); cmd(v,1u,0x4000u);
    zt_native_menu_vdp_fifo_enable(v);
    assert(!v->sat_cache_live);
    assert(zt_native_menu_vdp_fifo_write(v,0x00A0u,0u)==0u);
    assert(!v->sat_cache_live && v->vram[0x4001u]==0u);
    zt_native_menu_vdp_fifo_advance(v,510u);
    assert(v->sat_cache_live && v->sat_cache[0][1]==0xA0u);

    /* Odd-address VRAM byte exchange is captured with the command. */
    zt_native_menu_vdp_reset(v); reg(v,1u,0x44u);
    cmd(v,1u,0x2001u); zt_native_menu_vdp_fifo_enable(v);
    zt_native_menu_vdp_fifo_write(v,0x1234u,0u);
    zt_native_menu_vdp_fifo_advance(v,510u);
    assert(v->vram[0x2000u]==0x34u && v->vram[0x2001u]==0x12u);

    /* 4-entry FIFO, wait on fifth write, with oldest commit before the
     * newly accepted write; each word retains its own auto-incremented
     * destination even if subsequent commands are changed. */
    zt_native_menu_vdp_reset(v);reg(v,1u,0x44u);
    cmd(v,1u,0x2100u);zt_native_menu_vdp_fifo_enable(v);
    for (unsigned i=0;i<4u;i++)
        assert(zt_native_menu_vdp_fifo_write(v,(uint16_t)(0xC000u+i),0u)==0u);
    assert(v->address==0x2108u && v->vram[0x2100u]==0u);
    assert(zt_native_menu_vdp_fifo_write(v,0xDA7Au,0u)==510u);
    assert(v->vram[0x2100u]==0xC0u && v->vram[0x2101u]==0u);
    assert(v->vram[0x2108u]==0u && v->address==0x210Au);
    zt_native_menu_vdp_fifo_advance(v,4000u);
    assert(v->vram[0x2108u]==0xDAu && v->vram[0x2109u]==0x7Au);

    /* Untimed standalone VDP access retains immediate commit. */
    zt_native_menu_vdp_reset(v); cmd(v,1u,0x1800u);
    zt_native_menu_vdp_data_write(v,0xBEEFu);
    assert(v->vram[0x1800u]==0xBEu && v->vram[0x1801u]==0xEFu);
    free(v);
    puts("PASS R190 delayed FIFO VRAM/CRAM/SAT commits, captured destinations, odd VRAM, CPU stall");
    return 0;
}
