/* R189: four-word FIFO occupancy, active H32/H40 slots and CPU wait.
 * Tests real scheduling boundaries; not cartridge timing parity. */
#include "native_menu_vdp.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

static void reg(ZTNativeMenuVDP *v, unsigned r, unsigned n) {
    zt_native_menu_vdp_control(v, (uint16_t)(0x8000u | (r<<8u) | n));
}
static void command(ZTNativeMenuVDP *v, unsigned code, unsigned addr) {
    zt_native_menu_vdp_control(v, (uint16_t)(((code&3u)<<14u) | (addr & 0x3FFFu)));
    zt_native_menu_vdp_control(v, (uint16_t)(((code&0x3Cu)<<2u) | ((addr>>14u)&3u)));
}
int main(void) {
    ZTNativeMenuVDP *v = calloc(1, sizeof *v); assert(v);
    zt_native_menu_vdp_reset(v);
    reg(v,1u,0x44u); /* visible display, mode 5 */
    command(v,1u,0x2000u);
    /* Untimed old adapters keep their existing empty FIFO semantics. */
    zt_native_menu_vdp_data_write(v,0x0102u);
    assert(zt_native_menu_vdp_status_read(v)&0x0200u);
    zt_native_menu_vdp_fifo_enable(v);
    assert(zt_native_menu_vdp_fifo_write(v,0x1111u,0u)==0u);
    assert(v->fifo_count==1u && v->fifo_ready[0]==510u); /* 2 slots */
    assert(zt_native_menu_vdp_fifo_write(v,0x2222u,0u)==0u);
    assert(v->fifo_ready[1]==970u);
    assert(zt_native_menu_vdp_fifo_write(v,0x3333u,0u)==0u);
    assert(zt_native_menu_vdp_fifo_write(v,0x4444u,0u)==0u);
    assert(v->fifo_count==4u);
    assert((zt_native_menu_vdp_status_read(v)&0x0300u)==0x0100u);
    uint64_t accepted=zt_native_menu_vdp_fifo_write(v,0x5555u,0u);
    assert(accepted==510u && v->fifo_count==4u);
    assert(v->fifo_stalls==1u && v->fifo_stall_mclk==510u);
    zt_native_menu_vdp_fifo_advance(v,970u);
    assert(v->fifo_count==3u);
    assert((zt_native_menu_vdp_status_read(v)&0x0300u)==0u);
    zt_native_menu_vdp_fifo_advance(v,10000u);
    assert(v->fifo_count==0u);
    assert((zt_native_menu_vdp_status_read(v)&0x0300u)==0x0200u);

    zt_native_menu_vdp_reset(v);reg(v,1u,0x44u);
    command(v,3u,0x20u);zt_native_menu_vdp_fifo_enable(v);
    assert(zt_native_menu_vdp_fifo_write(v,0x7777u,0u)==0u);
    assert(v->fifo_ready[0]==230u); /* CRAM 1 slot */

    zt_native_menu_vdp_reset(v);reg(v,1u,0x44u);
    reg(v,12u,1u);command(v,1u,0x2000u);
    zt_native_menu_vdp_fifo_enable(v);
    assert(zt_native_menu_vdp_fifo_write(v,0x8888u,0u)==0u);
    assert(v->fifo_ready[0]==820u); /* H40 VRAM 2 slots */

    zt_native_menu_vdp_reset(v);reg(v,1u,0x04u);
    command(v,1u,0x2000u);zt_native_menu_vdp_fifo_enable(v);
    assert(zt_native_menu_vdp_fifo_write(v,0x9999u,0u)==0u);
    /* Blanked VDP accesses are more frequent, but their precise spacing
     * is currently an approximation. */
    assert(v->fifo_ready[0]>0u && v->fifo_ready[0]<230u);
    free(v);
    puts("PASS R189 4-entry VDP FIFO status, H32/H40 slots, VRAM/CRAM and stall");
    return 0;
}
