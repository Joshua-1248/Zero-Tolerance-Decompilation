#ifndef ZT_NATIVE_CAMPAIGN_SETUP_R149_H
#define ZT_NATIVE_CAMPAIGN_SETUP_R149_H
#include "reset_reference.h"
/* Retail $1184-$1197 and $109E6-$10A78, following the original
 * $1154-$1183 tile/VDP stage. Only the five zero-tile branches of
 * $10A7A are reached by the original $109E6 initializer. */
int zt_native_campaign_setup_1184_109e6(const ZTBus *bus);

/* R150: cartridge $1198-$1252, including $C6156 sound latch, $BF2 VDP
 * reset and $A3C random seed. The sampler supplies 10,000 video HV words,
 * corresponding to the original $C00008 hardware reads. A deterministic
 * sampler can be used for test parity; the PC host sampler is an explicitly
 * approximate hardware adapter. Mode FF06DC==2 attempts a write to the ROM
 * table and is deliberately rejected until its bus behavior is recovered. */
typedef int (*ZTHVSampleR150)(void *context, unsigned index, uint16_t *word);
int zt_native_campaign_setup_1198_1252(const ZTBus *bus,
                                         const uint8_t *rom,size_t rom_size,
                                         ZTHVSampleR150 hv,void *hv_context);
#endif
