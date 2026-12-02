#include "native_destripe_r265.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
static const uint32_t A=0xff604020u,B=0xffa08060u,M=0xff806040u;
static void fill(uint32_t *p,unsigned stride,unsigned w,unsigned h,const unsigned widths[5],unsigned start,unsigned first,unsigned last){
    for(unsigned y=0;y<h;y++){
        for(unsigned x=0;x<stride;x++)p[y*stride+x]=x<w?0xff404040u:0x12345678u;
        if(y>=first&&y<last){unsigned x=start;for(unsigned j=0;j<5;j++)for(unsigned n=0;n<widths[j];n++)p[y*stride+x++]=(j&1u)?B:A;}
    }
}
int main(void){
    enum { W=1024, S=1033, H=6 };uint32_t *p=malloc((size_t)S*H*sizeof *p);assert(p);
    const unsigned unequal[]={6,4,6,4,6};
    fill(p,S,W,H,unequal,100,0,H);
    assert(zt_r265_destripe_rows(p,S,W,H)>0);
    for(unsigned y=0;y<H;y++){
        for(unsigned x=110;x<116;x++)assert(p[y*S+x]==M);
        for(unsigned x=W;x<S;x++)assert(p[y*S+x]==0x12345678u);
        assert(p[y*S+99]==0xff404040u&&p[y*S+126]==0xff404040u);
    }
    /* Exact same RGB sequence on just one row must not enable the new run pass. */
    fill(p,S,W,H,unequal,100,2,3);
    zt_r265_destripe_rows(p,S,W,H);
    unsigned remaining=0;for(unsigned x=110;x<116;x++)remaining+=p[2*S+x]!=M;
    assert(remaining>0);
    /* Uniform RGB with variable alpha and row padding must be untouched. */
    for(unsigned y=0;y<H;y++)for(unsigned x=0;x<S;x++)p[y*S+x]=x<W?((x&255u)<<24)|0x604020u:0x12345678u;
    assert(zt_r265_destripe_rows(p,S,W,H)==0);
    for(unsigned y=0;y<H;y++)for(unsigned x=0;x<S;x++)assert(p[y*S+x]==(x<W?((x&255u)<<24)|0x604020u:0x12345678u));
    /* Very long runs are not stripe candidates, even if alternating. */
    const unsigned wide[]={40,40,40,40,40};fill(p,S,W,H,wide,100,0,H);
    assert(zt_r265_destripe_rows(p,S,W,H)==0);
    /* The 4096-wide worst case has 4096 runs plus the end sentinel. */
    uint32_t *q=malloc(4096u*2u*sizeof *q);assert(q);
    for(unsigned i=0;i<8192u;i++)q[i]=i&1u?A:B;
    assert(zt_r265_destripe_rows(q,4096,4096,2)>0);
    for(unsigned y=0;y<2;y++)for(unsigned x=2;x<4094;x++)assert(q[y*4096u+x]==M);
    free(q);free(p);puts("PASS R266 unequal-width alternating bands, isolated row rejection, uniform RGB/alpha and padding, wide edges and maximum run count");return 0;
}
