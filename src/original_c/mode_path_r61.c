#include "mode_path_r61.h"
#include <stdint.h>

/* 001D66..001F47 is a mode-specific sequence of MOVE.L/MOVE.W immediate
 * writes to A6-relative state. C never fabricates a renderer/VDP callback. */
ZTR61ModeFlow zt_r61_mode_core(uint16_t requested, ZTR61ModeRAM *ram) {
    uint16_t mode;
    unsigned i;
    if (!ram) return ZT_R61_MODE_INVALID;
    mode = requested <= 4u ? requested : 0u; /* CMP.W #4 / BLS */
    if (mode == ram->saved_mode) return ZT_R61_MODE_UNCHANGED;
    ram->saved_mode = mode; /* original store precedes the mode branch */
    if (mode != 0) {
        /* Modes 1/3/4 share eight pages; mode 2 uses the second atlas.
         * Original 68000 ROM immediates form a 256-byte-spaced sequence. */
        uint32_t first = mode == 2u ? UINT32_C(0x3B92) : UINT32_C(0x3392);
        for (i = 0; i < 8u; ++i)
            ram->pointer_slots[i] = first + (uint32_t)i * UINT32_C(256);
        ram->pointer_slots[8] = UINT32_C(0x4392);
    } else {
        /* Important: 001E5C writes only slot 8, leaving slots 0..7
         * untouched. Clearing these is a plausible-looking but wrong port. */
        ram->pointer_slots[8] = UINT32_C(0x4436);
    }
    switch (mode) {
    case 0:
        ram->pointer_slots[9] = UINT32_C(0x14EE66);
        ram->mode_control = UINT16_C(16);
        ram->renderer_entry = UINT32_C(0xED50);
        break;
    case 1:
        ram->pointer_slots[9] = UINT32_C(0x14ED26);
        ram->mode_control = UINT16_C(5);
        ram->renderer_entry = UINT32_C(0xED64);
        break;
    case 2:
        ram->pointer_slots[9] = UINT32_C(0x14EDC6);
        ram->mode_control = UINT16_C(5);
        ram->renderer_entry = UINT32_C(0xED78);
        break;
    case 3:
        ram->pointer_slots[9] = UINT32_C(0x14EF06);
        ram->mode_control = UINT16_C(12);
        ram->renderer_entry = UINT32_C(0xED64);
        break;
    default: /* 4 */
        ram->pointer_slots[9] = UINT32_C(0x14EFA6);
        ram->mode_control = UINT16_C(5);
        ram->renderer_entry = UINT32_C(0xED64);
        break;
    }
    return ZT_R61_MODE_JUMP_D494;
}

/* Explicit Motorola 68000 WORD semantics. No unsigned->signed out-of-range
 * cast, implementation-defined signed shift, floating point or host pointer
 * aliasing. The existing R14 00D7C0 routine uses this same distance law. */
static int32_t word(uint32_t v) {
    v &= UINT32_C(0xffff);
    return v < UINT32_C(0x8000) ? (int32_t)v : (int32_t)v - INT32_C(65536);
}
static int32_t asr_word(uint32_t value, unsigned bits) {
    int32_t signed_value = word(value);
    int32_t divisor = (int32_t)(UINT32_C(1) << bits);
    return signed_value >= 0 ? signed_value / divisor
                             : -((-signed_value + divisor - 1) / divisor);
}
static uint16_t distance_d7c0(uint16_t dx, uint16_t dy) {
    int32_t a = word(dx), b = word(dy), max;
    if (a < 0) a = word((uint32_t)(-a)); /* NEG.W -32768 wraps */
    if (b < 0) b = word((uint32_t)(-b));
    max = (uint16_t)a >= (uint16_t)b ? a : b; /* BCC: unsigned */
    return (uint16_t)asr_word((uint32_t)word((uint32_t)(a + b)) + (uint32_t)max, 1);
}
/* Nonnegative normal distance steps, but 00D7C0 can wrap and return an
 * apparently negative word. LSR.W #6 treats it as unsigned, per original. */
static ZTR61PathResult single_probe(const ZTMapCollisionR11 *map,
    uint16_t x, uint16_t y, uint16_t tx, uint16_t ty,
    ZTR61PathAudit *audit) {
    int32_t dx = word((uint16_t)(tx - x));
    int32_t dy = word((uint16_t)(ty - y));
    uint16_t distance = distance_d7c0((uint16_t)(x-tx),(uint16_t)(y-ty));
    uint16_t segment_count = (uint16_t)(distance >> 6u);
    uint16_t cur_x = x, cur_y = y;
    uint32_t i;
    if (segment_count <= 1u) return ZT_R61_PATH_CLEAR;
    /* EXT.L D3/D4; DIVS.W D2. The ROM's low WORD quotients drive ADD.W.
     * D2 is 2..1023 here, so signed division cannot overflow. */
    dx /= (int32_t)segment_count;
    dy /= (int32_t)segment_count;
    for (i = 0; i < (uint32_t)segment_count - 1u; ++i) {
        int32_t index;
        uint8_t property, shape, xf, yf;
        cur_x = (uint16_t)((uint32_t)cur_x + (uint32_t)dx);
        cur_y = (uint16_t)((uint32_t)cur_y + (uint32_t)dy);
        index = asr_word(cur_x,8) + asr_word(cur_y & UINT16_C(0xff00),3);
        audit->samples_attempted++;
        if (index < 0 || (size_t)index >= map->grid_length)
            return ZT_R61_PATH_INVALID;
        property = map->property[map->grid[index]];
        shape = map->shape[property]; /* original JSR 00E238 ROM table */
        if (shape == 0u) continue; /* BEQ.W 01668C */
        if (shape >= 6u || shape == 1u) return ZT_R61_PATH_BLOCKED;
        xf = (uint8_t)cur_x;
        yf = (uint8_t)cur_y;
        /* CMP.W D3,D5 with D3,D5 zero-extended to 0..255.
         * Branch polarity is taken directly from 016654..01668A. */
        switch(shape) {
        case 2: if (xf > yf) return ZT_R61_PATH_BLOCKED; break;
        case 3: if (xf > (uint8_t)(255u - yf)) return ZT_R61_PATH_BLOCKED; break;
        case 4: if (xf < yf) return ZT_R61_PATH_BLOCKED; break;
        case 5: if (xf < (uint8_t)(255u - yf)) return ZT_R61_PATH_BLOCKED; break;
        default: return ZT_R61_PATH_INVALID;
        }
    }
    return ZT_R61_PATH_CLEAR;
}

ZTR61PathResult zt_r61_actor_path_check(const ZTMapCollisionR11 *map,
    uint16_t x, uint16_t y, uint16_t target_x, uint16_t target_y,
    ZTR61PathAudit *audit) {
    ZTR61PathAudit local = {0,0,0};
    static const int16_t offsets[5][2] = {{0,0},{28,0},{-28,0},{0,28},{0,-28}};
    unsigned i;
    if (!map || !map->grid || !map->property || !map->shape) return ZT_R61_PATH_INVALID;
    for (i = 0; i < 5u; ++i) {
        ZTR61PathResult result;
        uint16_t tx=(uint16_t)((uint32_t)target_x+(uint32_t)(int32_t)offsets[i][0]);
        uint16_t ty=(uint16_t)((uint32_t)target_y+(uint32_t)(int32_t)offsets[i][1]);
        local.probes_attempted++;
        result=single_probe(map,x,y,tx,ty,&local);
        if (result != ZT_R61_PATH_CLEAR) {
            if (result == ZT_R61_PATH_BLOCKED) local.blocking_probe = i+1u;
            if (audit) *audit=local;
            return result;
        }
    }
    if (audit) *audit=local;
    return ZT_R61_PATH_CLEAR;
}
