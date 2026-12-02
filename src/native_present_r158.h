#ifndef ZT_NATIVE_PRESENT_R158_H
#define ZT_NATIVE_PRESENT_R158_H
/* R158 host presentation of the native original game.
 *
 * Exact mode: the 320x224 screen is composed from the VDP state that the
 * original code and its VBlank DMA produced (plane A star field / sky,
 * plane B HUD + 3D view tiles at VRAM $0020, sprites, CRAM).
 *
 * Smooth Presentation (AVP technique): the camera pose is interpolated
 * between the last two completed original main-loop passes, the ORIGINAL
 * view renderer ($00B9A6, reconstructed) is re-run on a scratch copy of
 * work RAM with that pose, and its 10,240-byte raster replaces tiles 1-320
 * in a scratch copy of VRAM.  Game RAM, VDP state and timing are never
 * modified; no extra game ticks are executed.  Limitation: the plane-A
 * sky/star field and sprites still update once per original pass. */
#include "native_game_r158.h"
#include <stddef.h>
#include <stdint.h>

typedef struct {
    uint16_t x, y;        /* $FF0DEC/$FF0DEE, 8.8 tile units */
    uint16_t angle;       /* $FF0E04, 0..511 */
    int16_t vertical;     /* $FF0E1A */
    uint64_t tick;        /* main-loop pass that produced this pose */
} ZTR158Pose;

/* R206: accepted original wall columns, in packed 128-column space.
 * Texture words come from the ORIGINAL selected metatexture, not collision cells.
 * u256 is the source pair coordinate in 8.8; height256 is the inverse-depth
 * height accumulator. The wall map marks actual original texture stores. */
typedef struct {
    uint32_t segment, height256;
    int32_t height_step;
    uint16_t tex[8], u256;
    int16_t u_step, pitch, offset;
    uint8_t shade[256], valid, shade_observed;
    /* R224: original floor/ceiling column, validated by both copy spans. */
    uint8_t background[80], background_flags;
    uint16_t background_base;
    /* R234: observed complete centered table-scaler height (zero = unknown). */
    uint8_t scaler_height;
    /* R237: actual original-scaler source row + 1, zero if unverified. */
    uint8_t direct_row[80];
} ZTR206WallColumn;
/* R207 original actor projection and last depth-approved source writes. */
#define ZT_R207_MAX_ACTORS 256u
typedef struct {
    uint32_t art;
    int16_t x,y,w,h,depth;
    uint8_t flip;
} ZTR207Actor;
typedef struct {
    uint32_t shade;
    uint16_t id,source;
    uint8_t value, under, under_valid; /* 0 unknown, 1 pre-actor background, 2 verified prior actor */
} ZTR207ActorSample;
typedef struct {
    ZTR206WallColumn column[128];
    uint8_t wall[10240];
    /* R360: exact rows overwritten by the original $D6A8 span clipper. */
    uint8_t span_clip[10240];
    unsigned segments, accepted;
    ZTR207Actor actors[ZT_R207_MAX_ACTORS];
    ZTR207ActorSample sample[10240];
    /* R244: one proven earlier actor source per overwritten packed byte. */
    ZTR207ActorSample prior[10240];
    /* R259: third opaque layer, retained only through verified write chains. */
    ZTR207ActorSample prior_deep[10240];
    /* R246: depth-approved zero-source reads that did not write the raster. */
    ZTR207ActorSample transparent[10240];
    /* R249: one earlier skipped read, with unchanged underlying raster. */
    ZTR207ActorSample transparent_prior[10240];
    unsigned actor_count,actor_stores;
    /* R290: final verified background writes, independent of wall-column capture. */
    uint8_t gradient_source[10240],gradient_tables[160],gradient_valid;
    /* Original composite descriptor/bank identity and display-cell position. */
    struct { uint64_t id; uint8_t x,y,w,h; } composite[ZT_R207_MAX_ACTORS];
} ZTR206WallTrace;
int zt_r206_render_view_trace(const ZTR158Game *g,const ZTR158Pose *pose,
                             uint8_t raster[10240],uint8_t actor[10240],
                             ZTR206WallTrace *walls);

/* R166: host-only memoization of an original-ROM scratch view. Cache keys
 * include the original loop-head snapshot and all quantized pose words.
 * CRAM, VDP sprites and HUD are composed afresh on every presentation. */
typedef struct {
    uint64_t head_tick, texture_key;
    ZTR158Pose pose;
    uint8_t raster[10240];
    int valid;
    uint64_t r220_origin; /* VBlank when the worker captured its inputs */
    int r220_independent; /* uses a validated completed renderer snapshot */
    int r220_late; /* bounded, coherent prior-scene raster accepted by GUI worker */
    int actor_valid,used; /* R205: trace belongs to cached raster; used this frame */
    uint8_t actor[10240];
    ZTR206WallTrace walls;
    /* R213: optional realtime work budget, diagnostics and retry backoff. */
    uint64_t retry_vblank, failed_tick;
    uint64_t scratch_attempts, scratch_failures, scratch_budget_skips, scratch_timeouts;
    uint64_t scratch_ns, scratch_max_ns, scratch_steps;
    uint32_t scratch_fault_pc, scratch_fault_info;
    int scratch_status; /* 0 none, 1 cache, 2 fresh, -1 deadline, -2 fault, -3 timeout, -4 backoff */
} ZTR166ViewCache;

/* Live original renderer observation, published only with a completed raster. */
int zt_r229_trace_begin(ZTR158Game *g,unsigned slot);
void zt_r229_trace_step(ZTR158Game *g,ZTCpu *c);
void zt_r229_trace_end(ZTR158Game *g,unsigned slot,uint64_t serial);
void zt_r229_trace_destroy(ZTR158Game *g);
int zt_r229_live_cache(const ZTR158Game *g,ZTR166ViewCache *cache);

/* Source-backed HUD minimap name table is 10x10 cells, C89A..CD2C.
 * Separate presentation cache: 30 Hz from the 60 Hz gameplay clock. */
#define ZT_R208_MAP_X 104u
#define ZT_R208_MAP_Y 136u
#define ZT_R208_MAP_SIZE 80u
typedef struct {uint32_t pixels[80*80];uint64_t slot;unsigned level,valid;} ZTR208MapCache;
/* R220: independent optional source when the exact VDP raster is between
 * completed renderer outputs. Original mode keeps its strict match. */
const ZTR208RenderSnapshot *zt_r220_source_snapshot(const ZTR158Game *g);
int zt_r220_smooth_pose(const ZTR158Game *g,double vblank_phase,ZTR158Pose *out);
uint64_t zt_r220_source_key(const ZTR158Game *g);
uint64_t zt_r220_texture_key(const ZTR158Game *g);
uint64_t zt_r209_visual_texture_key(const ZTR158Game *g);
int zt_r209_replay_visual_textures(const ZTR158Game *g,const ZTR208RenderSnapshot *s,uint8_t ram[65536]);
void zt_r208_automap_present(ZTR208MapCache *cache,uint32_t *frame,size_t stride,
                             uint64_t vblank,unsigned level,int enabled);
/* Fast exact 2x host pixel upscale. Output is XRGB8888 pixel values, for
 * native X11 32bpp visuals with R/G/B masks 00FF0000/0000FF00/000000FF. */
void zt_r166_upscale_2x_xrgb32(const uint32_t *src, size_t src_stride,
                               uint8_t *dst, size_t dst_bytes_per_line,
                               unsigned width, unsigned height);

void zt_r158_pose_from_ram(const uint8_t ram[65536], ZTR158Pose *out);
/* Interpolate in original units; returns 1 when the change is a
 * discontinuity (teleport, level change, >1 tile, >64 angle units). */
int zt_r158_pose_lerp(const ZTR158Pose *a, const ZTR158Pose *b, double t, ZTR158Pose *out);

/* Pose for Smooth Presentation at a fraction (0..1) of the current host
 * VBlank interval, between the last two original loop-head poses. */
int zt_r158_smooth_pose(const ZTR158Game *g, double vblank_phase, ZTR158Pose *out);
/* Compose the current screen.  interp==NULL: exact original frame. */
int zt_r166_present_cached(const ZTR158Game *g,const ZTR158Pose *interp,
                           ZTR166ViewCache *cache,uint32_t *rgb,size_t stride,
                           unsigned width,unsigned height);
/* Compose colors and exact palette/ownership in the SAME VDP pass. */
int zt_r212_present_owned(const ZTR158Game *g,const ZTR158Pose *interp,
                           ZTR166ViewCache *cache,uint32_t *rgb,size_t stride,
                           unsigned width,unsigned height,int trace_actors,
                           uint16_t *owner,uint8_t *palette);
/* Deadline is absolute CLOCK_MONOTONIC ns. Zero retains unbounded
 * offline fixture behavior. Timeout never changes live gameplay state. */
uint64_t zt_r213_monotonic_ns(void);
int zt_r213_present_owned(const ZTR158Game *g,const ZTR158Pose *interp,
                           ZTR166ViewCache *cache,uint32_t *rgb,size_t stride,
                           unsigned width,unsigned height,int trace_actors,
                           uint16_t *owner,uint8_t *palette,uint64_t deadline);
/* GUI cache-only composition with backdrop ownership metadata. */
int zt_r225_present_owned(const ZTR158Game *g,const ZTR158Pose *interp,
                           ZTR166ViewCache *cache,uint32_t *rgb,size_t stride,
                           unsigned width,unsigned height,int trace_actors,
                           uint16_t *owner,uint8_t *palette,uint8_t *under);
int zt_r221_present_owned(const ZTR158Game *g,const ZTR158Pose *interp,
                           ZTR166ViewCache *cache,uint32_t *rgb,size_t stride,
                           unsigned width,unsigned height,int trace_actors,
                           uint16_t *owner,uint8_t *palette);
int zt_r205_present_cached(const ZTR158Game *g,const ZTR158Pose *interp,
                           ZTR166ViewCache *cache,uint32_t *rgb,size_t stride,
                           unsigned width,unsigned height,int trace_actors);
int zt_r158_present(const ZTR158Game *g, const ZTR158Pose *interp,
                    uint32_t *rgb, size_t stride, unsigned width, unsigned height);
/* Re-run the original view renderer for an arbitrary pose on scratch RAM.
 * Writes the 10,240-byte original raster.  Never touches g. */
int zt_r158_render_view_scratch(const ZTR158Game *g, const ZTR158Pose *pose,
                                uint8_t raster[10240]);
/* Optional original actor-write trace on scratch RAM; one byte per packed
 * raster byte. Zero means not written by the identified actor blitters. */
int zt_r205_render_view_trace(const ZTR158Game *g,const ZTR158Pose *pose,
                             uint8_t raster[10240],uint8_t actor[10240]);
/* R215 optional asynchronous trace: caller owns cache, worker owns copies. */
typedef struct ZTR215Worker ZTR215Worker;
ZTR215Worker *zt_r215_worker_create(void);
void zt_r215_worker_destroy(ZTR215Worker *w);
int zt_r220_worker_poll(ZTR215Worker *w,const ZTR158Game *g,const ZTR158Pose *pose,
                       int trace,ZTR166ViewCache *cache);
int zt_r215_worker_poll(ZTR215Worker *w,const ZTR158Game *g,const ZTR158Pose *pose,
                       int trace,ZTR166ViewCache *cache);
int zt_r286_present_owned(const ZTR158Game *g,const ZTR158Pose *interp,ZTR166ViewCache *cache,uint32_t *rgb,size_t stride,unsigned width,unsigned height,int trace_actors,uint16_t *owner,uint8_t *palette,uint8_t *under,ZTNativeMenuVDP *scenery);
#endif
