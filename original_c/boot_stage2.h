#ifndef ZT_BOOT_STAGE2_H
#define ZT_BOOT_STAGE2_H
#include "reset_reference.h"
#include <stdint.h>
#include <stddef.h>

enum ZTStage2Status {
    ZT_STAGE2_OK = 0, ZT_STAGE2_BAD_BUS = -1,
    ZT_STAGE2_Z80_TIMEOUT = -2, ZT_STAGE2_VDP_TIMEOUT = -3
};
typedef struct {
    uint32_t next_pc;
    unsigned did_initial_ram_clear;
    unsigned ram_clear_words;
    unsigned ram_clear_longs;
} ZTEarlyResult;

/* Verified C translations of specific M68000 operations, not an emulated CPU.
   Writes are big-endian Genesis bus transactions. Registers/flags/cycles outside
   this narrow block are NOT simulated. Calls made by later code remain separate. */
int zt_early_690(const ZTBus *bus, ZTEarlyResult *result);
void zt_ram_clear_bd2(const ZTBus *bus); /* A7 fixed at FF:F000 by 0x690/0x976 */
uint32_t zt_probe_a3c(const ZTBus *bus); /* calls read16(C00008) 10000 times */
uint32_t zt_step_seed_a5c(uint32_t seed);
/* VDP register table loader at BF2..C59; both data tables read from ROM. */
int zt_vdp_init_bf2(const uint8_t *rom, size_t len, const ZTBus *bus);
/* Translate 0x976 through 0xA05. Stops BEFORE subroutine at 0x8F8. */
int zt_setup_976_to_a06(const ZTBus *bus, unsigned poll_limit);
/* The first instructions of VBlank 0xAA2..0xACB: counter updates and gate. */
int zt_vblank_prefix_aa2(const ZTBus *bus, int *body_enabled);
#endif
