#include "boot_stage2.h"

#define RAM_BASE 0xFF0000u
#define VDP_DATA 0xC00000u
#define VDP_CTRL 0xC00004u
#define VDP_HV   0xC00008u

static int valid_rw(const ZTBus *b) {
    return b && b->read8 && b->read16 && b->write8 && b->write16 && b->write32;
}

/* ROM 0xBD2..0xBF1: CMPA.L A7,A0 / CLR.W (A0)+ loop, then 1024 CLR.L.
   A7 is reset to 0xFFF000 before both verified callers.  The first 0x18 bytes
   of RAM are intentionally not cleared by this routine. */
void zt_ram_clear_bd2(const ZTBus *b) {
    uint32_t a;
    if (!b || !b->write16 || !b->write32) return;
    for (a = RAM_BASE + 0x18u; a < 0xFFF000u; a += 2u)
        b->write16(b->context, a, 0);
    for (a = 0xFFF000u; a < 0x1000000u; a += 4u)
        b->write32(b->context, a, 0);
}

/* ROM 0x690..0x6DF; control returns by JMP to 0x976. */
int zt_early_690(const ZTBus *b, ZTEarlyResult *r) {
    if (!r || !valid_rw(b) || !b->set_sr) return ZT_STAGE2_BAD_BUS;
    *r = (ZTEarlyResult){0};
    b->set_sr(b->context, 0x2700u);
    if (b->read16(b->context, RAM_BASE + 4u) == 0u) {
        zt_ram_clear_bd2(b);
        b->write16(b->context, RAM_BASE+4u, 0xFFFFu);
        b->write32(b->context, RAM_BASE+0xAu, 0x5F5F5F5Fu);
        b->write32(b->context, RAM_BASE+0xEu, 0x5F5F5F5Fu);
        b->write8(b->context, RAM_BASE+0x12u, 0x5Fu);
        b->write8(b->context, RAM_BASE+0x13u, 0x00u);
        b->write16(b->context, RAM_BASE+0x14u, 0x000Fu);
        b->write16(b->context, RAM_BASE+0x16u, 0x0000u);
        r->did_initial_ram_clear = 1u;
        r->ram_clear_words = (unsigned)((0xFFF000u-(RAM_BASE+0x18u))/2u);
        r->ram_clear_longs = 1024u;
    }
    r->next_pc = 0x976u;
    return ZT_STAGE2_OK;
}

/* ROM 0xA3C..0xA5B.  EXT.L D1 means the 16-bit HV counter is signed. */
uint32_t zt_probe_a3c(const ZTBus *b) {
    uint32_t d0 = 0x82647359u;
    unsigned i;
    if (!b || !b->read16 || !b->write32) return 0;
    for (i=0; i<10000u; ++i) {
        uint16_t w = b->read16(b->context, VDP_HV);
        int32_t signed_sample = (int32_t)(int16_t)w;
        d0 += (uint32_t)signed_sample;
    }
    b->write32(b->context, RAM_BASE+6u, d0);
    return d0;
}

/* ROM 0xA5C..0xA85, exact 32-bit arithmetic of MULU, SWAP, CLR.W, ADD.L.
   This is the ROM's integer seed update, NOT libc rand(). */
uint32_t zt_step_seed_a5c(uint32_t seed) {
    uint32_t low = seed & 0xFFFFu;
    uint32_t high = seed >> 16;
    uint32_t d2 = low * 0xE673u;
    d2 += ((high * 0xE673u) & 0xFFFFu) << 16;
    d2 += ((low * 0xBB40u) & 0xFFFFu) << 16;
    return d2 + 1u;
}

/* 0xBF2..0xC59, select 19-word VDP register table based on FF291C.
   0x2298 / 0x2272 are ROM offsets, derived from LEA d16(PC) instructions. */
int zt_vdp_init_bf2(const uint8_t *rom, size_t len, const ZTBus *b) {
    size_t off; unsigned i;
    if (!rom || len < 0x22BEu || !valid_rw(b)) return ZT_STAGE2_BAD_BUS;
    off = b->read16(b->context, RAM_BASE+0x291Cu) == 0x2100u
        ? 0x2298u : 0x2272u;
    for (i=0; i<19u; ++i) {
        uint16_t w = ((uint16_t)rom[off+2u*i]<<8) | rom[off+2u*i+1u];
        b->write16(b->context, VDP_CTRL, w);
    }
    b->write32(b->context, VDP_CTRL, 0x78000002u);
    b->write32(b->context, VDP_DATA, 0u);
    b->write32(b->context, VDP_DATA, 0u);
    b->write32(b->context, VDP_CTRL, 0x7C000002u);
    b->write32(b->context, VDP_DATA, 0u);
    b->write32(b->context, VDP_CTRL, 0x40000010u);
    b->write32(b->context, VDP_DATA, 0u);
    return ZT_STAGE2_OK;
}

/* ROM 0x976..0xA05: port directions, bus request, RAM clear, timer seed,
   VDP data fills, wait on VDP status. Subsequent JSR $8F8 and calls NOT run. */
int zt_setup_976_to_a06(const ZTBus *b, unsigned poll_limit) {
    unsigned n;
    if (!valid_rw(b) || poll_limit == 0) return ZT_STAGE2_BAD_BUS;
    b->write16(b->context, VDP_CTRL, 0x8F02u);
    b->write16(b->context, 0xA11100u, 0x0100u);
    b->write16(b->context, 0xA11200u, 0x0100u);
    for (n=0; n<poll_limit; ++n) {
        if ((b->read8(b->context, 0xA11100u) & 1u) == 0u) break;
    }
    if (n==poll_limit) return ZT_STAGE2_Z80_TIMEOUT;
    b->write8(b->context, 0xA10009u, 0x40u);
    b->write8(b->context, 0xA1000Bu, 0x40u);
    b->write8(b->context, 0xA1000Du, 0x40u);
    zt_ram_clear_bd2(b);
    (void)zt_probe_a3c(b);
    b->write32(b->context, VDP_CTRL, 0xC0000000u);
    for (n=0; n<32u; ++n) b->write32(b->context, VDP_DATA, 0u);
    b->write32(b->context, VDP_CTRL, 0x40000000u);
    for (n=0; n<16384u; ++n) b->write32(b->context, VDP_DATA, 0u);
    for (n=0; n<poll_limit; ++n) {
        if ((b->read16(b->context, VDP_CTRL) & 0x0002u)==0u) break;
    }
    return n==poll_limit ? ZT_STAGE2_VDP_TIMEOUT : ZT_STAGE2_OK;
}

/* ROM 0xAA2..0xACB. Rest of VBlank must be implemented independently.
   We do not pretend this accounts for the DMA/palette/interrupt epilogue. */
int zt_vblank_prefix_aa2(const ZTBus *b, int *body_enabled) {
    uint16_t v;
    if (!valid_rw(b) || !body_enabled) return ZT_STAGE2_BAD_BUS;
    v = b->read16(b->context, RAM_BASE);
    b->write16(b->context, RAM_BASE, (uint16_t)(v+1u));
    v = b->read16(b->context, RAM_BASE+0x2916u);
    b->write16(b->context, RAM_BASE+0x2916u, (uint16_t)(v+1u));
    v = b->read16(b->context, RAM_BASE+0x8CCu);
    b->write16(b->context, RAM_BASE+0x8CCu, (uint16_t)(v-1u));
    v = b->read16(b->context, RAM_BASE+0x2718u);
    if (v != 0u)
        b->write16(b->context, RAM_BASE+0x2718u, (uint16_t)(v-1u));
    *body_enabled = b->read16(b->context, RAM_BASE+2u) != 0u;
    return ZT_STAGE2_OK;
}
