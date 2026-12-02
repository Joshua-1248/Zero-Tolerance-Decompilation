#ifndef ZT_NATIVE_PROJECTION_R157_H
#define ZT_NATIVE_PROJECTION_R157_H
#include <stdint.h>
/* Original $CA70..$CAA8 projection math, applied to previously transformed
 * original 32-bit forward/lateral coordinates: signed ASR.L #6,
 * DIVS.W lateral/depth, ADDI.W #64, DIVS.W #65536/depth.
 * These exact arithmetic steps are NOT an entire wall/visibility engine. */
typedef struct {
    int screen_x;       /* 68000 signed word; screen center is column 64 */
    unsigned pixel_height; /* original signed DIVS result, positive only */
    int depth_word;
} ZTR157EndpointProjection;
int zt_r157_project_transformed(uint32_t forward_bits,uint32_t lateral_bits,
                                 ZTR157EndpointProjection *out);
/* Development-only adapter: derive original 8.8 Delta and direction words
 * from a view and a ray intersection, then call the original arithmetic.
 * Interpolated poses are presentation-only, and are never written to RAM. */
int zt_r157_project_world(double px,double py,double dir_x,double dir_y,
                          double wall_x,double wall_y,
                          ZTR157EndpointProjection *out);
#endif
