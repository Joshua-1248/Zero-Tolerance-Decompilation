#include "native_original_mode_r143.h"
#include "mode_entry_r62.h"
#include "screen_scale_entry_r62.h"
#include <stdint.h>

static uint16_t word(uint32_t v) { return (uint16_t)v; }
static void put_d0_word(ZT44MenuRegs *r, uint16_t value) {
    r->d0 = (r->d0 & UINT32_C(0xffff0000)) | value;
}
/* Original $1D46..$1F47: entry gate plus ten original A6-relative
 * video-source fields. The source-matched R61/R62 models deliberately do
 * not follow the external renderer; this module supplies that boundary. */
int zt_native_original_mode_1d46(const ZTBus *bus, ZT44MenuRegs *regs,
                                 ZT44StartupCall external, void *ctx) {
    ZTR62GateState gate;
    ZTR62GateFlow flow;
    unsigned i;
    uint16_t requested;
    if (!zt41_writer(bus) || !regs || !external) return -1;
    gate.gate_905e = zt41_r16(bus, -28578);
    gate.gate_9060 = zt41_r16(bus, -28576);
    gate.mode.saved_mode = zt41_r16(bus, -29006);
    for (i=0; i<10u; i++) gate.mode.pointer_slots[i] = zt41_r32(bus, (int16_t)(-29046+(int)i*4));
    gate.mode.mode_control = zt41_r16(bus, -29004);
    gate.mode.renderer_entry = zt41_r32(bus, -28522);
    requested = word(regs->d0);
    flow = zt_r62_mode_entry(requested, &gate);
    if (flow == ZT_R62_BAD_STATE) return -1;
    if (flow == ZT_R62_JUMP_11286) {
        zt41_w16(bus, -29006, gate.mode.saved_mode);
        return external(ctx, bus, 0x011286u, regs);
    }
    /* The original CMP.W #4 is UNSIGNED; CLR.W affects only low D0.W. */
    put_d0_word(regs, requested > 4u ? 0u : requested);
    if (flow == ZT_R62_RTS) {
        if (!(gate.gate_9060 & 0x8000u)) zt41_w16(bus, -29004, 16u);
        return 0;
    }
    zt41_w16(bus, -29006, gate.mode.saved_mode);
    if (gate.mode.saved_mode == 0u) {
        zt41_w32(bus, -29014, gate.mode.pointer_slots[8]);
    } else {
        for (i=0; i<10u; ++i) zt41_w32(bus,(int16_t)(-29046+(int)i*4),gate.mode.pointer_slots[i]);
    }
    if (gate.mode.saved_mode == 0u) zt41_w32(bus, -29010, gate.mode.pointer_slots[9]);
    zt41_w16(bus, -29004, gate.mode.mode_control);
    zt41_w32(bus, -28522, gate.mode.renderer_entry);
    if (external(ctx, bus, 0x00D494u, regs) != 0) return -2;
    if (flow == ZT_R62_BSR_D494_THEN_OVERRIDE)
        zt41_w16(bus, -29004, 16u);
    return 0;
}

/* $11286 and $112F2 both enter the original $BAE VDP palette copier,
 * but $112F2 then loops back through $1D46. The $29DA menu needs $11286. */
int zt_native_original_palette_11286(const ZTBus *bus, ZT44MenuRegs *regs,
                                     ZT44StartupCall external, void *ctx) {
    if (!zt41_writer(bus) || !regs || !external) return -1;
    put_d0_word(regs, 0x003fu);
    regs->a0 = zt41_r16(bus, -22758) ? 0x2172u : 0x2072u;
    if (external(ctx, bus, 0x000BAEu, regs) != 0) return -2;
    zt41_w32(bus,-29014,0x4436u);
    zt41_w32(bus,-28522,0xED8Cu);
    zt41_w16(bus,-29004,16u);
    zt41_w32(bus,-29010, zt41_r16(bus,-29006)==3u ? 0x14EF06u : 0x14EE66u);
    return external(ctx, bus, 0x00D494u, regs);
}

int zt_native_original_cram_bae(const ZTBus *bus, ZT44MenuRegs *regs) {
    uint32_t address;
    unsigned count;
    if (!zt41_writer(bus) || !regs) return -1;
    /* $BAE busy-waits on $FF0002. Cannot fake the IRQ that clears it. */
    if (zt41_r16(bus,-32766) != 0u) return -2;
    count = (unsigned)word(regs->d0) + 1u;
    address = regs->a0 & 0x00FFFFFFu;
    /* Legitimate original caller is D0=0x3F and ROM source. Bounded. */
    if (count > 256u) return -3;
    bus->write32(bus->context,0xC00004u,0xC0000000u);
    for (unsigned i=0u; i<count; ++i) {
        bus->write16(bus->context,0xC00000u,
                     bus->read16(bus->context,address));
        address = (address + 2u) & 0x00FFFFFFu;
    }
    regs->a0 = address;
    put_d0_word(regs, 0xffffu);
    return 0;
}

int zt_native_original_scale_d494(const ZTBus *bus, ZT44MenuRegs *regs) {
    int ret;
    if (!zt41_writer(bus) || !regs) return -1;
    put_d0_word(regs, zt41_r16(bus,-29158));
    ret = zt_r62_screen_vertical_scale(bus, true);
    return ret == 1 ? 0 : -2;
}
