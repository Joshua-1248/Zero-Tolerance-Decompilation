#ifndef ZT_NATIVE_DEDITHER_R298_H
#define ZT_NATIVE_DEDITHER_R298_H
#include <stdint.h>
#include <stddef.h>
#include <string.h>
/* A 4x4 exact, two-color alternating patch is evidence of 50% ordered
 * dithering, not merely a local color difference. Do not convolve neighbors.
 * Bit 24 tags reconstructed RGB, including a possible black midpoint. */
static inline uint32_t zt_r298_midpoint(uint32_t a,uint32_t b){
    uint32_t out=0;
    for(unsigned shift=0;shift<24;shift+=8)
        out|=((((a>>shift)&255u)+((b>>shift)&255u)+1u)/2u)<<shift;
    return out;
}
/* R299: narrow and diagonally interrupted checkerboards on the VDP art
 * planes. A lone 2x2 is ambiguous; require another same-phase 2x2 sharing
 * at least one pixel. Together these prove a 2x3, 3x2, or diagonal patch.
 * Use immutable original colors/layers for evidence, never filtered pixels. */
static inline int zt_r299_checker2(const uint32_t *src,const uint16_t *layer,
                                  unsigned w,size_t i,uint16_t key,uint32_t a,uint32_t b){
    return layer[i]==key&&layer[i+1]==key&&layer[i+w]==key&&layer[i+w+1]==key&&
        (src[i]&0xffffffu)==a&&(src[i+1]&0xffffffu)==b&&
        (src[i+w]&0xffffffu)==b&&(src[i+w+1]&0xffffffu)==a;
}
static inline void zt_r299_narrow_checker(const uint32_t *src,const uint16_t *layer,
                                          unsigned w,unsigned h,uint32_t *map){
    for(unsigned y=0;y+1<h;y++)for(unsigned x=0;x+1<w;x++){
        size_t i=(size_t)y*w+x;uint16_t key=layer[i];
        /* Do not broaden screen-space detection on the software 3D raster. */
        if(key<0x200u)continue;
        uint32_t a=src[i]&0xffffffu,b=src[i+1]&0xffffffu;
        if(a==b||!zt_r299_checker2(src,layer,w,i,key,a,b))continue;
        int supported=0;
        for(int dy=-1;dy<=1&&!supported;dy++)for(int dx=-1;dx<=1;dx++){
            if(!dx&&!dy)continue;
            int nx=(int)x+dx,ny=(int)y+dy;
            if(nx<0||ny<0||nx+1>=(int)w||ny+1>=(int)h)continue;
            unsigned odd=(unsigned)(dx+dy)&1u;
            if(zt_r299_checker2(src,layer,w,(size_t)ny*w+(unsigned)nx,key,odd?b:a,odd?a:b)){
                supported=1;break;
            }
        }
        if(!supported)continue;
        uint32_t color=0x1000000u|zt_r298_midpoint(a,b);
        /* Never replace a previously verified midpoint with a different one. */
        if((map[i]&&map[i]!=color)||(map[i+1]&&map[i+1]!=color)||
           (map[i+w]&&map[i+w]!=color)||(map[i+w+1]&&map[i+w+1]!=color))continue;
        map[i]=map[i+1]=map[i+w]=map[i+w+1]=color;
    }
}
/* The original five gameplay ID cards all use orange paper, dark-brown
 * signature ink and gray watermark/shadow pixels. Preserve the authored
 * pen strokes and immediate gray edge samples; do not classify the ink
 * itself as an alternating color pair. Gate on the actual card region and
 * native palette, not the entire display or every dark-colored pixel. */
static inline size_t zt_r301_card_ink_guard(const uint32_t *src,uint16_t *layer){
    if(!src||!layer)return 0;
    unsigned paper=0;size_t guarded=0;
    for(unsigned y=196;y<218;y++)for(unsigned x=194;x<250;x++){
        size_t i=(size_t)y*320u+x;
        paper+=(layer[i]>=0x200u&&layer[i]<0x208u&&(src[i]&0xffffffu)==0xda6d24u);
    }
    if(paper<300u)return 0;
    for(unsigned y=196;y<218;y++)for(unsigned x=194;x<250;x++){
        size_t i=(size_t)y*320u+x;unsigned rgb=src[i]&0xffffffu;
        if(layer[i]<0x200u||layer[i]>=0x208u)continue;
        int ink=rgb==0x6d2400u;
        if(rgb==0x484848u){
            for(int dy=-1;dy<=1&&!ink;dy++)for(int dx=-1;dx<=1;dx++){
                size_t j=(size_t)((int)y+dy)*320u+(unsigned)((int)x+dx);
                if((src[j]&0xffffffu)==0x6d2400u){ink=1;break;}
            }
        }
        if(ink){layer[i]=0;guarded++;}
    }
    return guarded;
}
/* R474: preserve badge lettering and its one-pixel edge samples.
 * The actual card layout and palette gate this protection; its portrait
 * and watermark away from lettering remain eligible for reconstruction. */
static inline size_t zt_r474_card_text_guard(const uint32_t *src,uint16_t *layer){
    if(!src||!layer)return 0;
    unsigned paper=0;
    for(unsigned y=196;y<218;y++)for(unsigned x=194;x<250;x++){
        size_t i=(size_t)y*320u+x;
        paper+=(layer[i]>=0x200u&&layer[i]<0x208u&&(src[i]&0xffffffu)==0xda6d24u);
    }
    if(paper<300u)return 0;
    size_t guarded=zt_r301_card_ink_guard(src,layer);
    for(unsigned y=146;y<212;y++)for(unsigned x=244;x<319;x++){
        size_t i=(size_t)y*320u+x;
        if(layer[i]<0x200u||layer[i]>=0x208u)continue;
        int ink=0;
        for(int dy=-1;dy<=1&&!ink;dy++)for(int dx=-1;dx<=1;dx++){
            uint32_t rgb=src[(size_t)((int)y+dy)*320u+(unsigned)((int)x+dx)]&0xffffffu;
            if(rgb==0u||rgb==0xb6b6dau){ink=1;break;}
        }
        if(ink){layer[i]=0;guarded++;}
    }
    /* Fine header emblem and lettering are line art, not scenery. */
    for(unsigned y=128;y<145;y++)for(unsigned x=253;x<319;x++){
        size_t i=(size_t)y*320u+x;
        if(layer[i]>=0x200u&&layer[i]<0x208u){layer[i]=0;guarded++;}
    }
    return guarded;
}
static inline size_t zt_r298_dither_map(const uint32_t *src,const uint16_t *layer,
                                       unsigned w,unsigned h,uint32_t *map){
    if(!src||!layer||!map||!w||!h||w>320u||h>240u)return 0;
    memset(map,0,(size_t)w*h*sizeof *map);
    if(w<2||h<2)return 0;
    for(unsigned y=0;y+3<h;y++)for(unsigned x=0;x+3<w;x++){
        size_t i=(size_t)y*w+x;
        uint32_t a=src[i]&0xffffffu,b=src[i+1]&0xffffffu;
        uint16_t key=layer[i];
        if(a==b||!key||layer[i+1]!=key||layer[i+w]!=key||layer[i+w+1]!=key||
           (src[i+w]&0xffffffu)!=b||(src[i+w+1]&0xffffffu)!=a)continue;
        int good=1;
        for(unsigned dy=0;dy<4&&good;dy++)for(unsigned dx=0;dx<4;dx++){
            size_t k=i+(size_t)dy*w+dx;
            if(layer[k]!=key||(src[k]&0xffffffu)!=(((dy+dx)&1u)?b:a)){good=0;break;}
        }
        if(!good)continue;
        uint32_t color=0x1000000u|zt_r298_midpoint(a,b);
        for(unsigned dy=0;dy<4;dy++)for(unsigned dx=0;dx<4;dx++)map[i+(size_t)dy*w+dx]=color;
    }
    zt_r299_narrow_checker(src,layer,w,h,map);
    size_t count=0;for(size_t i=0;i<(size_t)w*h;i++)count+=map[i]!=0;
    return count;
}
/* Never alter a different color generated by a geometry/gradient pass.
 * The HD artwork is painted later, using the unchanged native reference. */
static inline uint32_t zt_r298_dither_sample(uint32_t pixel,uint32_t native,uint32_t mapped){
    return mapped&&((pixel^native)&0xffffffu)==0?mapped&0xffffffu:pixel;
}
/* R478: only visit scaled spans with a nonzero native correction.
 * Retain the per-destination-pixel color test, including alpha semantics. */
static inline unsigned zt_r478_dither_scaled(uint32_t *pixels,const uint32_t *raw,const uint32_t *mapped,unsigned fw,unsigned fh,unsigned vx,unsigned vy){
    if(!pixels||!raw||!mapped||!fw||!fh||vx>64u||vy>144u)return 0;
    unsigned xe[257],ye[81],n=0;
    unsigned x0=(unsigned)(((uint64_t)vx*fw+319u)/320u),y0=(unsigned)(((uint64_t)vy*fh+223u)/224u);
    for(unsigned x=0;x<=256u;x++)xe[x]=(unsigned)(((uint64_t)(vx+x)*fw+319u)/320u)-x0;
    for(unsigned y=0;y<=80u;y++)ye[y]=(unsigned)(((uint64_t)(vy+y)*fh+223u)/224u)-y0;
    unsigned w=xe[256];
    if(!w||!ye[80]||w>4096u||ye[80]>4096u)return 0;
    for(unsigned ny=0;ny<80u;ny++){
        if(ye[ny]==ye[ny+1u])continue;
        size_t src=(size_t)(vy+ny)*320u+vx;
        for(unsigned nx=0;nx<256u;nx++){
            uint32_t m=mapped[src+nx];
            if(!m||xe[nx]==xe[nx+1u])continue;
            uint32_t r=raw[src+nx];
            for(unsigned y=ye[ny];y<ye[ny+1u];y++)for(unsigned x=xe[nx];x<xe[nx+1u];x++){
                size_t at=(size_t)y*w+x;uint32_t old=pixels[at],v=zt_r298_dither_sample(old,r,m);
                n+=old!=v;pixels[at]=v;
            }
        }
    }
    return n;
}
#endif
