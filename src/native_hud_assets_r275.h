#ifndef ZT_HUD_ASSETS_R275_H
#define ZT_HUD_ASSETS_R275_H
#include "native_menu_vdp.h"
#include "native_hud_hd_r274.h"
#define ZT_R275_ITEMS 14u
#define ZT_R275_FIXED 13u
#define ZT_R279_WEAPONS 128u
#define ZT_R282_WEAPONS 128u
/* Whole named assets: one optional PNG per item, portrait/card, bezel or panel. */
typedef struct {uint8_t *art,*ref; unsigned scale,w,h,art_w,art_h;} ZTR275Image;
typedef struct {ZTR275Image image;unsigned bank,tile,tw,th,palette;} ZTR282WeaponAsset;
typedef struct {ZTR275Image items[ZT_R275_ITEMS], fixed[ZT_R275_FIXED], quantity, status_font, radio_font, weapons[ZT_R279_WEAPONS];ZTR282WeaponAsset full_weapons[ZT_R282_WEAPONS];unsigned loaded, weapon_count, full_weapon_count;} ZTR275Hud;
extern const char *const zt_r275_item_names[ZT_R275_ITEMS];
void zt_r275_hud_free(ZTR275Hud *h);
int zt_r275_hud_load(ZTR275Hud *h,const char *dir);
int zt_r288_hud_load(ZTR275Hud *h,const char *dir,int hud,int weapons);
size_t zt_r275_hud_draw(const ZTR275Hud *h,const uint8_t *rom,size_t rom_len,const ZTNativeMenuVDP *v,const uint32_t *frame,unsigned vx,unsigned vy,unsigned x0,unsigned y0,unsigned w,unsigned height,ZTR274HudPixel put,void *ctx);
size_t zt_r279_weapon_draw(const ZTR275Hud *h,const uint8_t *layer,const uint32_t *frame,const uint16_t *owner,unsigned x0,unsigned y0,unsigned w,unsigned height,ZTR274HudPixel put,void *ctx);
size_t zt_r282_weapon_draw(const ZTR275Hud *h,const uint8_t *rom,size_t rom_len,const ZTNativeMenuVDP *v,const uint8_t *layer,const uint8_t *owners,const uint32_t *frame,const uint16_t *owner,unsigned x0,unsigned y0,unsigned w,unsigned height,ZTR274HudPixel put,void *ctx);
size_t zt_r289_weapon_draw(const ZTR275Hud *h,const uint8_t *rom,size_t rom_len,const ZTNativeMenuVDP *v,const uint8_t *layer,const uint8_t *owners,const uint32_t *frame,const uint16_t *owner,unsigned x0,unsigned y0,unsigned w,unsigned height,ZTR274HudPixel put,void *ctx);
size_t zt_r293_kick_draw(const ZTR275Hud *h,const uint8_t *rom,size_t len,const uint8_t *cram,unsigned phase,unsigned vx,unsigned vy,unsigned x0,unsigned y0,unsigned w,unsigned height,ZTR274HudPixel put,void *ctx);
size_t zt_r297_kick_draw(const ZTR275Hud *h,const uint8_t *rom,size_t len,const uint8_t *cram,const uint8_t *foreground,unsigned phase,unsigned vx,unsigned vy,unsigned x0,unsigned y0,unsigned w,unsigned height,ZTR274HudPixel put,void *ctx);
#endif
