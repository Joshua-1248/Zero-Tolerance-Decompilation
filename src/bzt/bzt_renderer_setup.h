#ifndef BZT_RENDERER_SETUP_H
#define BZT_RENDERER_SETUP_H
#include "bzt_native.h"
/* July $1D44 normal branch (special palette override $11F70 excluded),
 * $DCB8/$DCBE vertical table rebuild. Returns 0 on success, negative
 * on unsupported state. No writes on rejected input. */
int bzt_july_scale(const BZTProfile*,const uint8_t*,size_t,uint8_t ram[65536],int force);
int bzt_july_mode(const BZTProfile*,const uint8_t*,size_t,uint8_t ram[65536],uint16_t requested);
/* $C108..$C21A first renderer setup. Returns next ROM PC, not a
 * completed render. Caller must preserve the surrounding call frame. */
int bzt_july_render_prefix(const BZTProfile*,uint8_t ram[65536],uint32_t *next_pc);
/* Cold spawn special-cell return, then original first angle dispatch
 * and quadrant-IV initial grid stepping ($CA60..$CAE4). Register values
 * are retained for the next reconstruction; not a completed ray. */
typedef struct {uint16_t angle,d[8];uint32_t a0,a1,a2,a4,a5,next_pc;} BZTRaySeed;
int bzt_july_first_ray(const BZTProfile*,const uint8_t*,size_t,uint8_t ram[65536],BZTRaySeed*);
/* All ray directions; cardinal rays use the shared axis-aligned scanner.
 * Stops at unsupported property handlers or wall projection boundaries. */
int bzt_july_ray_seed(const BZTProfile*,const uint8_t*,size_t,const uint8_t ram[65536],unsigned angle,BZTRaySeed*);
typedef struct {unsigned candidates,steps;uint32_t hit, next_pc;unsigned property,axis;uint32_t pending_face,origin_return;uint16_t face_x,face_y;} BZTRayTrace;
int bzt_july_ray_walk(const BZTProfile*,const uint8_t*,size_t,uint8_t ram[65536],BZTRaySeed*,BZTRayTrace*);
/* Consume the non-duplicate hit record, keeping BZT's additional $3D5E
 * cell pointer and the exact side-specific projection continuation. */
int bzt_july_ray_hit_prefix(const BZTProfile*,uint8_t ram[65536],BZTRaySeed*,BZTRayTrace*);
/* The ordinary property-1 face paths $CE68/$CEA6/$CEEA/$CF2A,
 * including BZT persistent visibility metadata and the two camera-space
 * endpoints. Stops at the shared projection/clipping routine $D276. */
int bzt_july_wall_face(const BZTProfile*,uint8_t ram[65536],BZTRaySeed*,BZTRayTrace*);
/* July $D276..$D4E2: original signed projection and four clipping paths.
 * A normal early RTS is reported as next_pc=$D4E2 (not an error). */
int bzt_july_project(const BZTProfile*,uint8_t ram[65536],uint32_t *next_pc);
/* $D4E4..$D634: screen clip, texture pointers and fixed-point column span.
 * The state is retained explicitly for the next original drawing routine. */
typedef struct {uint32_t a[6],d[8],next_pc; unsigned columns,drawn,culled;} BZTWallSpan;
int bzt_july_span_resume(const BZTProfile*,uint8_t ram[65536],BZTWallSpan*);
int bzt_july_span(const BZTProfile*,uint8_t ram[65536],BZTWallSpan*);
/* Ordinary $D634..$D756 span, mode zero; normal and close-range projected heights.
 * Returns a bounded error without changing RAM if an unsupported branch
 * would be needed. Draws into original interleaved RAM raster, not VRAM. */
int bzt_july_draw_span(const BZTProfile*,const uint8_t*,size_t,uint8_t ram[65536],BZTWallSpan*);
int bzt_july_draw_column(unsigned height,const uint8_t backdrop[80],const uint8_t upper[32],const uint8_t lower[32],uint8_t *dest,size_t len);
/* Resume only a verified ordinary-ray RTS. 0 = next seed ready;
 * 1 = explicit next unsupported entry or iteration exit; negative = guard. */
int bzt_july_ray_return(const BZTProfile*,const uint8_t*,size_t,uint8_t ram[65536],uint32_t,uint32_t*,BZTRaySeed*);
int bzt_july_postray(const BZTProfile*,const uint8_t*,size_t,uint8_t ram[65536],uint32_t*);
int bzt_july_camera_offset(const BZTProfile*,uint8_t ram[65536],int restore);
int bzt_july_empty_actor_return_to(const BZTProfile*,uint8_t ram[65536],uint32_t*,uint32_t);
int bzt_july_render_actors_to(const BZTProfile*,const uint8_t*,size_t,uint8_t ram[65536],uint32_t*,uint32_t);
int bzt_july_empty_actor_return(const BZTProfile*,uint8_t ram[65536],uint32_t*);
int bzt_july_draw_wall_enemy_r564(const BZTProfile*p,const uint8_t*rom,size_t n,uint8_t r[65536],uint32_t actor,uint16_t scale,int16_t center);
#endif
