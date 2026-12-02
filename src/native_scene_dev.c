#include "native_scene_dev.h"
#include "native_wall_textures_r154.h"
#include "native_planes_r155.h"
#include "native_host_timing_r156.h"
#include "native_raster_stage_r157.h"
#include "native_projection_r157.h"
#include "player_collision_r11.h"
#include <stddef.h>
#include <stdint.h>

/* The Genesis CRAM palette used by the LIVE renderer has not been connected
 * to this development scene. These 16 provisional RGB approximations are
 * based on Alex West's zmap-tools/texture viewer (2019), NOT claimed to be
 * exact cartridge VDP colors. Texture indices, unlike colors, are ROM-exact. */
static const uint32_t dev_palette[16] = {
    0x000000u, 0x002448u, 0x486C90u, 0x90B4D8u,
    0xD8D8FCu, 0x242400u, 0x484800u, 0x246CFCu,
    0x480000u, 0x6C2400u, 0xFC9048u, 0x904824u,
    0xFCFCB4u, 0xD82400u, 0x489024u, 0x000000u
};

typedef struct {
    uint8_t tile;
    unsigned face;
    double distance;
    double u;
} WallHit;

static int texture_collision(const ZTMapCollisionR11 *map, int tilex,
                             int tiley, uint8_t *out_shape) {
    uint8_t raw, prop;
    if(tilex<0 || tiley<0 || tilex>=32 || tiley>=32)return 0;
    raw=map->grid[(unsigned)tiley*32u+(unsigned)tilex];
    prop=map->property[raw];
    *out_shape=prop ? zt_collision_shape_r11(map->shape,prop) : 0u;
    return *out_shape>=1u && *out_shape<=5u;
}

/* The original movement collision test is authoritative for the five wall
 * shapes (R11 $E1B2..$E23D). This *ray traversal* is a development adapter,
 * NOT a claim to reproduce the original projected-wall polygon scheduler.
 * It skips empty grid cells exactly, checks diagonal half-tiles and records
 * the first wall intersection. */
static int raycast_development(const ZTMapCollisionR11 *map,
                               double px, double py, double rx,double ry,
                               WallHit *hit) {
    int cx=(int)px,cy=(int)py;
    int sx=(rx<0.0)?-1:1,sy=(ry<0.0)?-1:1;
    double invx=(rx!=0.0)?((rx<0.0?-1.0:1.0)/rx):1e30;
    double invy=(ry!=0.0)?((ry<0.0?-1.0:1.0)/ry):1e30;
    double nextx=(rx>0.0)?((double)cx+1.0-px)*invx:
                 (rx<0.0)?(px-(double)cx)*invx:1e30;
    double nexty=(ry>0.0)?((double)cy+1.0-py)*invy:
                 (ry<0.0)?(py-(double)cy)*invy:1e30;
    double entry=0.0;
    unsigned face=0u;
    for(unsigned n=0;n<128u;n++) {
        double exit_t=(nextx<nexty)?nextx:nexty;
        uint8_t shape=0u;
        if(cx<0||cy<0||cx>=32||cy>=32)return 0;
        if(texture_collision(map,cx,cy,&shape)) {
            double test_t=entry+1.0/8192.0;
            int solid=0;
            if(test_t>exit_t)test_t=(entry+exit_t)*0.5;
            if(test_t>=0.0 && test_t<=64.0) {
                uint8_t found=0;
                int32_t fx=(int32_t)((px+rx*test_t)*256.0);
                int32_t fy=(int32_t)((py+ry*test_t)*256.0);
                if(zt_map_probe_r11((void *)map,fx,fy,&found)==0 && found)
                    solid=1;
            }
            if(!solid && shape>=2u && shape<=5u) {
                /* Original triangle boundaries: x=y for 2/4; x+y=1
                 * for 3/5 (in local tile coordinates). */
                double denominator=(shape==2u||shape==4u)?(rx-ry):(rx+ry);
                double numerator=(shape==2u||shape==4u)?
                    ((double)cx-(double)cy-px+py):
                    ((double)cx+(double)cy+1.0-px-py);
                if(denominator!=0.0) {
                    double cross=numerator/denominator;
                    if(cross>entry && cross<exit_t) {
                        double after=cross+1.0/4096.0;
                        uint8_t found=0;
                        if(after>exit_t)after=(cross+exit_t)*0.5;
                        if(zt_map_probe_r11((void *)map,
                             (int32_t)((px+rx*after)*256.0),
                             (int32_t)((py+ry*after)*256.0),&found)==0 && found){
                            entry=cross;
                            solid=1;
                        }
                    }
                }
            }
            if(solid) {
                double wx=px+rx*entry, wy=py+ry*entry;
                double f=(face<2u)?(wy-(double)cy):(wx-(double)cx);
                if(shape>=2u) {
                    /* Diagonal has a physical diagonal face; choose its
                     * local intersection length as provisional texture U. */
                    f=(wx-(double)cx + wy-(double)cy)*0.5;
                }
                if(f<0.0)f=0.0;
                if(f>=1.0)f=0.999999999;
                hit->tile=map->grid[(unsigned)cy*32u+(unsigned)cx];
                hit->face=face;
                hit->distance=entry>0.0001?entry:0.0001;
                hit->u=f;
                return 1;
            }
        }
        if(nextx<nexty){
            entry=nextx;
            cx+=sx; nextx+=invx;
            face=(sx>0)?1u:0u;  /* $C7: X-positive / X-negative */
        } else {
            entry=nexty;
            cy+=sy; nexty+=invy;
            face=(sy>0)?2u:3u;  /* Y faces, original axis association */
        }
        if(entry>48.0)return 0;
    }
    return 0;
}

int zt_native_scene_dev_render_pose(const ZTNativePort *port, uint32_t *pixels,
                               size_t capacity,unsigned width,unsigned height,
                               const ZTR156ScenePose *pose) {
    ZTMapCollisionR11 map;
    const uint8_t *ram;
    double px,py,dx,dy,vertical_factor;
    unsigned grid;
    uint8_t raster[ZT_R157_BYTES];
    if(!port || !port->native.rom || port->native.rom_len!=ZT_RETAIL_SIZE ||
       !pixels || width<16u || height<16u || width>4096u || height>4096u ||
       (size_t)width>SIZE_MAX/(size_t)height ||
       capacity<(size_t)width*height || port->level.bytes_copied!=22800u)
        return -1;
    grid=(unsigned)(port->grid.grid_address & 0xffffu);
    if(port->grid.grid_address<0xff0000u || grid>65536u-1024u)
        return -1;
    if(!pose)return -1;
    ram=port->native.ram;
    map=(ZTMapCollisionR11){ram+grid,1024u,ram+0x7bc6u,
                           port->native.rom+0xe23eu};
    px=pose->x;
    py=pose->y;
    /* Original $D6AA..$D6AE moves each projected wall by the product
     * of its scaled height and the signed FF0E1A vertical-motion factor.
     * Applying that term to the development projector is still provisional. */
    vertical_factor=pose->vertical;
    dx=pose->dir_x;
    dy=pose->dir_y;
    if((dx==0.0 && dy==0.0)||px<0.0||py<0.0||px>=32.0||py>=32.0)
        return -2;
    /* R157: all provisional scene pixels are now indexed in the original
     * 128x80 four-way-interleaved sample layout, separate from game RAM.
     * The wall projector and shading remain provisional and must not be
     * presented as original Genesis polygon processing. */
    for(unsigned y=0u;y<ZT_R157_HEIGHT;y++)for(unsigned x=0u;x<ZT_R157_WIDTH;x++){
        uint8_t color;
        if(zt_r155_plane_index(port->native.rom,port->native.rom_len,
                 x,y,&color)!=0 || zt_r157_stage_set(raster,sizeof(raster),
                 x,y,color)!=0)return -3;
    }
    for(unsigned x=0;x<ZT_R157_WIDTH;x++) {
        double camera=2.0*((double)x+0.5)/(double)ZT_R157_WIDTH-1.0;
        /* Original $CA86/CA B4 adds 64 after lateral/depth: the projected
         * horizontal half-width is 64 original raster samples. Use the
         * matching camera-plane slope, not R156's arbitrary 0.66 FOV. */
        double rx=dx-dy*camera;
        double ry=dy+dx*camera;
        WallHit wh;
        unsigned u, y0, y1;
        double wall_height, top, bottom;
        ZTR157EndpointProjection original;
        if(!raycast_development(&map,px,py,rx,ry,&wh))continue;
        u=(unsigned)(wh.u*128.0);
        if(u>=128u)u=127u;
        /* Project the recovered collision hit through the original M68000
         * ASR.L #6, DIVS.W and 65536/forward scale at $CA70..$CAC8.
         * Geometry/ray visibility is STILL a provisional DDA adapter. */
        if(zt_r157_project_world(px,py,dx,dy,
              px+rx*wh.distance,py+ry*wh.distance,&original)!=0)continue;
        wall_height=(double)original.pixel_height;
        top=((double)ZT_R157_HEIGHT-wall_height)*0.5 + wall_height*vertical_factor;
        bottom=top+wall_height;
        /* Clamp before casting: negative heights/very close walls must
         * never undergo a floating-to-unsigned conversion out of range. */
        if(bottom<=0.0 || top>=(double)ZT_R157_HEIGHT)continue;
        y0=(top<=0.0)?0u:(unsigned)top;
        if((double)y0<top)++y0; /* do not sample above wall top */
        y1=(bottom>=(double)ZT_R157_HEIGHT)?ZT_R157_HEIGHT:(unsigned)bottom;
        if(bottom<(double)ZT_R157_HEIGHT && (double)y1<bottom)++y1;
        if(y0>=y1)continue;
        for(unsigned y=y0;y<y1;y++) {
            double source_y=((double)y+0.5-top)*64.0/wall_height;
            unsigned v=source_y<=0.0?0u:source_y>=64.0?63u:(unsigned)source_y;
            ZTR154Texel texel;
            if(zt_r154_wall_texel(ram,65536u,
                  port->native.rom,port->native.rom_len,wh.tile,wh.face,
                  u,v,&texel)!=0)return -3;
            if(texel.palette_index && zt_r157_stage_set(raster,sizeof(raster),
                                                x,y,texel.palette_index)!=0)return -3;
        }
    }
    return zt_r157_stage_present(raster,sizeof(raster),dev_palette,
                                   pixels,capacity,width,height);
}

/* Preserve the original R154/R155 exact-pose API for existing callers and
 * regression comparisons. Interpolation is only opt-in at host presentation. */
int zt_native_scene_dev_render(const ZTNativePort *port,uint32_t *pixels,
                               size_t capacity,unsigned width,unsigned height){
    ZTR156ScenePose pose;
    if(!port || zt_r156_pose_from_ram(port->native.ram,65536u,&pose)!=0)
        return -1;
    return zt_native_scene_dev_render_pose(port,pixels,capacity,width,height,
                                           &pose);
}
