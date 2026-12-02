#ifndef ZT_NATIVE_WINDOW_SCALE_R159_H
#define ZT_NATIVE_WINDOW_SCALE_R159_H
/* Pixel-preserving fit of the original 320x224 Genesis presentation (2x host
 * source is 640x448); no cropping, non-uniform stretch or top-left anchoring. */
typedef struct { unsigned x,y,width,height; } ZTR159Viewport;
int zt_r159_viewport(unsigned win_w,unsigned win_h,ZTR159Viewport *out);

/* R216: exact direct 320x224 nearest-neighbor scaling and dirty bounds. */
#include <stdint.h>
#include <stddef.h>
int zt_r216_scale_frame(const uint32_t *src, size_t src_stride,
                        uint32_t *dst, size_t dst_stride, unsigned w, unsigned h,
                        const ZTR159Viewport *vp);
/* Return 1 for changed rectangle, 0 for identical, -1 for bad arguments. */
int zt_r216_dirty_rect(const uint32_t *now, size_t now_stride,
                       const uint32_t *old, size_t old_stride,
                       unsigned w, unsigned h, ZTR159Viewport *rect);
#endif
