#ifndef ZT_PLAYER_UPDATE_R12_H
#define ZT_PLAYER_UPDATE_R12_H
#include "player_update_r11.h"
/* Native integration of R10 controls, R11 movement and R12 corner clipping.
 * The skip outcome bypasses R12, as the 68000 branches straight to E1AE. */
ZTMoveOutcomeR11 zt_player_update_r12(ZTPlayerUpdateStateR11 *state,
                                     ZTPlayerControlEdgeR10 on_input_edge,
                                     void *edge_context,
                                     const ZTDirectionR10 directions[512],
                                     const ZTMapCollisionR11 *map);
#endif
