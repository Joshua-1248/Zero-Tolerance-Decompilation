#include "native_highres_world_r162.h"
#include "native_wall_textures_r154.h"
#include <math.h>
#include <string.h>

#define ZT_R162_MAX_W 4096u
#define ZT_R162_MAX_H 4096u
#define ZT_R162_MAP_CELLS 1024u

typedef struct {
    uint8_t tile;
    unsigned face;
    unsigned shape;
    double distance;
    double u;
} ZTR162Hit;
static unsigned be16(const uint8_t *r,unsigned at){return ((unsigned)r[at]<<8)|r[at+1u];}
static unsigned be32(const uint8_t *r,unsigned at){return be16(r,at)*65536u+be16(r,at+2u);}
static uint32_t rgb_color(const uint8_t *cram,unsigned palette){
    unsigned w=be16(cram,(palette&63u)*2u);
    unsigned red=((w>>1u)&7u)*255u/7u;
    unsigned green=((w>>5u)&7u)*255u/7u;
    unsigned blue=((w>>9u)&7u)*255u/7u;
    return 0xff000000u | red<<16u | green<<8u | blue;
}
static unsigned collision_shape(const ZTR162WorldScene *s,const uint8_t *grid,
                                unsigned x,unsigned y){
    uint8_t tile=grid[y*32u+x];
    uint8_t property=s->ram[0x7bc6u+tile];
    return property?s->rom[0xe23eu+property]:0u;
}
static int solid_at(const ZTR162WorldScene *s,const uint8_t *grid,
                    int tx,int ty,double px,double py,unsigned *shape_out){
    unsigned shape;
    double ux,uy;
    if(tx<0||tx>=32||ty<0||ty>=32)return 0;
    shape=collision_shape(s,grid,(unsigned)tx,(unsigned)ty);
    if(shape_out)*shape_out=shape;
    if(shape==0||shape>5)return 0;
    if(shape==1)return 1;
    ux=px-tx;uy=py-ty;
    if(ux<0.0||ux>1.0||uy<0.0||uy>1.0)return 0;
    /* Same half-cell predicates as the recovered $E1B2 collision shapes.
     * The exact face/rendering logic may differ from collision and remains
     * subject to original-renderer differential comparisons. */
    if(shape==2u)return ux>=uy;
    if(shape==3u)return ux+uy>=1.0;
    if(shape==4u)return ux<=uy;
    return ux+uy<=1.0;
}
static int trace_ray(const ZTR162WorldScene *s,const uint8_t *grid,
                     double px,double py,double dx,double dy,ZTR162Hit *hit){
    int tx=(int)floor(px),ty=(int)floor(py);
    int stepx=dx<0.0?-1:1,stepy=dy<0.0?-1:1;
    double ax=dx<0.0?-dx:dx,ay=dy<0.0?-dy:dy;
    double deltax=ax>1e-15?1.0/ax:1e30, deltay=ay>1e-15?1.0/ay:1e30;
    double nextx=ax>1e-15?(dx>0.0?(tx+1.0-px):(px-tx))*deltax:1e30;
    double nexty=ay>1e-15?(dy>0.0?(ty+1.0-py):(py-ty))*deltay:1e30;
    double entry=0.0;
    unsigned face=0;
    for(unsigned n=0;n<256u;n++){
        double exit_t=nextx<nexty?nextx:nexty;
        unsigned shape=0;
        if(tx<0||ty<0||tx>=32||ty>=32||entry>48.0)return 0;
        if(entry<0.0)entry=0.0;
        if(exit_t>entry && solid_at(s,grid,tx,ty,px+dx*(entry+fmin((exit_t-entry)*0.5,1e-5)),
                                         py+dy*(entry+fmin((exit_t-entry)*0.5,1e-5)),&shape)){
            double wx=px+dx*entry,wy=py+dy*entry;
            double u=face<2u?wy-ty:wx-tx;
            if(u<0.0)u=0.0;
            if(u>=1.0)u=nextafter(1.0,0.0);
            hit->tile=grid[(unsigned)ty*32u+(unsigned)tx];
            hit->face=face;
            hit->shape=shape;
            hit->distance=fmax(entry,0.0001);
            hit->u=u;
            return 1;
        }
        if(shape>=2u&&shape<=5u && exit_t>entry){
            /* Entering a triangle across its internal diagonal rather than
             * an axis boundary. Search only this cell interval, never nearby
             * cells, to avoid false foreground walls. */
            double denom=(shape==2u||shape==4u)?dx-dy:dx+dy;
            double numer=(shape==2u||shape==4u)?
                (tx-ty-px+py):(tx+ty+1.0-px-py);
            if(fabs(denom)>1e-15){
                double cross=numer/denom;
                double after;
                if(cross>entry+1e-8&&cross<exit_t-1e-8){
                    after=cross+fmin((exit_t-cross)*0.5,1e-5);
                    if(solid_at(s,grid,tx,ty,px+dx*after,py+dy*after,NULL)){
                        double wx=px+dx*cross;
                        double u=(shape==2u||shape==4u)?(wx-tx):(wx-tx);
                        if(u<0.0)u=0.0;
                        if(u>=1.0)u=nextafter(1.0,0.0);
                        hit->tile=grid[(unsigned)ty*32u+(unsigned)tx];
                        hit->face=face; /* provisional diagonal face selection */
                        hit->shape=shape;
                        hit->distance=fmax(cross,0.0001);
                        hit->u=u;
                        return 1;
                    }
                }
            }
        }
        if(nextx<nexty){entry=nextx;nextx+=deltax;tx+=stepx;face=stepx>0?1u:0u;}
        else{entry=nexty;nexty+=deltay;ty+=stepy;face=stepy>0?2u:3u;}
    }
    return 0;
}
int zt_r162_world_render_columns(const ZTR162WorldScene *s,uint32_t *out,
                                 size_t out_pixels,unsigned stride,unsigned width,
                                 unsigned height,ZTR162WallColumn *columns,
                                 size_t column_count,ZTR162WorldStats *stats){
    uint32_t address;
    const uint8_t *grid;
    double px,py,dx,dy,mag;
    ZTR162WorldStats local={0};
    if(!s||!out||!s->ram||!s->rom||!s->cram||
       s->ram_len<65536u||s->rom_len<0x12ef26u+255u*512u||s->cram_len<128u||
       width<16u||height<16u||width>ZT_R162_MAX_W||height>ZT_R162_MAX_H||
       stride<width||stride>(size_t)-1/height||out_pixels<(size_t)stride*height||
       (columns&&column_count<width))return -1;
    address=be32(s->ram,0x1024u);
    if(address<0xff0000u||address>0xffff00u || (address&0xffffu)>65536u-ZT_R162_MAP_CELLS)return -2;
    grid=s->ram+(address&0xffffu);
    /* Original $B9A6 subtracts ASR.W #3 of the direction from each
     * coordinate before calling $B9D2. Reproduce signed rounding. */
    int sx=s->dir_x,sy=s->dir_y;
    int bx=sx>=0?sx/8:-((-sx+7)/8),by=sy>=0?sy/8:-((-sy+7)/8);
    px=(double)((int)s->x-bx)/256.0;py=(double)((int)s->y-by)/256.0;
    dx=(double)s->dir_x/256.0;dy=(double)s->dir_y/256.0;
    mag=hypot(dx,dy);
    if(!(mag>0.25&&mag<2.0)||px<0||px>=32||py<0||py>=32)return -3;
    dx/=mag;dy/=mag;
    for(unsigned y=0;y<height;y++)memset(out+(size_t)y*stride,0,(size_t)width*sizeof(*out));
    if(columns)memset(columns,0,(size_t)width*sizeof(*columns));
    for(unsigned x=0;x<width;x++){
        double camera=(2.0*((double)x+0.5)/width-1.0);
        double rx=dx-dy*camera,ry=dy+dx*camera;
        ZTR162Hit hit;
        double wall_height,top,bottom;
        unsigned first,last,u;
        local.rays++;
        if(!trace_ray(s,grid,px,py,rx,ry,&hit))continue;
        local.wall_hits++;
        if(hit.shape>=2u)local.diagonal_hits++;
        /* R157's recovered projection gives wall_height = 64 / depth
         * in the original 80-sample raster; here it is evaluated at a
         * genuinely variable vertical sample count (not upscaled pixels). */
        wall_height=64.0*height/(80.0*hit.distance*mag);
        top=0.5*(height-wall_height)+wall_height*s->vertical/256.0;
        bottom=top+wall_height;
        if(columns){
            ZTR162WallColumn *col=columns+x;
            col->hit=1u;
            col->tile=hit.tile;
            col->face=(uint8_t)hit.face;
            col->shape=(uint8_t)hit.shape;
            col->u=hit.u;
            col->distance=hit.distance;
            col->top=top;
            col->bottom=bottom;
        }
        if(bottom<=0.0||top>=height)continue;
        first=top<=0.5?0u:(unsigned)ceil(top-0.5);
        last=bottom<=0.5?0u:bottom>=height?height:(unsigned)ceil(bottom-0.5);
        if(columns){columns[x].first=first;columns[x].last=last;}
        if(first>=last)continue;
        u=(unsigned)(hit.u*128.0);
        if(u>127u)u=127u;
        uint64_t valid=0;uint32_t colors[64];
        for(unsigned y=first;y<last;y++){
            double coord=((double)y+0.5-top)*64.0/wall_height;
            unsigned v=coord<=0.0?0u:coord>=64.0?63u:(unsigned)coord;
            if(!(valid&(UINT64_C(1)<<v))){
                ZTR154Texel t;
                if(zt_r154_wall_texel(s->ram,s->ram_len,s->rom,s->rom_len,
                                     hit.tile,hit.face,u,v,&t))return -4;
                colors[v]=t.palette_index?rgb_color(s->cram,t.palette_index):0u;
                valid|=UINT64_C(1)<<v;
            }
            if(colors[v]){
                out[(size_t)y*stride+x]=colors[v];
                local.drawn_pixels++;
            } else local.transparent_texels++;
        }
    }
    if(stats)*stats=local;
    return 0;
}

int zt_r162_world_render(const ZTR162WorldScene *scene,uint32_t *out,
                         size_t out_pixels,unsigned stride,unsigned width,
                         unsigned height,ZTR162WorldStats *stats){
    return zt_r162_world_render_columns(scene,out,out_pixels,stride,width,height,
                                        NULL,0u,stats);
}
