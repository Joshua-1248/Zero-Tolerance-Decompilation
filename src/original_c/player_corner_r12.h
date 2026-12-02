#ifndef ZT_PLAYER_CORNER_R12_H
#define ZT_PLAYER_CORNER_R12_H
#include "player_collision_r11.h"

/* 0x00DE3E..0x00E1AD: post-displacement four-neighbor/corner correction.
 * Return 0 for complete adjustment, -1 for invalid bounded host map input.
 * Unlike CPU execution, invalid host bounds are rejected without mutation.
 * The caller must enter only when R11 returns ZT_R11_CONTINUE. */
int zt_player_corner_adjust_r12(ZTPlayerDisplacementR11 *player,
                                const ZTMapCollisionR11 *map);
#endif
