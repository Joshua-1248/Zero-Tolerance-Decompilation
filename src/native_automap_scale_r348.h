#ifndef ZT_NATIVE_AUTOMAP_SCALE_R348_H
#define ZT_NATIVE_AUTOMAP_SCALE_R348_H
#include "native_automap_zoom_r347.h"
/* 8192-wide maximum X11 viewport; automap occupies one quarter. */
#define ZT_R348_MAP_WIDTH 2048u
typedef void (*ZTR348MapRow)(void *,unsigned,const uint32_t *,unsigned);
/* Same integer weights and single final rounding as R347. */
static inline uint32_t r348_sample(const uint32_t *src,unsigned side,ZTR347MapSpan a,ZTR347MapSpan b){
    if(a.first==a.last&&b.first==b.last)return src[b.first*side+a.first];
    unsigned r=0,g=0,bl=0,total=(a.hi-a.lo)*(b.hi-b.lo);
    for(unsigned j=b.first;j<=b.last;j++)for(unsigned i=a.first;i<=a.last;i++){
        unsigned weight=r347_weight(a,i)*r347_weight(b,j),c=src[j*side+i];
        r+=((c>>16)&255u)*weight;g+=((c>>8)&255u)*weight;bl+=(c&255u)*weight;
    }
    return 0xff000000u|((r+total/2u)/total)<<16|((g+total/2u)/total)<<8|((bl+total/2u)/total);
}
/* Compute X spans once per output rectangle, and reuse identical source rows.
 * The caller consumes each row synchronously; no persistent display state. */
static inline int zt_r348_map_rows(const uint32_t *src,unsigned side,unsigned w,unsigned h,ZTR348MapRow emit,void *ctx){
    if(!src||!side||side>ZT_R347_MAP_MAX||!w||w>ZT_R348_MAP_WIDTH||!h||h>8192u||!emit)return 0;
    ZTR347MapSpan spans[ZT_R348_MAP_WIDTH];uint32_t row[ZT_R348_MAP_WIDTH];
    for(unsigned x=0;x<w;x++)spans[x]=r347_span(x,w,side);
    unsigned last=UINT32_MAX;
    for(unsigned y=0;y<h;y++){
        ZTR347MapSpan b=r347_span(y,h,side);
        if(b.first!=b.last||b.first!=last){
            if(w>=side&&b.first==b.last){
                const uint32_t *in=src+b.first*side;
                for(unsigned x=0;x<w;x++)row[x]=in[spans[x].first];
            }else for(unsigned x=0;x<w;x++)row[x]=r348_sample(src,side,spans[x],b);
        }
        last=b.first==b.last?b.first:UINT32_MAX;
        emit(ctx,y,row,w);
    }
    return 1;
}
#endif
