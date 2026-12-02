#include "native_highres_layers_r163.h"
#include <math.h>
#include <string.h>
#include <stdint.h>

#define ZT_R163_MAX_RESOLUTION 4096u

static int valid_image(size_t allocated, unsigned stride,
                       unsigned width, unsigned height) {
    return width && height && width<=ZT_R163_MAX_RESOLUTION &&
           height<=ZT_R163_MAX_RESOLUTION && stride>=width &&
           (size_t)stride<=SIZE_MAX/(size_t)height &&
           allocated>=(size_t)stride*(size_t)height;
}

int zt_r163_depth_from_walls(const uint32_t *wall_rgba, size_t wall_pixels,
                              unsigned wall_stride, unsigned width, unsigned height,
                              const ZTR162WallColumn *columns, size_t column_count,
                              double *depth, size_t depth_pixels,
                              unsigned depth_stride) {
    if (!wall_rgba || !columns || !depth || column_count<width ||
        !valid_image(wall_pixels,wall_stride,width,height) ||
        !valid_image(depth_pixels,depth_stride,width,height)) return -1;
    /* The caller must not pass invalid hit records: depth is a hard safety
     * boundary for actor occlusion, so validate all rays before any writes. */
    for (unsigned x=0; x<width; x++) {
        const ZTR162WallColumn *c=columns+x;
        if(c->hit && (!(c->distance>0.0) || !isfinite(c->distance) ||
                      c->first>c->last || c->last>height)) return -2;
    }
    for (unsigned y=0; y<height; y++) for (unsigned x=0; x<width; x++) {
        const ZTR162WallColumn *c=columns+x;
        uint32_t px=wall_rgba[(size_t)y*wall_stride+x];
        depth[(size_t)y*depth_stride+x] =
            c->hit && y>=c->first && y<c->last && (px>>24u)!=0u ?
                c->distance : INFINITY;
    }
    return 0;
}

int zt_r163_sprite_composite(uint32_t *world, size_t world_pixels,
                              unsigned world_stride, unsigned width, unsigned height,
                              double *depth, size_t depth_pixels, unsigned depth_stride,
                              const uint32_t *sprite, size_t sprite_pixels,
                              unsigned sprite_stride, unsigned sprite_width,
                              unsigned sprite_height, int dst_x, int dst_y,
                              double sprite_depth, ZTR163SpriteStats *stats) {
    ZTR163SpriteStats s={0};
    if (!world || !depth || !sprite ||
        !valid_image(world_pixels,world_stride,width,height) ||
        !valid_image(depth_pixels,depth_stride,width,height) ||
        !valid_image(sprite_pixels,sprite_stride,sprite_width,sprite_height) ||
        !(sprite_depth>0.0) || !isfinite(sprite_depth)) return -1;
    for (unsigned sy=0; sy<sprite_height; sy++) {
        int64_t dy=(int64_t)dst_y+(int64_t)sy;
        for (unsigned sx=0; sx<sprite_width; sx++) {
            int64_t dx=(int64_t)dst_x+(int64_t)sx;
            uint32_t pixel=sprite[(size_t)sy*sprite_stride+sx];
            s.considered++;
            if ((pixel>>24u)==0u){s.transparent++;continue;}
            if (dx<0 || dy<0 || dx>=(int64_t)width || dy>=(int64_t)height){
                s.clipped++;continue;
            }
            {
                size_t z_at=(size_t)dy*depth_stride+(size_t)dx;
                double z=depth[z_at];
                if (!(sprite_depth<z)) {s.hidden_by_depth++;continue;}
                world[(size_t)dy*world_stride+(size_t)dx]=pixel;
                depth[z_at]=sprite_depth;
                s.drawn++;
            }
        }
    }
    if(stats)*stats=s;
    return 0;
}
