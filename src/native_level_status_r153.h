#ifndef ZT_NATIVE_LEVEL_STATUS_R153_H
#define ZT_NATIVE_LEVEL_STATUS_R153_H
#include <stddef.h>
#include <stdint.h>
#include "reset_reference.h"
/* Original $057E0C..$057EC3, the first callback made by $00B8FC.
 * Valid world/actor pointers and VDP busy are preflighted before changing
 * the bus.  This is NOT the subsequent $057EC4 password/status encoder. */
int zt_native_level_statistics_57e0c_r153(const ZTBus *bus);
/* Isolated original $00B910..$00B986 level-number text writes. The
 * $001D46 video-mode callback is NOT invoked by this helper. */
int zt_native_level_digits_b910_r153(const uint8_t *rom,size_t rom_len,
                                     const ZTBus *bus,uint16_t index,
                                     uint8_t *display_mode);
#endif
