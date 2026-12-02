#include "raster_clip_r59.h"

bool zt_r59_raster_clip_prefix(uint16_t a2_w12, uint16_t a3_w12,
                               uint16_t a3_w14, uint16_t a2_w14,
                               ZTR59RasterClip *s, ZTR59ClipResult *result)
{
    if (s == 0 || result == 0) return false;
    /* D5CE-D5D6: write before checking sign; on rejection RTS retains it. */
    s->at_8e66=a2_w12;
    if ((a2_w12 & UINT16_C(0x8000)) != 0) {
        *result=ZT_R59_REJECT_A2_W12;
        return true;
    }
    /* D5D8-D5DE */
    s->at_8e6a=a3_w12;
    if ((a3_w12 & UINT16_C(0x8000)) != 0) {
        *result=ZT_R59_REJECT_A3_W12;
        return true;
    }
    /* D5E0-D5E6 */
    s->at_8e68=a3_w14;
    if ((a3_w14 & UINT16_C(0x8000)) != 0) {
        *result=ZT_R59_REJECT_A3_W14;
        return true;
    }
    /* D5E8-D604 */
    s->at_8e64=(a2_w14 & UINT16_C(0x8000)) ? 0 : a2_w14;
    if (s->at_8e64>=UINT16_C(128)) {
        *result=ZT_R59_REJECT_LEFT_GE128;
        return true;
    }
    if (s->at_8e68>=UINT16_C(128)) s->at_8e68=UINT16_C(127);
    *result=ZT_R59_CLIP_READY;
    return true;
}
