#ifndef ZT_PLAYER_CONTROLS_R10_H
#define ZT_PLAYER_CONTROLS_R10_H

#include <stdint.h>

/* A semantic (not CPU-register-based) translation of the retail player input
 * and early motion handling at 0x00DAB8..0x00DD0F. Locations are in the
 * 68000's 0xFF0000 work RAM. Fields carrying signed WORD values use int32_t
 * so the implementation can explicitly preserve 16-bit overflow on every
 * update without relying on implementation-defined int16_t conversions. */
typedef struct {
    uint8_t buttons;              /* FF002E: sampled controller bitfield */
    uint8_t previous_buttons;     /* FF0032: previous controller bitfield */
    uint16_t phase_counter;       /* FF0DE2 */
    uint16_t character_variant;   /* FF1030 */
    int32_t vertical_motion;      /* FF0E1A */
    int32_t scripted_motion;      /* FF0E1C */
    int32_t motion_acceleration;  /* FF0E20 */
    int32_t scripted_timer;       /* FF0E24 */
    int32_t turn_target;          /* FF0E80 */
    int32_t turn_current;         /* FF0E7E */
    int32_t forward_target;       /* FF0E84 */
    int32_t forward_current;      /* FF0E82 */
    int32_t lateral_target;       /* FF0E88 */
    int32_t lateral_current;      /* FF0E86 */
    uint16_t heading;            /* FF0E04 */
    uint16_t direction_x;        /* FF0E00 */
    uint16_t direction_y;        /* FF0E02 */
} ZTPlayerMotionR10;

typedef struct {
    uint16_t x, y;  /* original pair of 68000 big-endian ROM words */
} ZTDirectionR10;

typedef void (*ZTPlayerControlEdgeR10)(void *context);

/* 0xDAB8..0xDBE1, including input edge dispatch to 0x01125E. The callback
 * represents only that unresolved external function and is called exactly
 * where the original BSR occurs. Return -1 for null state. */
int zt_player_targets_r10(ZTPlayerMotionR10 *s,
                          ZTPlayerControlEdgeR10 edge,
                          void *edge_context);

/* 0xDBE2..0xDD0F: scripted vertical movement, turn smoothing, heading/trig
 * lookup, and two movement-axis smoothers. LUT entries are the 512 ROM pairs
 * at 0x008124, decoded into host-endian uint16_t once by the caller. */
int zt_player_smooth_r10(ZTPlayerMotionR10 *s,
                         const ZTDirectionR10 directions[512]);

/* Both routines in original execution order. This is NOT the whole game's
 * update: later gameplay/collision logic begins at 0xDD10. */
int zt_player_controls_tick_r10(ZTPlayerMotionR10 *s,
                                ZTPlayerControlEdgeR10 edge,
                                void *edge_context,
                                const ZTDirectionR10 directions[512]);

#endif
