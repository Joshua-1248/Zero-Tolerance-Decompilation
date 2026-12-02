#ifndef ZT_LEVEL_LOADER_R4_H
#define ZT_LEVEL_LOADER_R4_H
#include "reset_reference.h"
#include <stddef.h>
#include <stdint.h>

typedef struct {
    uint8_t selector;
    uint16_t environment;
    uint16_t level;
    uint32_t rom_data_offset;  /* ZMAP signature is four bytes BEFORE this */
    size_t bytes_copied;       /* exactly 22,800 bytes in 0x10DC..0x1121 */
} ZTLevelLoadR4;

/* Translation of deterministic pieces of 0x102C..0x1121. The *SECURED*
   buffer only receives the writes directly performed by original opcodes;
   other engine initialization continues after 0x1121. Only call with the
   known A6=$FF8000 and a selected byte from FF28FC. */
int zt_level_init_102c(const ZTBus *bus, uint8_t selector,
                      ZTLevelLoadR4 *out);
int zt_level_copy_10dc(const uint8_t *rom, size_t len,const ZTBus *bus,
                       ZTLevelLoadR4 *state);
#endif
