#ifndef ZT_WORLD_HD_R281_H
#define ZT_WORLD_HD_R281_H
#include "native_window3d_r176.h"
/* Owned by the asynchronous presentation worker; no live RAM or VDP writes. */
#define ZT_R281_MAX_ART 1024u
typedef struct {unsigned id,w,h; uint8_t *pixels; uint8_t ref[32*32*4];} ZTR281Art;
typedef struct {ZTR281Art entries[ZT_R281_MAX_ART]; unsigned count;} ZTR281Pack;
void zt_r281_free(ZTR281Pack *p);
int zt_r281_load(ZTR281Pack *p,const char *dir);
unsigned zt_r281_draw(const ZTR281Pack *p,const ZTR206WallTrace *t,const uint8_t *raster,const uint8_t *protect,const uint8_t *rom,size_t rom_len,const uint8_t *cram,const uint32_t *raw,const uint16_t *owner,const uint8_t *palette,unsigned fw,unsigned fh,unsigned vx,unsigned vy,uint32_t *out,size_t cap,unsigned stride);
typedef struct {uint64_t id;unsigned w,h,rw,rh;uint8_t *ref,*pixels;} ZTR284Wall;
typedef struct {ZTR284Wall entries[ZT_R281_MAX_ART];unsigned count;} ZTR284Walls;
void zt_r284_wall_free(ZTR284Walls *p);
int zt_r284_wall_load(ZTR284Walls *p,const char *dir);
int zt_r284_composite_load(ZTR284Walls *p,const char *dir);
unsigned zt_r284_composite_draw(const ZTR284Walls *p,const ZTR206WallTrace *t,const uint8_t *raster,const uint8_t *protect,const uint8_t *rom,size_t rom_len,const uint8_t *cram,const uint32_t *raw,const uint16_t *owner,const uint8_t *palette,unsigned fw,unsigned fh,unsigned vx,unsigned vy,uint32_t *out,size_t cap,unsigned stride);
unsigned zt_r284_wall_draw(const ZTR284Walls *p,const ZTR206WallTrace *t,const uint8_t *raster,const uint8_t *protect,const uint8_t *rom,size_t rom_len,const uint8_t *cram,const uint32_t *raw,const uint16_t *owner,const uint8_t *palette,unsigned fw,unsigned fh,unsigned vx,unsigned vy,uint32_t *out,size_t cap,unsigned stride);
unsigned zt_r290_smooth_background(const ZTR206WallTrace *t,const uint8_t *raster,const uint8_t *protect,const uint8_t *cram,const uint32_t *raw,const uint16_t *owner,const uint8_t *palette,unsigned fw,unsigned fh,unsigned vx,unsigned vy,uint32_t *out,size_t cap,unsigned stride,uint8_t *mask);
int zt_r285_plane_key(const ZTR206WallTrace *t,uint64_t *id,const uint8_t **a,const uint8_t **b);
int zt_r285_plane_load(ZTR284Walls *p,const char *dir);
unsigned zt_r285_plane_draw(const ZTR284Walls *p,const ZTR206WallTrace *t,const uint8_t *raster,const uint8_t *protect,const uint8_t *cram,const uint32_t *raw,const uint16_t *owner,const uint8_t *palette,unsigned fw,unsigned fh,unsigned vx,unsigned vy,uint32_t *out,size_t cap,unsigned stride);
unsigned zt_r288_plane_draw(const ZTR284Walls *p,const ZTR206WallTrace *t,const uint8_t *raster,const uint8_t *protect,const uint8_t *cram,const uint32_t *raw,const uint16_t *owner,const uint8_t *palette,unsigned fw,unsigned fh,unsigned vx,unsigned vy,uint32_t *out,size_t cap,unsigned stride,uint8_t *mask);
unsigned zt_r301_smooth_background(const ZTR206WallTrace *t,const uint8_t *raster,const uint8_t *protect,const uint8_t *cram,const uint32_t *raw,const uint16_t *owner,const uint8_t *palette,unsigned fw,unsigned fh,unsigned vx,unsigned vy,uint32_t *out,size_t cap,unsigned stride,uint8_t *mask,int projected);
void zt_r301_actor_filter_guard(const ZTR206WallTrace *t,const uint8_t *protect,unsigned fw,unsigned fh,unsigned vx,unsigned vy,uint8_t *mask);
int zt_r286_scenery_load(ZTR284Walls *p,const char *dir);
unsigned zt_r286_scenery_draw(const ZTR284Walls *p,const ZTNativeMenuVDP *v,uint64_t id,const uint32_t *raw,const uint32_t *base,const uint8_t *holes,unsigned fw,unsigned fh,unsigned vx,unsigned vy,uint32_t *out,size_t cap,unsigned stride);
unsigned zt_r286_panorama_draw(const ZTR284Walls *p,const ZTNativeMenuVDP *v,const uint8_t *rom,size_t len,uint64_t id,const uint32_t *raw,const uint32_t *base,const uint8_t *holes,unsigned fw,unsigned fh,unsigned vx,unsigned vy,uint32_t *out,size_t cap,unsigned stride);
int zt_r287_title_load(ZTR284Walls *p,const char *dir);
size_t zt_r287_title_draw(const ZTR284Walls *p,const ZTNativeMenuVDP *v,const uint8_t *rom,size_t len,const uint32_t *frame,unsigned x0,unsigned y0,unsigned w,unsigned h,void (*put)(void*,unsigned,unsigned,uint32_t),void *ctx);
int zt_r295_title_load(ZTR284Walls *p,const char *dir);
size_t zt_r295_title_draw(const ZTR284Walls *p,const ZTNativeMenuVDP *v,const uint8_t *rom,size_t len,const uint32_t *frame,unsigned x0,unsigned y0,unsigned w,unsigned h,void (*put)(void*,unsigned,unsigned,uint32_t),void *ctx);
int zt_r296_title_load(ZTR284Walls *p,const char *dir);
size_t zt_r296_title_draw(const ZTR284Walls *p,const ZTNativeMenuVDP *v,const uint8_t *rom,size_t len,int stage,const uint32_t *frame,unsigned x0,unsigned y0,unsigned w,unsigned h,void (*put)(void*,unsigned,unsigned,uint32_t),void *ctx);
#endif
