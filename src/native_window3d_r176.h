#ifndef ZT_NATIVE_WINDOW3D_R176_H
#define ZT_NATIVE_WINDOW3D_R176_H
/* Experimental host-window-resolution wall overlay. Original 320x224 VDP
 * frame remains authoritative for HUD, actors, weapons and background.
 * Only original view pixels matching the independently cast wall's palette
 * can be replaced: unmatched pixels stay as rendered by the original game.
 * This deliberately cannot yet claim actor-depth or geometry parity. */
#include "native_highres_world_r162.h"
#include "native_present_r158.h"
#include <stddef.h>
#include <stdint.h>
#define ZT_R176_VIEW_X 32u
#define ZT_R176_VIEW_Y 53u
#define ZT_R176_VIEW_W 256u
#define ZT_R176_VIEW_H 80u

typedef struct {
    unsigned wall_pixels;
    unsigned replaced_pixels;
    unsigned protected_pixels;
} ZTR176WindowStats;
/* Result is RGBA: only nonzero alpha may replace the corresponding native
 * host-resolution framebuffer pixel. Original full-screen VDP frame is NOT
 * modified. Returns nonzero if no valid live scene is available. */
int zt_r176_wall_overlay(const ZTR162WorldScene *scene,
                          const uint32_t *original, size_t orig_pixels,
                          unsigned orig_stride, uint32_t *out,
                          size_t out_pixels, unsigned out_stride,
                          unsigned width, unsigned height,
                          ZTR176WindowStats *stats);
/* R205: exact window-fit source ownership. Coordinates are relative to
 * the fitted full game image, matching the integer nearest-neighbor blit. */
int zt_r205_window_rect(unsigned fit_w,unsigned fit_h,unsigned *x,unsigned *y,
                         unsigned *w,unsigned *h);
int zt_r205_wall_overlay(const ZTR162WorldScene *scene,const uint32_t *original,
                         const uint16_t *owner,const uint8_t actor[10240],
                         unsigned fit_w,unsigned fit_h,uint32_t *out,
                         size_t out_pixels,unsigned out_stride,ZTR176WindowStats *stats);
/* R208: derive the actual raster placement from VDP ownership, not the
 * old development viewport's hard-coded Y=53. */
int zt_r209_find_view(const ZTNativeMenuVDP *v,const uint16_t owner[320*224],unsigned *vx,unsigned *vy);
int zt_r208_find_view(const uint16_t owner[320*224],unsigned *vx,unsigned *vy);
int zt_r208_window_rect(unsigned fw,unsigned fh,unsigned vx,unsigned vy,
                          unsigned *x,unsigned *y,unsigned *w,unsigned *h);
int zt_r208_wall_overlay_at(const ZTR206WallTrace *trace,const uint8_t raster[10240],
    const uint8_t *rom,size_t rom_len,const uint8_t cram[128],
    const uint32_t original[320*224],const uint16_t owner[320*224],
    const uint8_t protect[10240],unsigned fw,unsigned fh,unsigned vx,unsigned vy,
    uint32_t *out,size_t out_pixels,unsigned stride,ZTR176WindowStats *stats);
int zt_r208_actor_overlay_at(const ZTR206WallTrace *trace,const uint8_t raster[10240],
    const uint8_t *rom,size_t rom_len,const uint8_t cram[128],
    const uint32_t original[320*224],const uint16_t owner[320*224],
    const uint8_t protect[10240],unsigned fw,unsigned fh,unsigned vx,unsigned vy,
    uint32_t *out,size_t out_pixels,unsigned stride,unsigned *changed);
/* R234: observed scaler anchor with same-segment subcolumn interpolation.
 * Caller supplies a valid trace and column in 0..127. */
/* R237: refine the vertical sample using observed direct-scaler rows. */
double zt_r237_wall_v(const ZTR206WallColumn *c,double y,double height,double top);
void zt_r234_project_wall(const ZTR206WallTrace *trace,unsigned col,double q,
                         double *u,double *height,double *top);
uint64_t zt_r211_vdp_ownership_key(const ZTNativeMenuVDP *v);
/* R481: optional parallel wall pass; used reports actual helper dispatch. */
int zt_r481_wall_overlay_at(const ZTR206WallTrace *trace,const uint8_t raster[10240],
    const uint8_t *rom,size_t rom_len,const uint8_t cram[128],
    const uint32_t original[320*224],const uint16_t owner[320*224],
    const uint8_t protect[10240],const uint8_t *palette,const uint8_t *under,unsigned fw,unsigned fh,unsigned vx,unsigned vy,uint32_t *out,
    size_t out_pixels,unsigned stride,ZTR176WindowStats *stats,int destripe,int parallel,int *used);
int zt_r225_wall_overlay_at(const ZTR206WallTrace *trace,const uint8_t raster[10240],
    const uint8_t *rom,size_t rom_len,const uint8_t cram[128],
    const uint32_t original[320*224],const uint16_t owner[320*224],
    const uint8_t protect[10240],const uint8_t *palette,const uint8_t *under,unsigned fw,unsigned fh,unsigned vx,unsigned vy,
    uint32_t *out,size_t out_pixels,unsigned stride,ZTR176WindowStats *stats);
/* R269: optional source-aware opaque repeated wall pair correction. */
int zt_r269_wall_overlay_at(const ZTR206WallTrace *trace,const uint8_t raster[10240],
    const uint8_t *rom,size_t rom_len,const uint8_t cram[128],
    const uint32_t original[320*224],const uint16_t owner[320*224],
    const uint8_t protect[10240],const uint8_t *palette,const uint8_t *under,unsigned fw,unsigned fh,unsigned vx,unsigned vy,
    uint32_t *out,size_t out_pixels,unsigned stride,ZTR176WindowStats *stats);
/* R271: continuous opaque wall-pair runs across refined rows. */
int zt_r271_wall_overlay_at(const ZTR206WallTrace *trace,const uint8_t raster[10240],
    const uint8_t *rom,size_t rom_len,const uint8_t cram[128],
    const uint32_t original[320*224],const uint16_t owner[320*224],
    const uint8_t protect[10240],const uint8_t *palette,const uint8_t *under,unsigned fw,unsigned fh,unsigned vx,unsigned vy,
    uint32_t *out,size_t out_pixels,unsigned stride,ZTR176WindowStats *stats);
/* R272: verified continuous packed-coordinate runs. */
int zt_r272_wall_overlay_at(const ZTR206WallTrace *trace,const uint8_t raster[10240],
    const uint8_t *rom,size_t rom_len,const uint8_t cram[128],
    const uint32_t original[320*224],const uint16_t owner[320*224],
    const uint8_t protect[10240],const uint8_t *palette,const uint8_t *under,unsigned fw,unsigned fh,unsigned vx,unsigned vy,
    uint32_t *out,size_t out_pixels,unsigned stride,ZTR176WindowStats *stats);
int zt_r211_wall_overlay_at(const ZTR206WallTrace *trace,const uint8_t raster[10240],
    const uint8_t *rom,size_t rom_len,const uint8_t cram[128],
    const uint32_t original[320*224],const uint16_t owner[320*224],
    const uint8_t protect[10240],const uint8_t *palette,unsigned fw,unsigned fh,unsigned vx,unsigned vy,
    uint32_t *out,size_t out_pixels,unsigned stride,ZTR176WindowStats *stats);
int zt_r211_actor_overlay_at(const ZTR206WallTrace *trace,const uint8_t raster[10240],
    const uint8_t *rom,size_t rom_len,const uint8_t cram[128],
    const uint32_t original[320*224],const uint16_t owner[320*224],
    const uint8_t protect[10240],const uint8_t *palette,unsigned fw,unsigned fh,unsigned vx,unsigned vy,
    uint32_t *out,size_t out_pixels,unsigned stride,unsigned *changed);
/* R212: source-backed subpixel wall edges and actor transparency. */
int zt_r212_wall_edges(const ZTR206WallTrace *trace,const uint8_t raster[10240],
    const uint8_t *rom,size_t rom_len,const uint8_t cram[128],
    const uint32_t original[320*224],const uint16_t owner[320*224],
    const uint8_t protect[10240],const uint8_t *palette,unsigned fw,unsigned fh,unsigned vx,unsigned vy,
    uint32_t *out,size_t out_pixels,unsigned stride,unsigned *expanded);
int zt_r212_actor_overlay_at(const ZTR206WallTrace *trace,const uint8_t raster[10240],
    const uint8_t *rom,size_t rom_len,const uint8_t cram[128],
    const uint32_t original[320*224],const uint16_t owner[320*224],
    const uint8_t protect[10240],const uint8_t *palette,unsigned fw,unsigned fh,unsigned vx,unsigned vy,
    uint32_t *out,size_t out_pixels,unsigned stride,unsigned *changed);
/* R226: reveal the proven hidden VDP layer through finer actor silhouettes. */
int zt_r226_actor_overlay_at(const ZTR206WallTrace *trace,const uint8_t raster[10240],
    const uint8_t *rom,size_t rom_len,const uint8_t cram[128],
    const uint32_t original[320*224],const uint16_t owner[320*224],
    const uint8_t protect[10240],const uint8_t *palette,const uint8_t *under,unsigned fw,unsigned fh,unsigned vx,unsigned vy,
    uint32_t *out,size_t out_pixels,unsigned stride,unsigned *changed);
/* R227: independently resample verified wall behind actor holes. */
int zt_r227_actor_overlay_at(const ZTR206WallTrace *trace,const uint8_t raster[10240],
    const uint8_t *rom,size_t rom_len,const uint8_t cram[128],
    const uint32_t original[320*224],const uint16_t owner[320*224],
    const uint8_t protect[10240],const uint8_t *palette,const uint8_t *under,unsigned fw,unsigned fh,unsigned vx,unsigned vy,
    uint32_t *out,size_t out_pixels,unsigned stride,unsigned *changed);
/* R267: optional source-aware packed sprite pair de-striping. */
int zt_r267_actor_overlay_at(const ZTR206WallTrace *trace,const uint8_t raster[10240],
    const uint8_t *rom,size_t rom_len,const uint8_t cram[128],
    const uint32_t original[320*224],const uint16_t owner[320*224],
    const uint8_t protect[10240],const uint8_t *palette,const uint8_t *under,unsigned fw,unsigned fh,unsigned vx,unsigned vy,
    uint32_t *out,size_t out_pixels,unsigned stride,unsigned *changed);
/* R270: verified partially transparent packed sprite pairs. */
int zt_r270_actor_overlay_at(const ZTR206WallTrace *trace,const uint8_t raster[10240],
    const uint8_t *rom,size_t rom_len,const uint8_t cram[128],
    const uint32_t original[320*224],const uint16_t owner[320*224],
    const uint8_t protect[10240],const uint8_t *palette,const uint8_t *under,unsigned fw,unsigned fh,unsigned vx,unsigned vy,
    uint32_t *out,size_t out_pixels,unsigned stride,unsigned *changed);
/* Private overlay alpha tag: restored, verified opaque gradient background. */
#define ZT_R301_GRADIENT_TAG 0x01000000u
int zt_r301_actor_overlay_at(const ZTR206WallTrace *trace,const uint8_t raster[10240],
    const uint8_t *rom,size_t rom_len,const uint8_t cram[128],
    const uint32_t original[320*224],const uint16_t owner[320*224],
    const uint8_t protect[10240],const uint8_t *palette,const uint8_t *under,unsigned fw,unsigned fh,unsigned vx,unsigned vy,
    uint32_t *out,size_t out_pixels,unsigned stride,unsigned *changed,int destripe);
/* R206: independently sample the ORIGINAL accepted projected wall columns.
 * Unsupported/occluded/untraced pixels remain transparent (original frame). */
int zt_r206_wall_overlay(const ZTR206WallTrace *trace,const uint8_t raster[10240],
    const uint8_t *rom,size_t rom_len,const uint8_t cram[128],
    const uint32_t original[320*224],const uint16_t owner[320*224],
    const uint8_t protect[10240],unsigned fw,unsigned fh,uint32_t *out,
    size_t out_pixels,unsigned stride,ZTR176WindowStats *stats);
/* R207: sample original actor art within the proven native footprint. */
int zt_r207_actor_overlay(const ZTR206WallTrace *trace,const uint8_t raster[10240],
    const uint8_t *rom,size_t rom_len,const uint8_t cram[128],
    const uint32_t original[320*224],const uint16_t owner[320*224],
    const uint8_t protect[10240],unsigned fw,unsigned fh,uint32_t *out,
    size_t out_pixels,unsigned stride,unsigned *changed);
#endif
