#include "player_controls_r10.h"

#include <stddef.h>
#include <stdint.h>

/* Signed WORD semantics of the real Motorola 68000. Arithmetic right shift
 * rounds negative numbers toward negative infinity, not toward zero. */
static int32_t word16(int32_t value) {
    uint32_t raw = (uint32_t)value & 0xFFFFu;
    return (raw & 0x8000u) ? (int32_t)raw - 65536 : (int32_t)raw;
}
static int32_t asr16(int32_t value, unsigned shift) {
    int32_t v = word16(value);
    int32_t denom = (int32_t)(1u << shift);
    return (v >= 0) ? v / denom : -(((-v) + denom - 1) / denom);
}
static int32_t add16(int32_t a, int32_t b) {
    return word16(a + b);
}
static int32_t follow(int32_t current, int32_t target, unsigned shift) {
    int32_t difference = word16(target - current);
    if (difference > 0) {
        /* NEG.W has 16-bit wrap too, including the 0x8000 case. */
        int32_t negative = word16(-difference);
        return word16(current - asr16(negative, shift));
    }
    if (difference < 0) return add16(current, asr16(difference, shift));
    return current;
}

int zt_player_targets_r10(ZTPlayerMotionR10 *s,
                          ZTPlayerControlEdgeR10 edge,
                          void *edge_context) {
    uint8_t b, old;
    if (!s) return -1;
    if (s->phase_counter != 0u) { /* 00DAB8: TST.W FF0DE2 */
        s->turn_target = 0;
        s->forward_target = 0;
        s->lateral_target = 0;
        s->scripted_motion = -28;
        s->scripted_timer = 99;
        return 0;                    /* original BRA 00DBE2 */
    }

    b = s->buttons;
    old = s->previous_buttons;
    /* 00DADA..00DAEA: button-5 rising edge. */
    if ((b & 0x20u) && !(old & 0x20u) && edge) edge(edge_context);
    s->turn_target = 0;
    s->forward_target = 0;
    s->lateral_target = 0;

    if (b & 0x40u) { /* input modifier: different meanings for directions */
        if (s->vertical_motion <= 0) {
            if (b & 0x04u) s->lateral_target = -40;
            if (b & 0x08u) s->lateral_target = 40; /* wins on both pressed */
        }
        if ((b & 0x01u) && s->vertical_motion <= 0) {
            if (s->vertical_motion < 0) {
                s->scripted_motion = 0;
            } else if (!(old & 0x40u) || !(old & 0x01u)) {
                if (!(b & 0x0Cu)) {
                    s->motion_acceleration = 9;
                    s->vertical_motion = 0;
                }
            }
        }
        if ((b & 0x02u) && !(b & 0x0Cu)) {
            s->scripted_motion = -16;
            s->scripted_timer = 30;
        }
    } else {
        if (b & 0x04u) s->turn_target = -16;
        if (b & 0x08u) s->turn_target = 16;
        if (b & 0x01u)
            s->forward_target = s->character_variant == 3u ? 45 : 40;
        if (b & 0x02u)
            s->forward_target = s->character_variant == 3u ? -35 : -20;
    }
    return 0;
}

int zt_player_smooth_r10(ZTPlayerMotionR10 *s,
                         const ZTDirectionR10 directions[512]) {
    int32_t old_acceleration, previous_vertical;
    if (!s) return -1;
    /* Original 00DBE2..00DBF3: timed, -16 scripted motion state. */
    if (s->scripted_motion == -16) {
        s->scripted_timer = add16(s->scripted_timer, -1);
        if (s->scripted_timer == 0) s->scripted_motion = 0;
    }
    /* 00DBF4..00DC35: signed WORD momentum and acceleration. */
    old_acceleration = s->motion_acceleration;
    if (old_acceleration != 0 || s->vertical_motion > 0) {
        s->motion_acceleration = add16(s->motion_acceleration, -2);
        s->vertical_motion = add16(s->vertical_motion, old_acceleration);
        if (s->vertical_motion <= 0) {
            s->vertical_motion = 0;
            s->motion_acceleration = 0;
        }
    } else {
        previous_vertical = s->vertical_motion;
        if (previous_vertical < 0) {
            s->lateral_target = asr16(s->lateral_target, 1);
            s->forward_target = asr16(s->forward_target, 1);
        }
        if (previous_vertical != s->scripted_motion) {
            s->vertical_motion = add16(s->vertical_motion,
                                       previous_vertical > s->scripted_motion ? -4 : 4);
        }
    }
    /* 00DC36..00DD0F: smoothing is suspended while vertical motion > 0. */
    if (s->vertical_motion > 0) return 0;
    s->turn_current = follow(s->turn_current, s->turn_target,
                             s->turn_target != 0 ? 3u : 1u);
    if (s->turn_current != 0) {
        uint16_t heading = (uint16_t)((s->heading + (uint16_t)s->turn_current) & 0x01FFu);
        if (!directions) return -1;
        s->heading = heading;
        s->direction_x = directions[heading].x;
        s->direction_y = directions[heading].y;
    }
    s->forward_current = follow(s->forward_current, s->forward_target,
                                s->forward_target != 0 ? 4u : 1u);
    s->lateral_current = follow(s->lateral_current, s->lateral_target,
                                s->lateral_target != 0 ? 4u : 1u);
    return 0;
}

int zt_player_controls_tick_r10(ZTPlayerMotionR10 *s,
                                ZTPlayerControlEdgeR10 edge,
                                void *edge_context,
                                const ZTDirectionR10 directions[512]) {
    if (zt_player_targets_r10(s, edge, edge_context) != 0) return -1;
    return zt_player_smooth_r10(s, directions);
}
