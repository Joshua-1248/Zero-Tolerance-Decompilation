#ifndef ZT_NATIVE_Z80_R164_H
#define ZT_NATIVE_Z80_R164_H
/* R164: data model for the register-level C reconstruction of the ORIGINAL
 * Zero Tolerance Z80 sound driver (ROM $058F78..$05A803, uploaded by the
 * original 68000 code at $0C5C30) and of the standard Genesis Z80 init stub.
 *
 * Like src/native_m68k_rt_r158.h this is not an emulator: there is no opcode
 * fetch or decoder.  tools/z80tc generates one C function per Z80 program in
 * which every original instruction is a labelled C block.  The function is
 * re-entrant: it runs until the virtual T-state target `until`, stores the
 * resume PC and returns, so the host can interleave it with the 68000 and the
 * sound chips on the original clock ratio (Z80 = 68000 x 7/15).
 *
 * Memory map (Genesis Z80 side):
 *   $0000-$3FFF  8 KiB sound RAM (mirrored)
 *   $4000-$5FFF  YM2612 ports 0-3 (reads: status incl. Timer A/B flags)
 *   $6000-$60FF  68000 bank register (9 serial writes of bit 0)
 *   $7F11        SN76489 PSG
 *   $8000-$FFFF  32 KiB window into 68000 space (bank<<15), +3 T wait */
#include <stdint.h>

typedef struct ZTZ80 ZTZ80;
typedef struct {
    void *user;
    /* t = Z80 T-state timestamp of the access */
    void (*ym_write)(void *user, int64_t t, unsigned port, uint8_t value);
    uint8_t (*ym_read)(void *user, int64_t t, unsigned port);
    void (*psg_write)(void *user, int64_t t, uint8_t value);
    uint8_t (*bus_read)(void *user, uint32_t addr68k);           /* $8000 window */
    void (*bus_write)(void *user, uint32_t addr68k, uint8_t value);
} ZTZ80Bus;

struct ZTZ80 {
    uint8_t a, f, b, c, d, e, h, l;
    uint8_t a_, f_, b_, c_, d_, e_, h_, l_;
    uint16_t ix, iy, sp, pc;
    uint8_t i, r, iff1, iff2, im, ei_delay, halted;
    int64_t t, until;           /* T-states */
    int64_t int_until;          /* INT line asserted while t < int_until */
    uint32_t bank;              /* 68000 bank base (bits 23..15) */
    unsigned bank_shift;
    uint8_t *ram;               /* 8 KiB */
    ZTZ80Bus bus;
    int program;                /* ZT_Z80_PROG_* chosen at reset release */
    int fault;
    uint16_t fault_pc;
    uint32_t fault_info;
};

#define ZT_Z80_PROG_NONE   0
#define ZT_Z80_PROG_STUB   1   /* standard Genesis init stub (from $00028E table) */
#define ZT_Z80_PROG_DRIVER 2   /* Zero Tolerance sound driver */

/* ---- flags ---- */
#define ZF_C 0x01u
#define ZF_N 0x02u
#define ZF_P 0x04u
#define ZF_X 0x08u
#define ZF_H 0x10u
#define ZF_Y 0x20u
#define ZF_Z 0x40u
#define ZF_S 0x80u

static inline unsigned zt_z80_parity(unsigned v) {
    v &= 0xFFu; v ^= v >> 4; v ^= v >> 2; v ^= v >> 1;
    return (v & 1u) ? 0u : ZF_P;
}
static inline uint8_t zt_z80_szp(unsigned r) {
    r &= 0xFFu;
    return (uint8_t)((r & (ZF_S | ZF_X | ZF_Y)) | (r ? 0u : ZF_Z) | zt_z80_parity(r));
}

/* ---- memory ---- */
static inline uint8_t zt_z80_rd(ZTZ80 *z, uint16_t a) {
    if(a < 0x4000u) return z->ram[a & 0x1FFFu];
    if(a < 0x6000u) return z->bus.ym_read ? z->bus.ym_read(z->bus.user, z->t, a & 3u) : 0u;
    if(a >= 0x8000u) {
        z->t += 3;   /* average 68000-bus wait states (as documented by GPGX) */
        return z->bus.bus_read ? z->bus.bus_read(z->bus.user, z->bank | (a & 0x7FFFu)) : 0xFFu;
    }
    return 0xFFu;
}
static inline void zt_z80_wr(ZTZ80 *z, uint16_t a, uint8_t v) {
    if(a < 0x4000u) { z->ram[a & 0x1FFFu] = v; return; }
    if(a < 0x6000u) { if(z->bus.ym_write) z->bus.ym_write(z->bus.user, z->t, a & 3u, v); return; }
    if(a < 0x6100u) {   /* bank register: shift in bit 0 as A15..A23 */
        z->bank = ((z->bank >> 1) | ((uint32_t)(v & 1u) << 23)) & 0xFF8000u;
        return;
    }
    if(a == 0x7F11u || a == 0x7F13u || a == 0x7F15u || a == 0x7F17u) {
        if(z->bus.psg_write) z->bus.psg_write(z->bus.user, z->t, v);
        return;
    }
    if(a >= 0x8000u) {
        z->t += 3;
        if(z->bus.bus_write) z->bus.bus_write(z->bus.user, z->bank | (a & 0x7FFFu), v);
    }
}
static inline uint16_t zt_z80_rd16(ZTZ80 *z, uint16_t a) {
    uint16_t lo = zt_z80_rd(z, a);
    return (uint16_t)(lo | ((uint16_t)zt_z80_rd(z, (uint16_t)(a + 1u)) << 8));
}
static inline void zt_z80_wr16(ZTZ80 *z, uint16_t a, uint16_t v) {
    zt_z80_wr(z, a, (uint8_t)v); zt_z80_wr(z, (uint16_t)(a + 1u), (uint8_t)(v >> 8));
}
static inline void zt_z80_push(ZTZ80 *z, uint16_t v) {
    z->sp = (uint16_t)(z->sp - 2u); zt_z80_wr16(z, z->sp, v);
}
static inline uint16_t zt_z80_pop(ZTZ80 *z) {
    uint16_t v = zt_z80_rd16(z, z->sp); z->sp = (uint16_t)(z->sp + 2u); return v;
}

/* ---- ALU ---- */
static inline void zt_z80_add8(ZTZ80 *z, uint8_t v, unsigned carry) {
    unsigned a = z->a, r = a + v + carry;
    z->f = (uint8_t)((r & (ZF_S | ZF_X | ZF_Y)) | ((r & 0xFFu) ? 0u : ZF_Z) |
           (((a ^ v ^ r) & 0x10u) ? ZF_H : 0u) |
           ((((a ^ ~v) & (a ^ r)) & 0x80u) ? ZF_P : 0u) | (r > 0xFFu ? ZF_C : 0u));
    z->a = (uint8_t)r;
}
static inline uint8_t zt_z80_sub8f(ZTZ80 *z, uint8_t v, unsigned carry, int store) {
    unsigned a = z->a, r = a - v - carry;
    z->f = (uint8_t)((r & ZF_S) | ((r & 0xFFu) ? 0u : ZF_Z) | ZF_N |
           (((a ^ v ^ r) & 0x10u) ? ZF_H : 0u) |
           ((((a ^ v) & (a ^ r)) & 0x80u) ? ZF_P : 0u) | ((r & 0x100u) ? ZF_C : 0u) |
           ((store ? r : v) & (ZF_X | ZF_Y)));
    if(store) z->a = (uint8_t)r;
    return (uint8_t)r;
}
static inline void zt_z80_alu(ZTZ80 *z, unsigned op, uint8_t v) {
    switch(op) {
    case 0: zt_z80_add8(z, v, 0); break;
    case 1: zt_z80_add8(z, v, z->f & ZF_C); break;
    case 2: (void)zt_z80_sub8f(z, v, 0, 1); break;
    case 3: (void)zt_z80_sub8f(z, v, z->f & ZF_C, 1); break;
    case 4: z->a &= v; z->f = (uint8_t)(zt_z80_szp(z->a) | ZF_H); break;
    case 5: z->a ^= v; z->f = zt_z80_szp(z->a); break;
    case 6: z->a |= v; z->f = zt_z80_szp(z->a); break;
    default: (void)zt_z80_sub8f(z, v, 0, 0); break;
    }
}
static inline uint8_t zt_z80_inc8(ZTZ80 *z, uint8_t v) {
    uint8_t r = (uint8_t)(v + 1u);
    z->f = (uint8_t)((z->f & ZF_C) | (r & (ZF_S | ZF_X | ZF_Y)) | (r ? 0u : ZF_Z) |
           ((r & 0x0Fu) == 0 ? ZF_H : 0u) | (r == 0x80u ? ZF_P : 0u));
    return r;
}
static inline uint8_t zt_z80_dec8(ZTZ80 *z, uint8_t v) {
    uint8_t r = (uint8_t)(v - 1u);
    z->f = (uint8_t)((z->f & ZF_C) | ZF_N | (r & (ZF_S | ZF_X | ZF_Y)) | (r ? 0u : ZF_Z) |
           ((v & 0x0Fu) == 0 ? ZF_H : 0u) | (v == 0x80u ? ZF_P : 0u));
    return r;
}
static inline uint8_t zt_z80_rot(ZTZ80 *z, unsigned op, uint8_t v) {
    unsigned c, r;
    switch(op) {
    case 0: c = v >> 7; r = (unsigned)(v << 1) | c; break;             /* RLC */
    case 1: c = v & 1u; r = (v >> 1) | (c << 7); break;                /* RRC */
    case 2: c = v >> 7; r = (unsigned)(v << 1) | (z->f & ZF_C); break; /* RL */
    case 3: c = v & 1u; r = (v >> 1) | ((z->f & ZF_C) << 7); break;    /* RR */
    case 4: c = v >> 7; r = (unsigned)(v << 1); break;                 /* SLA */
    case 5: c = v & 1u; r = (v >> 1) | (v & 0x80u); break;             /* SRA */
    case 6: c = v >> 7; r = (unsigned)(v << 1) | 1u; break;            /* SLL */
    default: c = v & 1u; r = v >> 1; break;                            /* SRL */
    }
    z->f = (uint8_t)(zt_z80_szp(r) | (c ? ZF_C : 0u));
    return (uint8_t)r;
}
static inline void zt_z80_bit(ZTZ80 *z, unsigned b, uint8_t v) {
    unsigned r = v & (1u << b);
    z->f = (uint8_t)((z->f & ZF_C) | ZF_H | (r ? 0u : (ZF_Z | ZF_P)) | (r & ZF_S) | (v & (ZF_X | ZF_Y)));
}
static inline uint16_t zt_z80_add16(ZTZ80 *z, uint16_t a, uint16_t b) {
    uint32_t r = (uint32_t)a + b;
    z->f = (uint8_t)((z->f & (ZF_S | ZF_Z | ZF_P)) | (((a ^ b ^ r) & 0x1000u) ? ZF_H : 0u) |
           ((r >> 8) & (ZF_X | ZF_Y)) | (r > 0xFFFFu ? ZF_C : 0u));
    return (uint16_t)r;
}
static inline uint16_t zt_z80_adc16(ZTZ80 *z, uint16_t a, uint16_t b, int sub) {
    unsigned c = z->f & ZF_C;
    uint32_t r = sub ? (uint32_t)a - b - c : (uint32_t)a + b + c;
    unsigned ov = sub ? (((a ^ b) & (a ^ r)) & 0x8000u) : (((a ^ ~b) & (a ^ r)) & 0x8000u);
    z->f = (uint8_t)(((r >> 8) & (ZF_S | ZF_X | ZF_Y)) | ((r & 0xFFFFu) ? 0u : ZF_Z) |
           (((a ^ b ^ r) & 0x1000u) ? ZF_H : 0u) | (ov ? ZF_P : 0u) | (sub ? ZF_N : 0u) |
           ((r & 0x10000u) ? ZF_C : 0u));
    return (uint16_t)r;
}
static inline void zt_z80_daa(ZTZ80 *z) {
    unsigned a = z->a, corr = 0, c = z->f & ZF_C;
    if((z->f & ZF_H) || (a & 0x0Fu) > 9u) corr |= 0x06u;
    if(c || a > 0x99u) { corr |= 0x60u; c = ZF_C; }
    if(z->f & ZF_N) {
        unsigned h = (z->f & ZF_H) && (a & 0x0Fu) < 6u;
        a = (a - corr) & 0xFFu;
        z->f = (uint8_t)(zt_z80_szp(a) | ZF_N | c | (h ? ZF_H : 0u));
    } else {
        unsigned h = (a & 0x0Fu) > 9u;
        a = (a + corr) & 0xFFu;
        z->f = (uint8_t)(zt_z80_szp(a) | c | (h ? ZF_H : 0u));
    }
    z->a = (uint8_t)a;
}

/* Generated programs (src/native_z80_r164_gen.c). */
void zt_z80_run_driver(ZTZ80 *z);
void zt_z80_run_stub(ZTZ80 *z);
int zt_z80_is_driver(const uint8_t *ram, const uint8_t *rom, uint32_t rom_len);
int zt_z80_is_stub(const uint8_t *ram, const uint8_t *rom, uint32_t rom_len);
#endif
