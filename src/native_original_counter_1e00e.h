#ifndef ZT_NATIVE_ORIGINAL_COUNTER_1E00E_H
#define ZT_NATIVE_ORIGINAL_COUNTER_1E00E_H
#include "reset_reference.h"
#include <stdint.h>
/* Source-matched original $01E00E..$01E04B decimal tile counter.
 * Input D6 low word, register-preserving, writes original VDP tile codes.
 * If FF0002 is busy returns -2; scheduler must retry when hardware clears.
 * No fallback graphics. */
static inline int zt_native_original_counter_draw(const ZTBus *bus,uint16_t value,uint16_t digit_base){
    unsigned tens=0u,units=value;
    if(!bus||!bus->read16||!bus->write32||!bus->write16)return -1;
    /* Original $1E00E is a hardware-state wait; do not fabricate readiness. */
    if(bus->read16(bus->context,0xFF0002u)!=0u)return -2;
    /* Original unsigned CMP.W #10, D6; BCS and word ADDQ/SUBI loop. */
    while(units>=10u){++tens;units-=10u;}
    bus->write32(bus->context,0xC00004u,0x44820003u);
    bus->write16(bus->context,0xC00000u,(uint16_t)(tens+digit_base));
    bus->write16(bus->context,0xC00000u,(uint16_t)(units+digit_base));
    return 0;
}
int zt_native_original_counter_1e00e(const ZTBus *bus,uint16_t d6);
#endif
