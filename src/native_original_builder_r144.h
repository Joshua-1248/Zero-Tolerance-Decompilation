#ifndef ZT_NATIVE_ORIGINAL_BUILDER_R144_H
#define ZT_NATIVE_ORIGINAL_BUILDER_R144_H
#include "reset_reference.h"
#include <stdint.h>
/* Original retail 68000 $0C6520..$0C6684 and direct called graphics helpers.
 * Requires verified original ROM through ZTBus; never synthesizes menu art.
 * Returns negative if a required ROM/VDP bus operation is unavailable. */
int zt_native_original_builder_c6520(const ZTBus *bus);
int zt_native_original_pattern_2022(const ZTBus *bus,uint32_t source,
                                    uint16_t offset,uint16_t vdp_dest,uint16_t delta);
int zt_native_original_profile_c6934(const ZTBus *bus);
int zt_native_original_profile_c69b8(const ZTBus *bus);
int zt_native_original_profile_c6a16(const ZTBus *bus);
/* Original shared sprite-position refresh $0C6686. */
int zt_native_original_sprite_c6686(const ZTBus *b);
#endif
