#ifndef ZT_PLAYER_UPDATE_R11_H
#define ZT_PLAYER_UPDATE_R11_H
#include "player_controls_r10.h"
#include "player_collision_r11.h"

/* Pure native C composition of the consecutive R10->R11 source ranges.
 * The later 0xDE3E..0xE1B1 material/interaction pass is NOT implemented. */
typedef struct {
    ZTPlayerMotionR10 input_and_smoothing;
    ZTPlayerDisplacementR11 displacement;
} ZTPlayerUpdateStateR11;

ZTMoveOutcomeR11 zt_player_update_r11(ZTPlayerUpdateStateR11 *state,
                                     ZTPlayerControlEdgeR10 on_input_edge,
                                     void *edge_context,
                                     const ZTDirectionR10 directions[512],
                                     const ZTMapCollisionR11 *map);
#endif
