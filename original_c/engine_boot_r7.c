#include "engine_boot_r7.h"
#include <stdint.h>

#define RAM(addr) (0xFF0000u + (addr))
#define VDP_CTRL 0xC00004u
#define VDP_DATA 0xC00000u

int zt_engine_setup_13d6(const ZTBus *bus, ZTExternalCallR7 call,
                         void *call_context) {
    unsigned i;
    if (!bus || !call || !bus->write8 || !bus->write16 || !bus->write32)
        return -1;
    /* 13D6 JSR (PC,0xF2A); called code can modify RAM. */
    call(call_context,0x000F2Au);
    /* 13DA LEA FF1052,A0; 13DE..13E6 five consecutive CLR.B (A0)+. */
    for(i=0;i<5u;i++) bus->write8(bus->context,RAM(0x1052u+i),0u);
    /* 13E8 CLR.L ($8E16,A6); 13EC MOVE.W #1,($8EB8,A6). */
    bus->write32(bus->context,RAM(0x0E16u),0u);
    bus->write16(bus->context,RAM(0x0EB8u),1u);
    /* 13F2 / 13F6 / 13FC three original calls, in order. */
    call(call_context,0x0029DAu);
    call(call_context,0x00B9A6u);
    call(call_context,0x00E816u);
    /* 1402..141B: VDP address write and 32 longword clears. */
    bus->write32(bus->context,VDP_CTRL,0xC0000000u);
    for(i=0;i<32u;i++) bus->write32(bus->context,VDP_DATA,0u);
    /* 141C, 1422, 1426, 142A */
    bus->write16(bus->context,RAM(0x0002u),2u);
    call(call_context,0x001A0Cu);
    call(call_context,0x001A34u);
    call(call_context,0x001A34u);
    /* 142E / 1432 / 143A / 143E. */
    bus->write16(bus->context,RAM(0x06D4u),0u);
    bus->write16(bus->context,VDP_CTRL,0x8164u);
    call(call_context,0x001C24u);
    bus->write16(bus->context,RAM(0x2916u),0u);
    return 0;
}

int zt_engine_frame_gate_1442(const ZTBus *bus, ZTExternalCallR7 call,
                              void *call_context, ZTFrameGateR7 *result) {
    uint16_t d2, initial;
    if (!bus || !call || !result || !bus->read16 || !bus->write16)
        return -1;
    /* 1442..1457: periodically call 0x57E0C, unless FF272C is nonzero. */
    if (bus->read16(bus->context,RAM(0x272Cu))==0u &&
        (bus->read16(bus->context,RAM(0x0EB6u))&0x003Fu)==0u)
        call(call_context,0x057E0Cu);
    /* 1458..1463: conditional call if RAM FF271A is zero. */
    if (bus->read16(bus->context,RAM(0x271Au))==0u)
        call(call_context,0x0022BEu);
    /* 1464 JSR is unconditional. */
    call(call_context,0x01E0FAu);
    bus->write16(bus->context,RAM(0x0002u),2u);
    /* 1470 MOVE.W FF0E04,D2; 1474 NEG.W; 1476 LSL.W #1;
       1478 ANDI.W #0x03ff. Unsigned promotion preserves 16-bit wrap. */
    initial=bus->read16(bus->context,RAM(0x0E04u));
    d2=(uint16_t)((uint16_t)(0u-(unsigned)initial) << 1u);
    d2&=0x03FFu;
    result->scroll_angle=d2;
    result->previously_drawn_angle=bus->read16(bus->context,RAM(0x0E22u));
    result->unchanged=(uint8_t)(d2==result->previously_drawn_angle);
    /* 1486: BEQ.W 15E8, else fall through at 148A. */
    result->next_pc=result->unchanged?0x0015E8u:0x00148Au;
    return 0;
}
