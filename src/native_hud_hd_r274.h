#ifndef ZT_NATIVE_HUD_HD_R274_H
#define ZT_NATIVE_HUD_HD_R274_H
#include <stdint.h>
#include <stddef.h>
#define ZT_R274_COMPONENTS 40u
#define ZT_R274_VARIANTS 16u
typedef struct { const char *name; unsigned x,y,w,h; int atomic; } ZTR274HudRegion;
extern const ZTR274HudRegion zt_r274_regions[ZT_R274_COMPONENTS];
typedef struct {uint8_t *reference,*art; unsigned art_w,art_h; uint8_t changed_cells[140];} ZTR274HudVariant;
typedef struct { ZTR274HudVariant variants[ZT_R274_COMPONENTS][ZT_R274_VARIANTS]; unsigned loaded; } ZTR274Hud;
typedef void (*ZTR274HudPixel)(void *,unsigned,unsigned,uint32_t);
void zt_r274_hud_free(ZTR274Hud *hud);
int zt_r274_hud_load(ZTR274Hud *hud,const char *dir);
int zt_r274_hud_capture(const char *dir,const uint32_t *frame,unsigned vx,unsigned vy);
size_t zt_r274_hud_draw(const ZTR274Hud *hud,const uint32_t *frame,unsigned vx,unsigned vy,unsigned x0,unsigned y0,unsigned w,unsigned h,ZTR274HudPixel put,void *ctx);
#endif
