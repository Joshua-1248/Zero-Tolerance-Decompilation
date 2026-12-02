#ifndef ZT_NATIVE_AUTOMAP_SMOOTH_R352_H
#define ZT_NATIVE_AUTOMAP_SMOOTH_R352_H
#include "native_automap_scale_r348.h"
#define ZT_R352_SIDE 256u
/* World coordinates use the original 8.8 format: 32 units per texel. */
typedef struct { unsigned x,y; } ZTR352Point;
typedef struct { ZTR352Point a,b; uint64_t start; unsigned span; int valid; } ZTR352Follow;
typedef struct { int dx,dy; uint32_t texels[64]; } ZTR352Marker;
/* Four native glyphs per participant, including the local viewer. */
#define ZT_R352_MARKER_CAPACITY 144u
typedef struct { unsigned count; ZTR352Marker marker[ZT_R352_MARKER_CAPACITY]; } ZTR352Markers;
static inline void r352_follow_sample(ZTR352Follow *f,ZTR352Point p,uint64_t vb,int continuous){
    uint64_t gap=vb>=f->start?vb-f->start:0;
    int dx=(int)p.x-(int)f->b.x,dy=(int)p.y-(int)f->b.y;
    if(!continuous||!f->valid||!gap||gap>4u||dx>256||dx< -256||dy>256||dy< -256){f->a=p;f->span=1;}
    else {f->a=f->b;f->span=(unsigned)gap;}
    f->b=p;f->start=vb;f->valid=1;
}
static inline ZTR352Point r352_follow_at(const ZTR352Follow *f,uint64_t vb,double phase){
    if(!f->valid||!f->span||vb<f->start)return f->b;
    double t=((double)(vb-f->start)+phase)/f->span;
    if(t<=0.0)return f->a;
    if(t>=1.0)return f->b;
    return (ZTR352Point){(unsigned)((double)f->a.x+((double)f->b.x-f->a.x)*t+0.5),
                         (unsigned)((double)f->a.y+((double)f->b.y-f->a.y)*t+0.5)};
}
static inline unsigned r352_origin(unsigned pos,unsigned cells){
    return r342_clamp((int)pos-(int)(cells*128u),(32u-cells)*256u);
}
static inline ZTR346MapPlan r352_plan(ZTR345MapClock *c,int active,const ZTNativeMenuVDP *v,uint64_t vb,unsigned level,int zoom){
    if(!active||!zt_r347_cells(zoom)||!zt_r346_map_sample_safe(v)){c->valid=0;return ZT_R346_MAP_HIDDEN;}
    return zt_r345_zoom_due(c,vb,level,zoom)?ZT_R346_MAP_SAMPLE:ZT_R346_MAP_REUSE;
}
/* Reconstruct the full map at original texel resolution, with the same
 * tile decoder and actor/descriptor rules as R351.
 * Player/heading markers are independent of the world cache so that they
 * move with the interpolated camera rather than lagging a sampled tile. */
static inline int r352_world(const uint8_t *ram,const uint8_t *pose,const uint8_t *rom,size_t len,
        const ZTNativeMenuVDP *v,unsigned phase,uint32_t *out,ZTR352Markers *markers){
    if(!ram||!pose||!rom||!out||!markers||len<0xeb5au||!zt_r346_map_sample_safe(v))return 0;
    unsigned px=pose[0x0dec],py=pose[0x0dee],ptr=r343_long(ram,0x1024u);
    if(px>31u||py>31u||ptr<0xff0000u||ptr>0xfffc00u)return 0;
    /* R353: use absolute ROM-backed map coordinates. A stale native
     * 10x10 plane must not shift the world or reject a valid sample. */
    unsigned base=ptr&65535u;
    uint8_t ready[256]={0};uint32_t decoded[256][64],palette[64];r350_palette(v,palette);
    for(unsigned y=0;y<32;y++)for(unsigned x=0;x<32;x++){
        unsigned tile=r342_tile(ram,rom,base,x,y);
        unsigned key=tile-0xe347u;
        if(!ready[key]){r350_tile_decode(v,tile,palette,decoded[key]);ready[key]=1;}
        for(unsigned j=0;j<8;j++)memcpy(out+(y*8u+j)*ZT_R352_SIDE+x*8u,decoded[key]+j*8u,8u*sizeof(uint32_t));
    }
    /* Sentinel native origin lies beyond the map, so the same filters and
     * sprite priority now cover every cell, without duplicating markers. */
    r347_extended_markers(ram,rom,len,v,base,32u,32u,0,0,32u,out);
    uint16_t group[4][3];int n=zt_r210_map_marker(pose,rom,len,phase,group);
    if(n!=1&&n!=4)return 0;
    markers->count=(unsigned)n;
    for(unsigned i=0;i<markers->count;i++){
        ZTR352Marker *m=&markers->marker[i];unsigned tile=group[i][1];
        m->dx=((int)group[i][2]-(int)group[0][2]-2)*32;
        m->dy=((int)group[i][0]-(int)group[0][0]-2)*32;
        for(unsigned j=0;j<8;j++)for(unsigned k=0;k<8;k++){
            unsigned b=v->vram[(tile&0x7ffu)*32u+j*4u+k/2u],index=(k&1u)?b&15u:b>>4;
            m->texels[j*8u+k]=index?palette[((tile>>9)&48u)+index]:0;
        }
    }
    return 1;
}
/* Fractional crop. Nearest texels on enlargement, exact area weights on
 * minification. Units are source 8.8 world coordinates times dst size. */
static inline ZTR347MapSpan r352_span(unsigned p,unsigned dst,unsigned cells,unsigned origin){
    unsigned extent=cells*256u,unit=dst*32u,lo=origin*dst+p*extent,hi=lo+extent;
    if(extent<=unit){unsigned i=(lo+extent/2u)/unit;return (ZTR347MapSpan){i,i,0,1,1};}
    return (ZTR347MapSpan){lo/unit,(hi-1u)/unit,lo,hi,unit};
}
static inline uint32_t r352_pixel(const uint32_t *src,ZTR347MapSpan a,ZTR347MapSpan b){
    if(a.first==a.last&&b.first==b.last)return src[b.first*ZT_R352_SIDE+a.first];
    uint64_t r=0,g=0,bl=0,total=(uint64_t)(a.hi-a.lo)*(b.hi-b.lo);
    for(unsigned j=b.first;j<=b.last;j++)for(unsigned i=a.first;i<=a.last;i++){
        uint64_t weight=(uint64_t)r347_weight(a,i)*r347_weight(b,j);unsigned c=src[j*ZT_R352_SIDE+i];
        r+=((c>>16)&255u)*weight;g+=((c>>8)&255u)*weight;bl+=(c&255u)*weight;
    }
    return 0xff000000u|(uint32_t)((r+total/2u)/total)<<16|(uint32_t)((g+total/2u)/total)<<8|(uint32_t)((bl+total/2u)/total);
}
/* Overlay the player glyph independently at the same fractional position as
 * the camera. Transparent index zero never erases the map. */
static inline uint32_t r352_marker_pixel(const ZTR352Markers *m,int x,int y,uint32_t color){
    for(unsigned i=0;i<m->count&&i<ZT_R352_MARKER_CAPACITY;i++){
        int a=x-m->marker[i].dx,b=y-m->marker[i].dy;
        if(a>=0&&a<256&&b>=0&&b<256){uint32_t c=m->marker[i].texels[(unsigned)(b/32)*8u+(unsigned)(a/32)];if(c)return c;}
    }
    return color;
}
/* Snap only the camera in blocky mode, not the player glyph. */
static inline unsigned r353_origin(unsigned pos,unsigned cells,int smooth){
    if(smooth)return r352_origin(pos,cells);
    unsigned native=r342_clamp((int)(pos/256u)-5,22u);
    return r342_clamp((int)native-(int)((cells-10u)/2u),32u-cells)*256u;
}
/* At minified scales, retain coverage of opaque glyph texels even when
 * a destination pixel center falls between them. Preserve SAT priority. */
static inline uint32_t r353_marker_pixel(const ZTR352Markers *m,int x,int y,
        int left,int right,int top,int bottom,uint32_t color){
    for(unsigned i=0;i<m->count&&i<ZT_R352_MARKER_CAPACITY;i++){
        const ZTR352Marker *g=&m->marker[i];
        int a=x-g->dx,b=y-g->dy;
        if(a>=0&&a<256&&b>=0&&b<256){uint32_t c=g->texels[(unsigned)(b/32)*8u+(unsigned)(a/32)];if(c)return c;}
        int l=left-g->dx,r=right-g->dx,t=top-g->dy,bt=bottom-g->dy;
        if(r<=0||bt<=0||l>=256||t>=256)continue;
        if(l<0)l=0;
        if(t<0)t=0;
        if(r>256)r=256;
        if(bt>256)bt=256;
        unsigned best=0;uint32_t picked=0;
        for(int j=t/32;j<=(bt-1)/32;j++)for(int k=l/32;k<=(r-1)/32;k++){
            uint32_t c=g->texels[j*8+k];
            unsigned area=(unsigned)((r<(k+1)*32?r:(k+1)*32)-(l>k*32?l:k*32))*
                          (unsigned)((bt<(j+1)*32?bt:(j+1)*32)-(t>j*32?t:j*32));
            if(c&&area>best){best=area;picked=c;}
        }
        if(picked)return picked;
    }
    return color;
}
static inline int r353_rows(const uint32_t *src,const ZTR352Markers *m,ZTR352Point pos,unsigned cells,
        unsigned w,unsigned h,int smooth,ZTR348MapRow emit,void *ctx){
    if(!src||!m||!emit||cells<10u||cells>32u||!w||w>ZT_R348_MAP_WIDTH||!h||h>8192u||pos.x>=8192u||pos.y>=8192u)return 0;
    unsigned ox=r353_origin(pos.x,cells,smooth),oy=r353_origin(pos.y,cells,smooth),extent=cells*256u;
    int minified=w<cells*8u||h<cells*8u;
    ZTR347MapSpan spans[ZT_R348_MAP_WIDTH];int relative[ZT_R348_MAP_WIDTH],left[ZT_R348_MAP_WIDTH],right[ZT_R348_MAP_WIDTH];uint32_t row[ZT_R348_MAP_WIDTH];
    for(unsigned x=0;x<w;x++){
        spans[x]=r352_span(x,w,cells,ox);relative[x]=(int)(ox+((2u*x+1u)*extent)/(2u*w))-(int)pos.x;
        left[x]=(int)(ox+x*extent/w)-(int)pos.x;
        right[x]=(int)(ox+((x+1u)*extent+w-1u)/w)-(int)pos.x;
    }
    for(unsigned y=0;y<h;y++){
        ZTR347MapSpan b=r352_span(y,h,cells,oy);int ry=(int)(oy+((2u*y+1u)*extent)/(2u*h))-(int)pos.y;
        int top=(int)(oy+y*extent/h)-(int)pos.y,bottom=(int)(oy+((y+1u)*extent+h-1u)/h)-(int)pos.y;
        for(unsigned x=0;x<w;x++){
            uint32_t c=r352_pixel(src,spans[x],b);
            row[x]=minified?r353_marker_pixel(m,relative[x],ry,left[x],right[x],top,bottom,c):r352_marker_pixel(m,relative[x],ry,c);
        }
        emit(ctx,y,row,w);
    }
    return 1;
}
static inline int r352_rows(const uint32_t *src,const ZTR352Markers *m,ZTR352Point pos,unsigned cells,
        unsigned w,unsigned h,ZTR348MapRow emit,void *ctx){
    return r353_rows(src,m,pos,cells,w,h,1,emit,ctx);
}
#endif
