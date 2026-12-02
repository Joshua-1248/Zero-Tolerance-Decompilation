#ifndef ZERO_TOLERANCE_RASTER_CLIP_R59_H
#define ZERO_TOLERANCE_RASTER_CLIP_R59_H
#include <stdbool.h>
#include <stdint.h>
/* Limited original M68000 state writes from PC D5CE through D60A, before the
 * VDP synchronization/hardware-dependent path. Fields are original A6 offsets.
 * All 16-bit values are raw 68000 words, including negative sign-bit values.
 */
typedef struct {
    uint16_t at_8e66; /* from A2[12] */
    uint16_t at_8e6a; /* from A3[12] */
    uint16_t at_8e68; /* from A3[14] */
    uint16_t at_8e64; /* from A2[14], clipped to 0 if signed-negative */
} ZTR59RasterClip;

typedef enum {
    ZT_R59_REJECT_A2_W12=1, ZT_R59_REJECT_A3_W12=2,
    ZT_R59_REJECT_A3_W14=3, ZT_R59_REJECT_LEFT_GE128=4,
    ZT_R59_CLIP_READY=5
} ZTR59ClipResult;

/* Preserve original partial side effects if an early RTS occurs.
 * Does NOT implement subsequent VDP wait, drawing, CPU CCR or raster callbacks.
 * A NULL output leaves all state unchanged and returns false.
 */
bool zt_r59_raster_clip_prefix(uint16_t a2_w12, uint16_t a3_w12,
                               uint16_t a3_w14, uint16_t a2_w14,
                               ZTR59RasterClip *state, ZTR59ClipResult *result);
#endif
