#ifndef ZT_NATIVE_HUD_HD_R273_H
#define ZT_NATIVE_HUD_HD_R273_H
#include <stdint.h>
#include <stddef.h>
#define ZT_HUD_W 320u
#define ZT_HUD_H 224u
/* A position-sensitive, exact-match native 8x8 cell atlas. RGBA artwork is
 * presentation-only, not VDP replacement data. Reference alpha 0 masks cells. */
typedef struct {
    uint8_t *reference,*art;
    unsigned scale;
    uint8_t eligible[40u*28u];
} ZTR273Hud;
typedef void (*ZTR273HudPixel)(void *ctx,unsigned x,unsigned y,uint32_t rgb);
int zt_r273_hud_load(ZTR273Hud *hud,const char *directory);
void zt_r273_hud_free(ZTR273Hud *hud);
/* Capture into a NEW directory; never overwrites existing artwork. */
int zt_r273_hud_capture(const char *directory,const uint32_t *frame,unsigned vx,unsigned vy);
/* Draw only verified cells outside the current world rectangle, returning
 * number of nontransparent host samples submitted to the callback. */
size_t zt_r273_hud_draw(const ZTR273Hud *hud,const uint32_t *frame,unsigned vx,unsigned vy,
    unsigned x0,unsigned y0,unsigned w,unsigned h,ZTR273HudPixel put,void *ctx);
#endif
