#include "player_update_r11.h"

/* Convert ROM's raw signed WORD bits into C's unambiguous int32_t domain. */
static int32_t signed_word_bits(uint16_t bits) {
    return bits>=32768u ? (int32_t)bits-65536 : (int32_t)bits;
}
ZTMoveOutcomeR11 zt_player_update_r11(ZTPlayerUpdateStateR11 *state,
                                     ZTPlayerControlEdgeR10 on_input_edge,
                                     void *edge_context,
                                     const ZTDirectionR10 directions[512],
                                     const ZTMapCollisionR11 *map) {
    ZTPlayerMotionR10 *m;
    ZTPlayerDisplacementR11 *d;
    if(!state||!directions||!map)return ZT_R11_INVALID;
    m=&state->input_and_smoothing;
    d=&state->displacement;
    if(zt_player_controls_tick_r10(m,on_input_edge,edge_context,directions)!=0)
        return ZT_R11_INVALID;
    d->forward_current=m->forward_current;
    d->lateral_current=m->lateral_current;
    d->direction_x=signed_word_bits(m->direction_x);
    d->direction_y=signed_word_bits(m->direction_y);
    return zt_player_displacement_r11(d,zt_map_probe_r11,(void *)map);
}
