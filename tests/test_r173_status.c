#include "native_menu_vdp.h"
#include <assert.h>
#include <stdio.h>

int main(void) {
    ZTNativeMenuVDP v;
    zt_native_menu_vdp_reset(&v);
    assert(zt_native_menu_vdp_status_read(&v) == 0x3600u);
    /* VINT occurrence is set even if 68K's VINT enable is off.
     * R174 corrects the R173 assumption that status reads clear D7. */
    v.reg[1] = 0;
    zt_native_menu_vdp_vblank(&v);
    assert(zt_native_menu_vdp_status_read(&v) == 0x3680u);
    assert(zt_native_menu_vdp_status_read(&v) == 0x3680u);
    /* A status-port read cancels a pending 2nd control word, as in R170. */
    zt_native_menu_vdp_control(&v, 0x4002u);
    assert(v.pending);
    zt_native_menu_vdp_vblank(&v);
    assert(zt_native_menu_vdp_status_read(&v) == 0x3680u);
    assert(!v.pending);
    /* An interlaced frame toggles odd/even; non-interlace forces D4 low. */
    v.reg[12] = 0x02u;
    zt_native_menu_vdp_vblank(&v);
    assert(zt_native_menu_vdp_status_read(&v) == 0x3690u);
    zt_native_menu_vdp_vblank(&v);
    assert(zt_native_menu_vdp_status_read(&v) == 0x3680u);
    v.reg[12] = 0;
    zt_native_menu_vdp_vblank(&v);
    assert(zt_native_menu_vdp_status_read(&v) == 0x3680u);
    assert(!v.odd_field);
    /* Re-enabling interlace starts a new odd field. */
    v.reg[12] = 0x06u;
    zt_native_menu_vdp_vblank(&v);
    assert(zt_native_menu_vdp_status_read(&v) == 0x3690u);
    assert(zt_native_menu_vdp_status_read(&v) == 0x3690u);
    zt_native_menu_vdp_vint_ack(&v);
    assert(zt_native_menu_vdp_status_read(&v) == 0x3610u);
    puts("PASS R173 interlace and R174 corrected VINT acknowledge");
    return 0;
}
