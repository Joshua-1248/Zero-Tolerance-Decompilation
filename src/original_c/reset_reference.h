#ifndef ZT_RESET_REFERENCE_H
#define ZT_RESET_REFERENCE_H
#include <stddef.h>
#include <stdint.h>

typedef struct {
    void *context;
    uint8_t (*read8)(void *context, uint32_t address);
    uint16_t (*read16)(void *context, uint32_t address);
    uint32_t (*read32)(void *context, uint32_t address);
    void (*write8)(void *context, uint32_t address, uint8_t value);
    void (*write16)(void *context, uint32_t address, uint16_t value);
    void (*write32)(void *context, uint32_t address, uint32_t value);
    void (*set_sr)(void *context, uint16_t value);
} ZTBus;

enum ZTResetResult { ZT_RESET_COMPLETED = 0, ZT_RESET_SKIPPED = 1,
                     ZT_RESET_BAD_INPUT = -1, ZT_RESET_Z80_TIMEOUT = -2 };

/* C translation of retail ROM's 0x200..0x28D routine ONLY.
   This traces bus-visible writes. This is neither the full game nor
   an executable Genesis emulator or a cycle-accurate CPU implementation.
   A compatible callback implementation supplies memory-mapped I/O. */
int zt_reset_reference(const uint8_t *rom, size_t len, const ZTBus *bus);
#endif
