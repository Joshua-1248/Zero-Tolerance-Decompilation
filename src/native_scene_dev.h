#ifndef ZT_NATIVE_SCENE_DEV_H
#define ZT_NATIVE_SCENE_DEV_H
#include <stdint.h>
#include <stddef.h>
#include "port.h"
#include "native_host_timing_r156.h"

/* R155: native DEVELOPMENT scene with exact original ROM wall texels and
 * ZMAP 4x2 metatexture assignment. DDA projection, diagonal-wall raster
 * geometry, color palette, floor/ceiling shader and GUI composition are provisional;
 * it is not the original $C9A8..$D73E scene pipeline or a finished game.
 * This renderer never changes game simulation, collision, or ROM/RAM. */
int zt_native_scene_dev_render_pose(const ZTNativePort *port,uint32_t *rgb,
                               size_t pixels,unsigned width,unsigned height,
                               const ZTR156ScenePose *pose);
int zt_native_scene_dev_render(const ZTNativePort *port, uint32_t *rgb,
                               size_t pixels, unsigned width,unsigned height);
#endif
