#include "native_window_scale_r159.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int main(void){
    const unsigned dims[][2]={{1,1},{320,224},{640,448},{913,639},{1648,880},{1920,1080},{2560,1440},{360,900},{901,350}};
    uint32_t *src=malloc(321u*224u*4u);assert(src);
    for(unsigned i=0;i<321u*224u;i++)src[i]=0xff000000u|((i*139u+i/11u)&0xffffffu);
    unsigned long long checked=0;
    for(unsigned d=0;d<sizeof(dims)/sizeof(*dims);d++){
        unsigned w=dims[d][0],h=dims[d][1];size_t stride=w+3u;
        uint32_t *out=malloc(stride*h*4u),*old=malloc(stride*h*4u);assert(out&&old);
        memset(out,0xa5,stride*h*4u);ZTR159Viewport vp,r;
        assert(!zt_r159_viewport(w,h,&vp));assert(!zt_r216_scale_frame(src,321,out,stride,w,h,&vp));
        for(unsigned y=0;y<h;y++)for(unsigned x=0;x<stride;x++){
            uint32_t expected=0;
            if(x>=w)expected=0xa5a5a5a5u;
            else if(x>=vp.x&&x<vp.x+vp.width&&y>=vp.y&&y<vp.y+vp.height){
                unsigned sx=(unsigned)((uint64_t)(x-vp.x)*640u/vp.width)/2u;
                unsigned sy=(unsigned)((uint64_t)(y-vp.y)*448u/vp.height)/2u;
                expected=src[sy*321u+sx]&0xffffffu;
            }
            assert(out[y*stride+x]==expected);checked++;
        }
        memcpy(old,out,stride*h*4u);assert(!zt_r216_dirty_rect(out,stride,old,stride,w,h,&r));
        unsigned l=w/4u,t=h/4u,rr=w-1u,b=h-1u;
        out[t*stride+l]^=1u;if(t!=b||l!=rr)out[b*stride+rr]^=1u;
        assert(zt_r216_dirty_rect(out,stride,old,stride,w,h,&r)==1);
        assert(r.x==l&&r.y==t&&r.width==rr-l+1u&&r.height==b-t+1u);
        free(out);free(old);
    }
    free(src);printf("PASS R216 direct scaling %llu words; dirty bounds, odd sizes, padded rows\n",checked);return 0;
}
