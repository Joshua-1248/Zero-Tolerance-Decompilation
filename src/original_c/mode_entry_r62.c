#include "mode_entry_r62.h"

ZTR62GateFlow zt_r62_mode_entry(uint16_t d0, ZTR62GateState *state) {
    ZTR61ModeFlow mode_flow;
    if (!state) return ZT_R62_BAD_STATE;
    if (!(state->gate_905e & UINT16_C(0x8000))) {
        /* 001D46 TST.W, 001D4A BMI, 001D4C MOVE.W, 001D50 JMP 011286.
         * The old saved mode receives unmodified D0.W; no table writes. */
        state->mode.saved_mode=d0;
        return ZT_R62_JUMP_11286;
    }
    /* 001D56 TST.W -28576; 001D5A BMI 001D66; 001D5C BSR.S 001D66 */
    mode_flow=zt_r61_mode_core(d0,&state->mode);
    if (mode_flow == ZT_R61_MODE_INVALID) return ZT_R62_BAD_STATE;
    if (state->gate_9060 & UINT16_C(0x8000)) {
        /* A6-28576 negative: direct BSR target, no post-return override. */
        return mode_flow==ZT_R61_MODE_UNCHANGED ? ZT_R62_RTS : ZT_R62_JUMP_D494;
    }
    if (mode_flow == ZT_R61_MODE_UNCHANGED) {
        state->mode.mode_control=UINT16_C(16);
        return ZT_R62_RTS;
    }
    /* 001D5C BSR -> core tail JMP 00D494 -> RTS returns to 001D5E.
     * Defer 001D5E until external renderer finishes, preserving its effects. */
    return ZT_R62_BSR_D494_THEN_OVERRIDE;
}
void zt_r62_mode_post_renderer(ZTR62GateState *state) {
    if (state) state->mode.mode_control=UINT16_C(16);
}
