#ifndef ZT_MODE_PATH_R61_H
#define ZT_MODE_PATH_R61_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "player_collision_r11.h"

/* ROM 001D66..001F47, the internal mode-selection body only. The earlier
 * 001D46..001D64 entry gates, 00D494 tail jump, and VDP operations are not
 * represented as executed hardware calls. Fields represent A6-relative RAM.
 */
typedef struct {
    uint16_t saved_mode;             /* A6-29006 */
    uint32_t pointer_slots[10];      /* A6-29046 through A6-29010 */
    uint16_t mode_control;           /* A6-29004 */
    uint32_t renderer_entry;         /* A6-28522 */
} ZTR61ModeRAM;
typedef enum {
    ZT_R61_MODE_UNCHANGED = 0,       /* RTS 001D74 */
    ZT_R61_MODE_JUMP_D494 = 1,      /* tail JMP 00D494: not executed */
    ZT_R61_MODE_INVALID = -1
} ZTR61ModeFlow;
ZTR61ModeFlow zt_r61_mode_core(uint16_t requested, ZTR61ModeRAM *ram);

/* ROM 016590..01669F. The original 00D7C0 WORD distance and 00E238 ROM
 * shape lookup are included. Native host map accesses are bounded; an
 * out-of-range original 68k address yields INVALID, not host memory UB.
 * x/y and target x/y are original D0/D1/D3/D4 low WORD values (8.8 fixed).
 * All five probes run in original order: center, target x+28, x-28,
 * target y+28, y-28. 1 denotes collision (original D3=1), 0 clear.
 */
typedef enum {
    ZT_R61_PATH_INVALID = -1,
    ZT_R61_PATH_CLEAR = 0,
    ZT_R61_PATH_BLOCKED = 1
} ZTR61PathResult;
typedef struct {
    unsigned probes_attempted;
    unsigned samples_attempted;
    unsigned blocking_probe; /* 0 when clear; 1..5 on collision */
} ZTR61PathAudit;
ZTR61PathResult zt_r61_actor_path_check(const ZTMapCollisionR11 *map,
    uint16_t x, uint16_t y, uint16_t target_x, uint16_t target_y,
    ZTR61PathAudit *audit);
#endif
