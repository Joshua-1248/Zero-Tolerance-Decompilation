#ifndef ZT_NATIVE_VDP_BEAM_R172_H
#define ZT_NATIVE_VDP_BEAM_R172_H
#include <stdint.h>
/* R172: NTSC Mode-5 H/V counter and HBlank/VBlank status from the native
 * reconstructed 68K's virtual frame clock. The existing frame budget is an
 * estimate, not individual 68K bus-slot or scanline arbitration timing.
 *
 * A Genesis H-counter skips $94..$E8 (H32) or $B7..$E3 (H40) instead of
 * sweeping $00..$FF.  Horizontal increment rate changes across HSYNC in
 * H40; the segments below model the nominal 3420-MCLK line from documented
 * horizontal pixel periods. They are NOT a full cycle-exact VDP/FIFO model.
 *
 * The game uses NTSC/262 lines. The reconstructed game thread enters its
 * original VBlank at approximately V=224, H=0, rather than at V=0. Align
 * the synthetic beam to that interrupt boundary. NTSC 240-line mode has no
 * normal NTSC Vcounter jump and is not a valid stable video mode.
 */
#define ZT_R172_LINE_MCLK UINT64_C(3420)
#define ZT_R172_FRAME_MCLK (ZT_R172_LINE_MCLK * UINT64_C(262))

/* Absolute raster coordinate at the playable synthetic frame origin. */
static inline uint64_t zt_r172_raster_origin(uint8_t reg12) {
    return 224u * ZT_R172_LINE_MCLK + ((reg12 & 1u) ? 796u : 764u);
}

typedef struct {
    uint8_t h;
    uint8_t v;
    uint8_t hblank;
    uint8_t vblank;
    uint16_t raster;
    uint16_t h_mclk;
} ZTR172Beam;

/* Real H32 counter: 171 distinct values, 20 MCLK apiece. */
static inline uint8_t zt_r172_h32(unsigned m) {
    unsigned step = (m % 3420u) / 20u;
    if (step < 15u) return (uint8_t)(0x85u + step);
    if (step < 38u) return (uint8_t)(0xe9u + step - 15u);
    return (uint8_t)(step - 38u);
}
/* Nominal H40 EDCLK progression. HSYNC uses a longer (~20 MCLK)
 * counter period, with 8-MCLK half-steps at the clock transitions. */
static inline uint8_t zt_r172_h40(unsigned m) {
    m %= 3420u;
    if (m < 272u) return (uint8_t)(0xa5u + m / 16u);
    if (m < 280u) return 0xb6u;
    if (m < 288u) return 0xe4u;
    if (m < 304u) return 0xe5u;
    if (m < 644u) return (uint8_t)(0xe6u + (m - 304u) / 20u);
    if (m < 788u) return (uint8_t)(0xf7u + (m - 644u) / 16u);
    return (uint8_t)((m - 788u) / 16u);
}

static inline ZTR172Beam zt_r172_beam(int64_t elapsed_cycles,
                                        uint32_t frame_cycles,
                                        uint8_t reg1, uint8_t reg12) {
    ZTR172Beam b;
    uint64_t phase, pos;
    unsigned mode40 = reg12 & 1u;
    unsigned mode240 = reg1 & 8u;
    if (frame_cycles == 0u) frame_cycles = 128005u;
    if (elapsed_cycles < 0) elapsed_cycles = 0;
    /* Reduce before multiplying to avoid overflow in long-running games. */
    phase = ((uint64_t)elapsed_cycles % frame_cycles) *
            ZT_R172_FRAME_MCLK / frame_cycles;
    /* H=00 at VBlank IRQ; HINT/line change occurred earlier on this line. */
    pos = (phase + zt_r172_raster_origin(reg12)) % ZT_R172_FRAME_MCLK;
    b.raster = (uint16_t)(pos / ZT_R172_LINE_MCLK);
    b.h_mclk = (uint16_t)(pos % ZT_R172_LINE_MCLK);
    b.h = mode40 ? zt_r172_h40(b.h_mclk) : zt_r172_h32(b.h_mclk);
    b.v = (uint8_t)((!mode240 && b.raster > 234u)
                  ? b.raster - 6u : b.raster);
    b.hblank = (uint8_t)(mode40 ? (b.h >= 0xb3u || b.h < 0x06u)
                                : (b.h >= 0x93u || b.h < 0x05u));
    b.vblank = (uint8_t)(b.raster >= (mode240 ? 240u : 224u));
    return b;
}
#endif
