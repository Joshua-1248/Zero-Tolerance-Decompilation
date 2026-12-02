#ifndef ZT_MODE_ENTRY_R62_H
#define ZT_MODE_ENTRY_R62_H
#include <stdbool.h>
#include <stdint.h>
#include "mode_path_r61.h"

/* The ROM's 001D46..001D64 entry gate. This is a control-flow boundary
 * model, not an executor for the external 011286/00D494 routines.
 * 001D4C preserves the *unclamped* D0.W when bypassing the mode selector.
 */
typedef enum {
  ZT_R62_BAD_STATE = -1,
  ZT_R62_RTS = 0,
  ZT_R62_JUMP_11286 = 1,
  ZT_R62_JUMP_D494 = 2,
  ZT_R62_BSR_D494_THEN_OVERRIDE = 3
} ZTR62GateFlow;

typedef struct {
  uint16_t gate_905e; /* A6-28578 signed test */
  uint16_t gate_9060; /* A6-28576 signed test */
  ZTR61ModeRAM mode;
} ZTR62GateState;

ZTR62GateFlow zt_r62_mode_entry(uint16_t d0, ZTR62GateState *state);
/* Simulates ONLY 001D5E MOV.W #16,-29004(A6), reached after a return
 * from the external renderer. Only call for BSR_D494_THEN_OVERRIDE. */
void zt_r62_mode_post_renderer(ZTR62GateState *state);
#endif
