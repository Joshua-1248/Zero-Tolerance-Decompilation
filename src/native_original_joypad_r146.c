#include "native_original_joypad_r146.h"

/* The original sequence samples the Genesis pad with TH=1/0 and checks
 * the 6-button ID phases. It uses no synthetic menu button assignments:
 * low byte at $FF002E contains U D L R B C A START (active high).
 * The original NOP delays are hardware access spacing; host bus access
 * is synchronous, so cycle-exact timing is NOT claimed. */
int zt_native_original_joypad_804(const ZTBus *bus) {
    unsigned d0,d1,d2,d3,d4;
    if (!bus || !bus->read8 || !bus->read16 || !bus->write8 ||
        !bus->write16) return -1;
    if (bus->read8(bus->context,0xFF0018u)==0u) return 0;
    /* Original $0C5C12 / $0C5C26 hardware hooks. Reject an unavailable
     * bus grant; never assume the Z80 driver is actually playing audio. */
    bus->write16(bus->context,0xA11100u,0x0100u);
    if (bus->read16(bus->context,0xA11100u)&1u) {
        bus->write16(bus->context,0xA11100u,0u);
        return -2;
    }
    bus->write16(bus->context,0xFF0032u,
                 bus->read16(bus->context,0xFF002Eu));
    bus->write8(bus->context,0xA10003u,0x40u);
    d0=bus->read8(bus->context,0xA10003u);
    bus->write8(bus->context,0xA10003u,0u);
    d1=bus->read8(bus->context,0xA10003u);
    bus->write8(bus->context,0xA10003u,0x40u);
    d2=bus->read8(bus->context,0xA10003u);
    bus->write8(bus->context,0xA10003u,0u);
    d2=bus->read8(bus->context,0xA10003u);
    bus->write8(bus->context,0xA10003u,0x40u);
    d2=bus->read8(bus->context,0xA10003u);
    bus->write8(bus->context,0xA10003u,0u);
    d3=bus->read8(bus->context,0xA10003u);
    bus->write8(bus->context,0xA10003u,0x40u);
    d4=bus->read8(bus->context,0xA10003u);
    bus->write8(bus->context,0xA10003u,0u);
    d2=bus->read8(bus->context,0xA10003u);
    bus->write8(bus->context,0xA10003u,0x40u);
    if (((d2&15u)^(d3&15u))!=15u) d4=255u;
    else d4&=~16u;
    d1=(d1<<2u)&65535u;
    d2=d1;
    d0=bus->read8(bus->context,0xA10003u);
    if (d2&48u) d1=255u;
    d0&=63u; d1&=192u; d0|=d1;
    bus->write8(bus->context,0xFF002Eu,(uint8_t)~d0);
    bus->write8(bus->context,0xFF002Fu,(uint8_t)~d4);
    bus->write16(bus->context,0xA11100u,0u);
    return 0;
}
