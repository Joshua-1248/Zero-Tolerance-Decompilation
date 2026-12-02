#include "native_menu_vdp.h"
#include <assert.h>
#include <stdio.h>

static void begin(ZTNativeMenuVDP *v, unsigned interval) {
    zt_native_menu_vdp_reset(v);
    v->reg[1] = 0x44u; /* Mode 5, enabled display */
    v->reg[10] = (uint8_t)interval;
    /* Begin a clean visible frame using the existing VBlank boundary. */
    zt_native_menu_vdp_vblank(v);
    zt_native_menu_vdp_hint_ack(v);
    assert(v->hint_counter == interval);
    assert(v->hint_next_line == 0u);
}

int main(void) {
    static ZTNativeMenuVDP v;
    begin(&v, 2);
    unsigned n = v.hint_occurrences;
    zt_native_menu_vdp_hint_scan(&v, 2); /* lines 0,1: 2->1->0 */
    assert(v.hint_counter == 0u && !v.hint_pending);
    zt_native_menu_vdp_hint_scan(&v, 3); /* line 2: request and reload */
    assert(v.hint_counter == 2u && v.hint_pending);
    assert(v.hint_occurrences == n+1u);
    zt_native_menu_vdp_hint_scan(&v, 3); /* repeating host reads don't recount */
    assert(v.hint_occurrences == n+1u);
    assert(v.hint_pending); /* reg 0 H-INT enable is *off*: pending independent */
    assert(!zt_native_menu_vdp_hint_irq(&v));
    assert(!(zt_native_menu_vdp_status_read(&v) & 0x0060u));
    assert(v.hint_pending); /* status reads don't clear H-INT */
    zt_native_menu_vdp_hint_ack(&v);
    assert(!v.hint_pending);
    v.reg[0] = 0x10u;
    assert(!zt_native_menu_vdp_hint_irq(&v));
    zt_native_menu_vdp_hint_scan(&v, 5); /* lines 3,4: 2->1->0 */
    assert(!v.hint_pending);
    zt_native_menu_vdp_hint_scan(&v, 6); /* line 5 */
    assert(v.hint_pending && v.hint_occurrences == n+2u);
    assert(zt_native_menu_vdp_hint_irq(&v));
    zt_native_menu_vdp_hint_ack(&v);
    assert(!zt_native_menu_vdp_hint_irq(&v));
    /* Updating R10 never resets an in-flight counter: only next reload. */
    zt_native_menu_vdp_hint_scan(&v, 7); /* 2->1 */
    zt_native_menu_vdp_control(&v, 0x8A04u); /* R10 = 4 */
    assert(v.reg[10] == 4u && v.hint_counter == 1u);
    zt_native_menu_vdp_hint_scan(&v, 8); /* 1->0 */
    zt_native_menu_vdp_hint_scan(&v, 9); /* fires, reloads new 4 */
    assert(v.hint_pending && v.hint_counter == 4u);
    zt_native_menu_vdp_hint_ack(&v);
    zt_native_menu_vdp_hint_scan(&v, 12); /* 4->1 */
    assert(!v.hint_pending);
    zt_native_menu_vdp_hint_scan(&v, 14); /* line 12: 1->0; 13: event */
    assert(v.hint_pending);

    /* H32/H40 width does not change H-INT counting; 240-line mode does. */
    begin(&v, 0);
    n = v.hint_occurrences;
    zt_native_menu_vdp_hint_scan(&v, 224);
    assert(v.hint_occurrences == n + 224u);
    zt_native_menu_vdp_hint_scan(&v, 300);
    assert(v.hint_occurrences == n + 224u);
    zt_native_menu_vdp_vblank(&v);
    assert(v.hint_occurrences == n + 225u); /* first VBlank line */
    assert(v.hint_next_line == 0u);
    zt_native_menu_vdp_hint_ack(&v);
    v.reg[12] = 1u; /* H40 */
    v.reg[1] |= 8u; /* 240-line */
    n = v.hint_occurrences;
    zt_native_menu_vdp_hint_scan(&v, 240);
    assert(v.hint_occurrences == n + 240u);
    zt_native_menu_vdp_vblank(&v);
    assert(v.hint_occurrences == n + 241u);

    /* Display enable is not the H-INT clock/enable control (R0 bit 4 is). */
    begin(&v, 0);
    v.reg[1] &= (uint8_t)~0x40u;
    n = v.hint_occurrences;
    zt_native_menu_vdp_hint_scan(&v, 4);
    assert(v.hint_occurrences == n + 4u);
    assert(v.hint_pending);
    puts("PASS R175 H-INT countdown, reload, pending/ack, register changes and VBlank boundary");
    return 0;
}
