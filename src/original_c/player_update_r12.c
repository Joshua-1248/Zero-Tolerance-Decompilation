#include "player_update_r12.h"
#include "player_corner_r12.h"
ZTMoveOutcomeR11 zt_player_update_r12(ZTPlayerUpdateStateR11 *state,
                                     ZTPlayerControlEdgeR10 on_input_edge,
                                     void *edge_context,
                                     const ZTDirectionR10 directions[512],
                                     const ZTMapCollisionR11 *map) {
    ZTMoveOutcomeR11 result;
    if(!state||!map)return ZT_R11_INVALID;
    result=zt_player_update_r11(state,on_input_edge,edge_context,directions,map);
    if(result!=ZT_R11_CONTINUE)return result;
    if(zt_player_corner_adjust_r12(&state->displacement,map)!=0)return ZT_R11_INVALID;
    return ZT_R11_CONTINUE;
}
