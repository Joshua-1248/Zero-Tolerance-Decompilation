#ifndef ZT_R476_REFERENCE_STRIPE_H
#define ZT_R476_REFERENCE_STRIPE_H
#include <stdint.h>
#include <stddef.h>
#include <string.h>
/* Optional presentation-only horizontal de-dithering. Detect repetitive
 * A B A B A bands at native, paired-native and host-pixel pitches. Also
 * attenuate local color reversals that repeat vertically (irregular-width
 * stripes). Ordinary monotonic color edges are not candidates. All reads
 * use original rows; no feedback blur, no cross-viewport access. */
static inline unsigned r475_ref_zt_r265_rgb_distance(uint32_t a,uint32_t b){
    unsigned d=0;for(unsigned s=0;s<=16;s+=8){int v=(int)((a>>s)&255u)-(int)((b>>s)&255u);d+=(unsigned)(v<0?-v:v);}return d;
}
static inline uint32_t r475_ref_zt_r265_rgb_average(uint32_t a,uint32_t b){
    return (a&0xff000000u)|(((a&0xfefefeu)>>1)+((b&0xfefefeu)>>1)+(a&b&0x010101u));
}
static inline unsigned r475_ref_zt_r265_add_pitch(unsigned *pitch,unsigned count,unsigned p,unsigned w){
    if(!p||p*4u>=w)return count;
    for(unsigned j=0;j<count;j++)if(pitch[j]==p)return count;
    pitch[count]=p;return count+1u;
}
static inline int r475_ref_zt_r265_same_three(const uint32_t *r,unsigned x,unsigned p,uint32_t l,uint32_t a,uint32_t b){
    return r&&(r[x]&0xffffffu)==a&&(r[x-p]&0xffffffu)==l&&(r[x+p]&0xffffffu)==b;
}
/* R266: identify five vertically corroborated alternating color runs.
 * Actual scaled run widths may differ by a host pixel or more, so a
 * fixed sampling pitch can miss the middle of a stripe. Only the central
 * run is averaged; isolated transitions retain the existing filter. */
static inline int r475_ref_zt_r266_run_matches(const uint32_t *other,const uint32_t *row,
                                      const unsigned *edge,unsigned i){
    if(!other)return 0;
    for(unsigned j=i-2u;j<=i+2u;j++){
        unsigned a=edge[j],b=edge[j+1u]-1u,m=a+(b-a)/2u;
        uint32_t c=row[a]&0xffffffu;
        if((other[a]&0xffffffu)!=c||(other[m]&0xffffffu)!=c||
           (other[b]&0xffffffu)!=c)return 0;
    }
    return 1;
}
static inline int r475_ref_zt_r266_run_band(const uint32_t *row,const uint32_t *prev,
                                     const uint32_t *next,const unsigned *edge,
                                     unsigned i,unsigned nr,unsigned maxpitch,
                                     uint32_t *other){
    if(i<2u||i+2u>=nr)return 0;
    uint32_t a=row[edge[i]]&0xffffffu,b=row[edge[i-1u]]&0xffffffu;
    if(a==b||(row[edge[i-2u]]&0xffffffu)!=a||
       (row[edge[i+1u]]&0xffffffu)!=b||(row[edge[i+2u]]&0xffffffu)!=a)return 0;
    unsigned lo=maxpitch,hi=0;
    for(unsigned j=i-2u;j<=i+2u;j++){
        unsigned n=edge[j+1u]-edge[j];if(n>maxpitch)return 0;
        if(n<lo)lo=n;
        if(n>hi)hi=n;
    }
    if(hi>2u*lo+1u||r475_ref_zt_r265_rgb_distance(a,b)>255u)return 0;
    if(!r475_ref_zt_r266_run_matches(prev,row,edge,i)&&!r475_ref_zt_r266_run_matches(next,row,edge,i))return 0;
    *other=b;return 1;
}
/* Preserve VDP foreground/unknown pixels during RGB stripe filtering. */
static inline void r475_ref_zt_r473_vdp_filter_guard(const uint16_t *owner,unsigned fw,unsigned fh,unsigned vx,unsigned vy,uint8_t *mask){
    if(!owner||!mask||!fw||!fh||fw>8192u||fh>8192u||vx>64u||vy>144u)return;
    unsigned x0=(vx*fw+319u)/320u,x1=((vx+256u)*fw+319u)/320u;
    unsigned y0=(vy*fh+223u)/224u,y1=((vy+80u)*fh+223u)/224u;
    unsigned sx[8192];
    for(unsigned x=x0;x<x1;x++)sx[x-x0]=x*320u/fw;
    for(unsigned y=y0;y<y1;y++){
        const uint16_t *row=owner+(size_t)(y*224u/fh)*320u;
        uint8_t *dst=mask+(size_t)(y-y0)*(x1-x0);
        for(unsigned x=0;x<x1-x0;x++)if(row[sx[x]]==UINT16_MAX)dst[x]=1;
    }
}
static inline unsigned r475_ref_zt_r288_destripe_masked(uint32_t *rgb,unsigned stride,unsigned w,unsigned h,const uint8_t *mask){
    uint32_t rows[2][4096];unsigned edge[4097],pitch[9],adaptive[5],count=0,ac=0,changed=0,maxpitch=0;
    if(!rgb||w<5u||w>4096u||stride<w||!h)return 0;
    unsigned candidates[]={ (w+128u)/256u,w/256u,(w+255u)/256u,
        (2u*w+128u)/256u,2u*w/256u,(2u*w+255u)/256u,1u,(w+256u)/512u,(w+511u)/512u };
    unsigned adapt_candidates[]={ (w+128u)/256u,w/256u,(w+256u)/512u,1u,(2u*w+128u)/256u };
    for(unsigned k=0;k<sizeof candidates/sizeof *candidates;k++)count=r475_ref_zt_r265_add_pitch(pitch,count,candidates[k],w);
    for(unsigned k=0;k<sizeof adapt_candidates/sizeof *adapt_candidates;k++)ac=r475_ref_zt_r265_add_pitch(adaptive,ac,adapt_candidates[k],w);
    for(unsigned j=0;j<count;j++)if(pitch[j]>maxpitch)maxpitch=pitch[j];
    for(unsigned j=0;j<ac;j++)if(adaptive[j]>maxpitch)maxpitch=adaptive[j];
    for(unsigned y=0;y<h;y++){
        uint32_t *dst=rgb+(size_t)y*stride,*row=rows[y&1u];
        const uint32_t *prev=y?rows[(y-1u)&1u]:NULL,*next=y+1u<h?dst+stride:NULL;
        memcpy(row,dst,(size_t)w*sizeof *row);
        unsigned nr=1;edge[0]=0;
        for(unsigned x=1;x<w;x++)if((row[x]&0xffffffu)!=(row[x-1u]&0xffffffu))edge[nr++]=x;
        edge[nr]=w;
        for(unsigned i=0;i<nr;i++){
            unsigned begin=edge[i],end=edge[i+1u];uint32_t other=0;
            if(r475_ref_zt_r266_run_band(row,prev,next,edge,i,nr,maxpitch,&other)){
                for(unsigned x=begin;x<end;x++){
                    uint32_t result=r475_ref_zt_r265_rgb_average(row[x],other);
                    if(result!=row[x]&&(!mask||!mask[(size_t)y*w+x])){dst[x]=result;changed++;}
                }
                continue;
            }
            for(unsigned x=begin;x<end;x++){
            /* Every candidate requires at least one differing neighbor at
             * distance <= maxpitch. Skip provably uniform interiors. */
            if(x-begin>=maxpitch&&end-x>maxpitch){x=end-maxpitch-1u;continue;}
            if(mask&&mask[(size_t)y*w+x])continue;
            uint32_t a=row[x]&0xffffffu,result=row[x];
            for(unsigned j=0;j<count;j++){
                unsigned p=pitch[j];if(x<2u*p||x+2u*p>=w)continue;
                uint32_t b=row[x-p]&0xffffffu;
                if(a==b||(row[x+p]&0xffffffu)!=b||(row[x-2u*p]&0xffffffu)!=a||(row[x+2u*p]&0xffffffu)!=a)continue;
                if(r475_ref_zt_r265_rgb_distance(a,b)>255u)continue;
                result=r475_ref_zt_r265_rgb_average(row[x],b);break;
            }
            if(result==row[x]){
                unsigned best=0;
                for(unsigned j=0;j<ac;j++){
                    unsigned p=adaptive[j];if(x<p||x+p>=w)continue;
                    uint32_t l=row[x-p]&0xffffffu,r=row[x+p]&0xffffffu;
                    if(a==l||a==r)continue;
                    /* Irregular stripe must have nearly matching flanks and
                     * repeat the same three colors in an adjacent original
                     * row. Never infer a stripe from a single isolated dot. */
                    if(!r475_ref_zt_r265_same_three(prev,x,p,l,a,r)&&!r475_ref_zt_r265_same_three(next,x,p,l,a,r))continue;
                    unsigned lr=r475_ref_zt_r265_rgb_distance(l,r);if(lr>72u)continue;
                    unsigned al=r475_ref_zt_r265_rgb_distance(a,l),ar=r475_ref_zt_r265_rgb_distance(a,r);
                    unsigned m=al<ar?al:ar;
                    if(m<24u||al>300u||ar>300u||m<=2u*lr||m-2u*lr<=best)continue;
                    best=m-2u*lr;result=r475_ref_zt_r265_rgb_average(row[x],r475_ref_zt_r265_rgb_average(l,r));
                }
            }
            if(result!=row[x]&&(!mask||!mask[(size_t)y*w+x])){dst[x]=result;changed++;}
            }
        }
    }
    return changed;
}
static inline unsigned r475_ref_zt_r265_destripe_rows(uint32_t *rgb,unsigned stride,unsigned w,unsigned h){return r475_ref_zt_r288_destripe_masked(rgb,stride,w,h,NULL);}
#endif
