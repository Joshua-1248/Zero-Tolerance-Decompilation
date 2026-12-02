#include "native_window_scale_r159.h"
#include <stdint.h>
int zt_r159_viewport(unsigned w,unsigned h,ZTR159Viewport *out){
    uint64_t dw,dh;
    if(!out||!w||!h)return -1;
    /* Use 64-bit arithmetic to avoid overflow with window-manager sizes. */
    if((uint64_t)w*448u<=(uint64_t)h*640u){
        dw=w;dh=(uint64_t)w*448u/640u;
    }else{
        dh=h;dw=(uint64_t)h*640u/448u;
    }
    if(!dw)dw=1;
    if(!dh)dh=1;
    out->width=(unsigned)dw;out->height=(unsigned)dh;
    out->x=(w-out->width)/2u;
    out->y=(h-out->height)/2u;
    return 0;
}

#include <string.h>
#include <limits.h>
int zt_r216_scale_frame(const uint32_t *src, size_t src_stride,
                        uint32_t *dst, size_t dst_stride, unsigned w, unsigned h,
                        const ZTR159Viewport *vp){
    unsigned sx[8192];
    if(!src||!dst||!vp||src_stride<320u||dst_stride<w||!w||!h||w>8192u||h>8192u||
       !vp->width||!vp->height||vp->x>w||vp->y>h||vp->width>w-vp->x||vp->height>h-vp->y)return -1;
    for(unsigned x=0;x<vp->width;x++)sx[x]=(unsigned)((uint64_t)x*320u/vp->width);
    unsigned last=UINT_MAX;
    for(unsigned y=0;y<h;y++){
        uint32_t *to=dst+(size_t)y*dst_stride;
        if(y<vp->y||y>=vp->y+vp->height){memset(to,0,(size_t)w*4u);continue;}
        memset(to,0,(size_t)vp->x*4u);
        memset(to+vp->x+vp->width,0,(size_t)(w-vp->x-vp->width)*4u);
        unsigned sy=(unsigned)((uint64_t)(y-vp->y)*224u/vp->height);
        if(sy==last)memcpy(to+vp->x,to+vp->x-dst_stride,(size_t)vp->width*4u);
        else {const uint32_t *from=src+(size_t)sy*src_stride;
              for(unsigned x=0;x<vp->width;x++)to[vp->x+x]=from[sx[x]]&0xffffffu;}
        last=sy;
    }
    return 0;
}
int zt_r216_dirty_rect(const uint32_t *now,size_t ns,const uint32_t *old,size_t os,
                       unsigned w,unsigned h,ZTR159Viewport *rect){
    if(!now||!old||!rect||!w||!h||ns<w||os<w)return -1;
    unsigned xmin=w,xmax=0,ymin=h,ymax=0;
    for(unsigned y=0;y<h;y++){
        const uint32_t *a=now+(size_t)y*ns,*b=old+(size_t)y*os;
        if(!memcmp(a,b,(size_t)w*4u))continue;
        unsigned l=xmin,r=xmax;
        /* The whole row has changed somewhere. Most rows of a 3D update
         * share the same unchanged HUD/letterbox margins. Compare these
         * in bulk instead of walking thousands of unchanged pixels again.
         * Binary partition only a margin that actually extends the bounds. */
        if(xmin && memcmp(a,b,(size_t)xmin*4u)){
            unsigned lo=0,hi=xmin;
            while(hi-lo>16u){
                unsigned mid=lo+(hi-lo)/2u;
                if(memcmp(a+lo,b+lo,(size_t)(mid-lo)*4u))hi=mid;
                else lo=mid;
            }
            l=lo;while(l<hi&&a[l]==b[l])l++;
        }
        if(xmax<w && memcmp(a+xmax,b+xmax,(size_t)(w-xmax)*4u)){
            unsigned lo=xmax,hi=w;
            while(hi-lo>16u){
                unsigned mid=lo+(hi-lo)/2u;
                if(memcmp(a+mid,b+mid,(size_t)(hi-mid)*4u))lo=mid;
                else hi=mid;
            }
            r=hi;while(r>lo&&a[r-1u]==b[r-1u])r--;
        }
        if(l<xmin)xmin=l;
        if(r>xmax)xmax=r;
        if(y<ymin)ymin=y;
        ymax=y+1u;
    }
    if(ymin==h){*rect=(ZTR159Viewport){0,0,0,0};return 0;}
    *rect=(ZTR159Viewport){xmin,ymin,xmax-xmin,ymax-ymin};return 1;
}
