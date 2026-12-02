#include "native_original_vblank.h"
#include <stddef.h>

static int valid(const ZTBus *b) {
    return b && b->read16 && b->write16 && b->write32;
}
int zt_native_vblank_minimal(const ZTBus *b) {
    uint16_t countdown;
    if (!valid(b) || b->read16(b->context,0xFF0002u)!=0u) return -1;
    /* Original AA2 addq.w / AA8 addq.w / AAE subq.w / ABA subq.w.
       The true IRQ's other branch requires Z80/VDP DMA and is NOT here. */
    b->write16(b->context,0xFF0000u,
               (uint16_t)(b->read16(b->context,0xFF0000u)+1u));
    b->write16(b->context,0xFF2916u,
               (uint16_t)(b->read16(b->context,0xFF2916u)+1u));
    b->write16(b->context,0xFF08CCu,
               (uint16_t)(b->read16(b->context,0xFF08CCu)-1u));
    countdown=b->read16(b->context,0xFF2718u);
    if (countdown)
        b->write16(b->context,0xFF2718u,(uint16_t)(countdown-1u));
    return 0;
}
int zt_native_wait_vblank(const ZTBus *b, ZTVBlankPulse pulse, void *ctx,
                          unsigned max_pulses) {
    uint16_t prior;
    if (!valid(b) || !pulse || max_pulses==0u) return -1;
    prior=b->read16(b->context,0xFF0000u);
    for(unsigned i=0u;i<max_pulses;++i) {
        if (pulse(ctx,b)!=0) return -2;
        if (b->read16(b->context,0xFF0000u)!=prior) return 0;
    }
    return 1; /* bounded host wait timed out, never report original RTS */
}
int zt_native_vdp_blank_1a0c(const ZTBus *b) {
    if (!valid(b)) return -1;
    b->write32(b->context,0xC00004u,0x78000002u);
    b->write32(b->context,0xC00000u,0u);
    b->write32(b->context,0xC00000u,0u);
    return 0;
}
