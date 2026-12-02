#ifndef ZT_ENGINE_BOOT_R7_H
#define ZT_ENGINE_BOOT_R7_H
#include "reset_reference.h"
#include <stdint.h>

typedef void (*ZTExternalCallR7)(void *context, uint32_t rom_pc);

typedef struct {
    uint16_t scroll_angle;          /* final D2 from 0x1470..0x147E */
    uint16_t previously_drawn_angle;/* RAM word FF0E22 */
    uint8_t unchanged;              /* BEQ.W to 0x15E8 is taken */
    uint32_t next_pc;               /* 0x15E8 or 0x148A */
} ZTFrameGateR7;

/* 0x13D6..0x1441, preserving bus-visible operations and external JSR ordering.
   Only the listed block is implemented; external routines require callbacks.
   DO NOT interpret this function as complete game initialization. */
int zt_engine_setup_13d6(const ZTBus *bus, ZTExternalCallR7 call,
                         void *call_context);

/* 0x1442..0x1489 conditional frame dispatch, up to the scroll/drawing
   branch. External JSRs are represented by caller-supplied callbacks. */
int zt_engine_frame_gate_1442(const ZTBus *bus, ZTExternalCallR7 call,
                              void *call_context, ZTFrameGateR7 *result);
#endif
