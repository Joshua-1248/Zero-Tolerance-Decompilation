#ifndef ZT_LEVEL_POST_R6_H
#define ZT_LEVEL_POST_R6_H
#include "reset_reference.h"
#include <stddef.h>
#include <stdint.h>

typedef struct {
    uint32_t selected_table; /* ROM address 0x1CF338, 0x1CF408, 0x1CF4D8 */
    uint32_t table_cursor;   /* original A0 stored to RAM FF06DE */
    uint8_t cache_loaded;    /* mode 1 copies the first table long to FF0006 */
    uint8_t cache_write_attempted; /* mode 2 performs a write to cartridge address */
} ZTTableR6;

typedef struct {
    uint16_t layout_selector;  /* RAM FF0E04 */
    uint16_t initial_x;        /* RAM FF0E00 */
    uint16_t initial_y;        /* RAM FF0E02 */
    uint16_t level_index;      /* RAM FF1028 */
    uint32_t grid_address;     /* RAM FF1024 */
} ZTGridR6;

typedef struct {
    uint16_t tile_index;      /* first matching tile or 0x288 fallback */
    uint16_t world_x;
    uint16_t world_y;
    uint8_t found;
} ZTSpawnR6;

/* 0x1154..0x1183. A9CE is an external routine, so caller supplies a stub.
   Re-reads RAM FF1028 on every iteration, as CMP.W (A6+0x9028),D0 does.
   Caps at 65536 iterations to avoid hanging an invalid/hostile test fixture. */
int zt_pre_stage_1154(const ZTBus *bus,
                      void (*process_level)(void *context, uint16_t index),
                      void *callback_context, uint32_t *call_count);

/* Isolated translation of 0x1218..0x1255. Read / write operations are on the
   Genesis bus: writes to cartridge ROM addresses are NOT silently discarded. */
int zt_environment_table_1218(const ZTBus *bus, uint16_t world,
                              uint16_t mode, ZTTableR6 *out);

/* Isolated 0x1256..0x128D. The ROM table's 68000 PC-relative base is 0x8124.
   The ADD.W-to-address uses a SIGN-EXTENDED 16-bit displacement. */
int zt_layout_grid_1256(const uint8_t *rom, size_t rom_size,
                        const ZTBus *bus, ZTGridR6 *out);

/* Isolated 0x12B6..0x12F7 after the preceding external JSR. The original
   scans the 32x32 grid for the FIRST cell whose mapped property is 0x77. */
int zt_spawn_cell_12b6(const ZTBus *bus, ZTSpawnR6 *out);
#endif
