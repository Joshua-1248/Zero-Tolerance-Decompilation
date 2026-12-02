#ifndef ZT_NATIVE_M68K_RT_R158_H
#define ZT_NATIVE_M68K_RT_R158_H
/* R158: explicit Motorola 68000 register, condition-code and memory semantics
 * for the register-level C reconstructions of original Zero Tolerance ROM
 * routines (src/native_view_r158_gen.c).  This is NOT an emulator: there is no
 * instruction decoder, no fetch from ROM, no cycle model, no exceptions and no
 * interrupts.  It only provides the data model that the reconstructed C
 * statements operate on (D0-D7/A0-A7, X/N/Z/V/C, big-endian 64 KiB work RAM and
 * read-only access to ROM *data tables* of the user's own cartridge image).
 *
 * Hardware ports are never touched: VDP/IO accesses are routed to optional
 * host callbacks, or recorded as a fault so tests can prove they don't occur. */
#include <stddef.h>
#include <stdint.h>

typedef struct ZTCpu ZTCpu;
typedef uint32_t (*ZTCpuIoRead)(ZTCpu *c, uint32_t addr, unsigned size);
typedef void (*ZTCpuIoWrite)(ZTCpu *c, uint32_t addr, uint32_t value, unsigned size);

struct ZTCpu {
    uint32_t d[8], a[8];
    uint32_t usp;           /* R164: MOVE USP (reset code only) */
    unsigned x, n, z, v, cf;
    uint8_t *ram;               /* 65,536 bytes, big-endian, $FF0000-$FFFFFF */
    const uint8_t *rom;         /* user ROM image (data tables only) */
    uint32_t rom_len;
    ZTCpuIoRead io_read;        /* optional */
    ZTCpuIoWrite io_write;      /* optional */
    void *user;
    int fault;
    uint32_t fault_pc, fault_info;
    uint32_t last_pc;
    uint64_t steps, step_limit;
    uint8_t *footprint;   /* optional 64 KiB map: bit0 read-before-write, bit1 written */
    /* Timing model: estimated 68000 cycles (fixed instruction timing plus
     * shift/MOVEM/branch adjustments; DIVS/MULS use representative costs;
     * no bus wait states or DMA stalls).  When cycles reach irq_at and the
     * SR interrupt mask permits irq_level, irq() runs at an instruction
     * boundary, exactly where the original 68000 could be interrupted. */
    int64_t cycles, irq_at;
    unsigned imask, irq_level, in_irq;
    void (*irq)(ZTCpu *c);
    /* R177: VDP raster event serviced at original instruction boundaries.
     * This does NOT dispatch the as-yet-unreconstructed level-4 handler. */
    int64_t raster_at;
    void (*raster_hook)(ZTCpu *c);
    int (*ram_write16_filter)(ZTCpu *,uint32_t,uint16_t); /* opt-in native ammo cheat */
};

static inline void zt_cpu_fault(ZTCpu *c, uint32_t pc, uint32_t info) {
    if(!c->fault) { c->fault = 1; c->fault_pc = pc; c->fault_info = info; }
}
#define FAULT(c,pc,info) zt_cpu_fault((c),(pc),(info))
static inline void zt_cpu_poll_irq(ZTCpu *c) {
    if(c->irq && !c->in_irq && c->cycles >= c->irq_at && c->irq_level > c->imask)
        c->irq(c);
}
#define STEP(c,pc,cyc) do { (c)->last_pc=(pc); (c)->cycles+=(cyc); \
    if((c)->raster_hook && (c)->cycles >= (c)->raster_at) (c)->raster_hook(c); \
    if((c)->cycles >= (c)->irq_at) zt_cpu_poll_irq(c); \
    if((c)->fault) return; \
    if(++(c)->steps > (c)->step_limit) { FAULT((c),(pc),0xDEADu); return; } } while(0)

/* ---- memory ------------------------------------------------------------ */
static inline void zt_mem_touch(ZTCpu *c, uint32_t o, unsigned n, int write) {
    for(unsigned i = 0; i < n; i++) {
        uint8_t *f = &c->footprint[(o + i) & 0xFFFFu];
        if(write) *f |= 2u; else if(!(*f & 2u)) *f |= 1u;
    }
}
static inline uint32_t zt_mem_rd8(ZTCpu *c, uint32_t a) {
    a &= 0xFFFFFFu;
    if(a >= 0xE00000u) { if(c->footprint) zt_mem_touch(c, a, 1, 0); return c->ram[a & 0xFFFFu]; }
    if(a < c->rom_len) return c->rom[a];
    if(c->io_read) return c->io_read(c, a, 1) & 0xFFu;
    zt_cpu_fault(c, c->last_pc, a); return 0;
}
static inline uint32_t zt_mem_rd16(ZTCpu *c, uint32_t a) {
    a &= 0xFFFFFFu;
    if(a & 1u) { zt_cpu_fault(c, c->last_pc, a | 0x80000000u); return 0; }
    if(a >= 0xE00000u) { uint32_t o=a&0xFFFFu; if(c->footprint) zt_mem_touch(c, o, 2, 0); return ((uint32_t)c->ram[o]<<8)|c->ram[(o+1u)&0xFFFFu]; }
    if(a + 1u < c->rom_len) return ((uint32_t)c->rom[a]<<8)|c->rom[a+1u];
    if(c->io_read) return c->io_read(c, a, 2) & 0xFFFFu;
    zt_cpu_fault(c, c->last_pc, a); return 0;
}
static inline uint32_t zt_mem_rd32(ZTCpu *c, uint32_t a) {
    uint32_t hi = zt_mem_rd16(c, a);
    return (hi << 16) | zt_mem_rd16(c, a + 2u);
}
static inline void zt_mem_wr8(ZTCpu *c, uint32_t a, uint32_t v) {
    a &= 0xFFFFFFu;
    if(a >= 0xE00000u) { if(c->footprint) zt_mem_touch(c, a, 1, 1); c->ram[a & 0xFFFFu] = (uint8_t)v; return; }
    if(c->io_write) { c->io_write(c, a, v & 0xFFu, 1); return; }
    zt_cpu_fault(c, c->last_pc, a);
}
static inline void zt_mem_wr16(ZTCpu *c, uint32_t a, uint32_t v) {
    a &= 0xFFFFFFu;
    if(a & 1u) { zt_cpu_fault(c, c->last_pc, a | 0x80000000u); return; }
    if(a >= 0xE00000u) { uint32_t o=a&0xFFFFu;
        if(o>=0x1038u && o<=0x1048u && ((o-0x1038u)&3u)==0u &&
           c->ram_write16_filter && c->ram_write16_filter(c,o,(uint16_t)v)) return;
        if(c->footprint) zt_mem_touch(c, o, 2, 1);
        c->ram[o]=(uint8_t)(v>>8); c->ram[(o+1u)&0xFFFFu]=(uint8_t)v; return; }
    if(c->io_write) { c->io_write(c, a, v & 0xFFFFu, 2); return; }
    zt_cpu_fault(c, c->last_pc, a);
}
static inline void zt_mem_wr32(ZTCpu *c, uint32_t a, uint32_t v) {
    zt_mem_wr16(c, a, v >> 16); zt_mem_wr16(c, a + 2u, v & 0xFFFFu);
}
#define RD8(c,a)  zt_mem_rd8((c),(uint32_t)(a))
#define RD16(c,a) zt_mem_rd16((c),(uint32_t)(a))
#define RD32(c,a) zt_mem_rd32((c),(uint32_t)(a))
#define WR8(c,a,v)  zt_mem_wr8((c),(uint32_t)(a),(uint32_t)(v))
#define WR16(c,a,v) zt_mem_wr16((c),(uint32_t)(a),(uint32_t)(v))
#define WR32(c,a,v) zt_mem_wr32((c),(uint32_t)(a),(uint32_t)(v))
#define PUSH32(c,v) do { (c)->a[7]-=4u; WR32((c),(c)->a[7],(v)); } while(0)

/* ---- condition codes --------------------------------------------------- */
static inline uint32_t zt_mask(unsigned size) {
    return size == 1 ? 0xFFu : size == 2 ? 0xFFFFu : 0xFFFFFFFFu;
}
static inline uint32_t zt_msb(unsigned size) {
    return size == 1 ? 0x80u : size == 2 ? 0x8000u : 0x80000000u;
}
static inline void FLAGS_NZ(ZTCpu *c, uint32_t v, unsigned size) {
    c->n = (v & zt_msb(size)) != 0; c->z = (v & zt_mask(size)) == 0;
}
static inline uint32_t ADD_FLAGS(ZTCpu *c, uint32_t d, uint32_t s, unsigned size) {
    const uint32_t m = zt_mask(size), h = zt_msb(size);
    uint32_t r;
    d &= m; s &= m; r = (d + s) & m;
    c->n = (r & h) != 0; c->z = r == 0;
    c->v = ((~(d ^ s) & (d ^ r)) & h) != 0;
    c->cf = c->x = (size == 4) ? (r < d) : (((d + s) & ~m) != 0);
    return r;
}
static inline uint32_t SUB_FLAGS(ZTCpu *c, uint32_t d, uint32_t s, unsigned size, int setx) {
    const uint32_t m = zt_mask(size), h = zt_msb(size);
    uint32_t r;
    d &= m; s &= m; r = (d - s) & m;
    c->n = (r & h) != 0; c->z = r == 0;
    c->v = (((d ^ s) & (d ^ r)) & h) != 0;
    c->cf = s > d;
    if(setx) c->x = c->cf;
    return r;
}
#define CC_HI(c) (!(c)->cf && !(c)->z)
#define CC_LS(c) ((c)->cf || (c)->z)
#define CC_CC(c) (!(c)->cf)
#define CC_CS(c) ((c)->cf)
#define CC_NE(c) (!(c)->z)
#define CC_EQ(c) ((c)->z)
#define CC_VC(c) (!(c)->v)
#define CC_VS(c) ((c)->v)
#define CC_PL(c) (!(c)->n)
#define CC_MI(c) ((c)->n)
#define CC_GE(c) ((c)->n == (c)->v)
#define CC_LT(c) ((c)->n != (c)->v)
#define CC_GT(c) (!(c)->z && (c)->n == (c)->v)
#define CC_LE(c) ((c)->z || (c)->n != (c)->v)

static inline uint32_t SR_GET(ZTCpu *c) {
    return 0x2000u | ((c->imask & 7u) << 8) | (c->x << 4) | (c->n << 3) | (c->z << 2) | (c->v << 1) | c->cf;
}
static inline void SR_SET(ZTCpu *c, uint32_t v) {
    /* Supervisor/trace bits have no native meaning; the interrupt mask is
     * kept because the original code masks the VBlank IRQ around VDP work. */
    c->x = (v >> 4) & 1u; c->n = (v >> 3) & 1u; c->z = (v >> 2) & 1u;
    c->v = (v >> 1) & 1u; c->cf = v & 1u;
    c->imask = (v >> 8) & 7u;
}
static inline void SR_AND(ZTCpu *c, uint32_t v) { SR_SET(c, SR_GET(c) & v); }
static inline void SR_OR(ZTCpu *c, uint32_t v) { SR_SET(c, SR_GET(c) | v); }
static inline void SR_EOR(ZTCpu *c, uint32_t v) { SR_SET(c, SR_GET(c) ^ v); }

/* ---- shifts/rotates (68000: count 0..63; count 0 clears C, keeps X) ---- */
static inline unsigned zt_bits(unsigned size) { return size * 8u; }
static inline uint32_t SHIFT_LSL(ZTCpu *c, uint32_t v, unsigned n, unsigned size) {
    const uint32_t m = zt_mask(size); const unsigned b = zt_bits(size);
    v &= m;
    if(n == 0) { c->cf = 0; c->v = 0; FLAGS_NZ(c, v, size); return v; }
    if(n > b) { c->cf = c->x = 0; v = 0; }
    else { c->cf = c->x = (unsigned)((((uint64_t)v) >> (b - n)) & 1u); v = (uint32_t)((((uint64_t)v) << n) & m); }
    c->v = 0; FLAGS_NZ(c, v, size); return v;
}
static inline uint32_t SHIFT_LSR(ZTCpu *c, uint32_t v, unsigned n, unsigned size) {
    const uint32_t m = zt_mask(size); const unsigned b = zt_bits(size);
    v &= m;
    if(n == 0) { c->cf = 0; c->v = 0; FLAGS_NZ(c, v, size); return v; }
    if(n > b) { c->cf = c->x = 0; v = 0; }
    else { c->cf = c->x = (unsigned)((((uint64_t)v) >> (n - 1)) & 1u); v = (uint32_t)(((uint64_t)v) >> n); }
    c->v = 0; FLAGS_NZ(c, v, size); return v;
}
static inline uint32_t SHIFT_ASR(ZTCpu *c, uint32_t v, unsigned n, unsigned size) {
    const uint32_t m = zt_mask(size); const unsigned b = zt_bits(size);
    int64_t s;
    v &= m;
    s = (v & zt_msb(size)) ? (int64_t)v - ((int64_t)1 << b) : (int64_t)v;
    if(n == 0) { c->cf = 0; c->v = 0; FLAGS_NZ(c, v, size); return v; }
    if(n >= b) { c->cf = c->x = s < 0; v = s < 0 ? m : 0; }
    else { c->cf = c->x = (unsigned)((s >> (n - 1)) & 1); v = (uint32_t)((s >> n) & (int64_t)m); }
    c->v = 0; FLAGS_NZ(c, v, size); return v;
}
static inline uint32_t SHIFT_ASL(ZTCpu *c, uint32_t v, unsigned n, unsigned size) {
    const uint32_t m = zt_mask(size), h = zt_msb(size);
    unsigned i, ovf = 0;
    v &= m;
    if(n == 0) { c->cf = 0; c->v = 0; FLAGS_NZ(c, v, size); return v; }
    for(i = 0; i < n; i++) {
        unsigned out = (v & h) != 0;
        v = (v << 1) & m;
        if(((v & h) != 0) != out) ovf = 1;
        c->cf = c->x = out;
    }
    c->v = ovf; FLAGS_NZ(c, v, size); return v;
}
static inline uint32_t SHIFT_ROL(ZTCpu *c, uint32_t v, unsigned n, unsigned size) {
    const uint32_t m = zt_mask(size); const unsigned b = zt_bits(size);
    v &= m;
    if(n == 0) { c->cf = 0; } else {
        unsigned k = n % b;
        if(k) v = ((v << k) | (v >> (b - k))) & m;
        c->cf = v & 1u;
    }
    c->v = 0; FLAGS_NZ(c, v, size); return v;
}
static inline uint32_t SHIFT_ROR(ZTCpu *c, uint32_t v, unsigned n, unsigned size) {
    const uint32_t m = zt_mask(size); const unsigned b = zt_bits(size);
    v &= m;
    if(n == 0) { c->cf = 0; } else {
        unsigned k = n % b;
        if(k) v = ((v >> k) | (v << (b - k))) & m;
        c->cf = (v & zt_msb(size)) != 0;
    }
    c->v = 0; FLAGS_NZ(c, v, size); return v;
}
static inline uint32_t SHIFT_ROXL(ZTCpu *c, uint32_t v, unsigned n, unsigned size) {
    const uint32_t m = zt_mask(size), h = zt_msb(size);
    unsigned i;
    v &= m;
    for(i = 0; i < n; i++) { unsigned out = (v & h) != 0; v = ((v << 1) | c->x) & m; c->x = out; }
    c->cf = c->x; c->v = 0; FLAGS_NZ(c, v, size); return v;
}
static inline uint32_t SHIFT_ROXR(ZTCpu *c, uint32_t v, unsigned n, unsigned size) {
    const uint32_t m = zt_mask(size), h = zt_msb(size);
    unsigned i;
    v &= m;
    for(i = 0; i < n; i++) { unsigned out = v & 1u; v = (v >> 1) | (c->x ? h : 0u); c->x = out; }
    c->cf = c->x; c->v = 0; FLAGS_NZ(c, v, size); return v;
}

/* ---- multiply/divide (word operands) ---------------------------------- */
static inline void MULS(ZTCpu *c, uint32_t *d, uint32_t s, uint32_t pc) {
    int32_t r = (int32_t)(int16_t)(*d & 0xFFFFu) * (int32_t)(int16_t)(s & 0xFFFFu);
    (void)pc; *d = (uint32_t)r; c->n = r < 0; c->z = r == 0; c->v = 0; c->cf = 0;
}
static inline void MULU(ZTCpu *c, uint32_t *d, uint32_t s, uint32_t pc) {
    uint32_t r = (*d & 0xFFFFu) * (s & 0xFFFFu);
    (void)pc; *d = r; c->n = (r >> 31) != 0; c->z = r == 0; c->v = 0; c->cf = 0;
}
static inline void DIVS(ZTCpu *c, uint32_t *d, uint32_t s, uint32_t pc) {
    int32_t dv = (int16_t)(s & 0xFFFFu);
    int64_t num = (int32_t)*d, q, r;
    c->cf = 0;
    if(dv == 0) { zt_cpu_fault(c, pc, 0xD1Bu); return; }   /* zero-divide trap */
    q = num / dv; r = num % dv;
    if(q < -32768 || q > 32767) { c->v = 1; c->n = 1; return; } /* overflow: Dn unchanged */
    *d = ((uint32_t)(r & 0xFFFF) << 16) | ((uint32_t)q & 0xFFFFu);
    c->n = (q & 0x8000) != 0; c->z = (q & 0xFFFF) == 0; c->v = 0;
}
static inline void DIVU(ZTCpu *c, uint32_t *d, uint32_t s, uint32_t pc) {
    uint32_t dv = s & 0xFFFFu, q, r;
    c->cf = 0;
    if(dv == 0) { zt_cpu_fault(c, pc, 0xD1Bu); return; }
    q = *d / dv; r = *d % dv;
    if(q > 0xFFFFu) { c->v = 1; c->n = 1; return; }
    *d = (r << 16) | q; c->n = (q & 0x8000u) != 0; c->z = q == 0; c->v = 0;
}

/* Each generated module has a private dispatcher over its own entry
 * points for computed JSR/JMP targets; an unknown target is a fault. */
#endif
