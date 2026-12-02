#include "native_original_bulk.h"
#include <stddef.h>
#include <stdint.h>

/* The original R91 instruction listing is
 * reference/ZeroTolerance_RE_R91/asm/vdp_bulk_transfer_r62_decoded.asm.
 * Reject input whose original DBF counts would be pathological, or whose
 * source lies outside the known 2 MiB retail cartridge. Rejection occurs
 * before VDP writes; the original game uses a verified ROM descriptor. */
#define RETAIL_END 0x200000u
#define MAX_TILE_WORDS 262144u
#define MAX_LONG_GROUPS 8192u

static uint32_t command_from_word(uint16_t address) {
    return ((uint32_t)(0x4000u | (address & 0x3FFFu)) << 16u) |
           (uint32_t)(address >> 14u);
}

int zt_native_original_bulk_1f72(const ZTBus *bus, ZT44MenuRegs *r) {
    uint32_t base, table, packed_base, packed_bytes, groups, word_count;
    uint16_t rows, cols, d0, d1, d3, slope, count;
    int16_t relative;
    if (!bus || !r || !bus->read16 || !bus->read32 || !bus->write16 ||
        !bus->write32) return -1;
    base = r->a0;
    if ((base & 1u) || base > RETAIL_END - 8u) return -2;
    groups = bus->read16(bus->context, base);
    relative = (int16_t)bus->read16(bus->context,base + 2u);
    cols = bus->read16(bus->context,base + 4u);
    rows = bus->read16(bus->context,base + 6u);
    /* The CPU's 16-bit DBF with zero header would execute 65536 steps.
     * The native path supports nonzero, bounded cartridge descriptors only. */
    if (!cols || !rows || (uint64_t)cols * rows > MAX_TILE_WORDS ||
        groups > MAX_LONG_GROUPS) return -3;
    table = base + 8u;
    word_count = (uint32_t)cols * rows;
    if ((uint64_t)table + (uint64_t)word_count*2u > RETAIL_END) return -4;
    /* ADDA.W sign extends displacement; then each of eight MOVELs advances A0. */
    packed_base = (uint32_t)((int64_t)(uint64_t)base + relative);
    packed_bytes = groups * 32u;
    if ((packed_base & 1u) || packed_base > RETAIL_END ||
        packed_bytes > RETAIL_END - packed_base) return -5;
    /* On the original 68000, 16-bit arithmetic leaves upper register words
     * unchanged, and MOVEM.W preserves D0/D1 through the row loop. */
    d0 = (uint16_t)r->d0;
    d1 = (uint16_t)r->d1;
    d3 = (uint16_t)r->d3;
    slope = (uint16_t)((d0 >> 5u) + d3);
    for (uint32_t row=0; row<rows; ++row) {
        bus->write32(bus->context,0xC00004u,command_from_word(d1));
        d1 = (uint16_t)(d1 + 0x80u);
        for (uint32_t col=0; col<cols; ++col) {
            uint16_t tile = bus->read16(bus->context, table);
            table += 2u;
            bus->write16(bus->context,0xC00000u,(uint16_t)(tile + slope));
        }
    }
    bus->write32(bus->context,0xC00004u,command_from_word(d0));
    count = (uint16_t)groups;
    d0 = (uint16_t)(d0 + (uint16_t)(count << 5u));
    for (uint32_t group=0; group<groups; ++group) {
        for (unsigned n=0;n<8u;++n) {
            bus->write32(bus->context,0xC00000u,
                bus->read32(bus->context,packed_base));
            packed_base += 4u;
        }
    }
    r->a0 = packed_base;
    r->a1 = table;
    r->d0 = (r->d0 & 0xFFFF0000u) | d0;
    /* After SWAP and MOVE.W D0,D1 the 32-bit VDP command is based
     * on the ORIGINAL D0, not the advanced D0. */
    r->d1 = command_from_word((uint16_t)((d0 - (uint16_t)(count << 5u)) & 0xFFFFu));
    r->d6 = (r->d6 & 0xFFFF0000u) | 0xFFFFu;
    r->d7 = (r->d7 & 0xFFFF0000u) | 0xFFFFu;
    return 0;
}
