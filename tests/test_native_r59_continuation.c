/* ROM-independent tests of the manually reconstructed retail $D69A..$D6C7
 * column projection and $D71C..$D73D loop advance. Not ROM differential. */
#include "native_raster_r59_span.h"
#include "native_raster_r59_advance.h"
#include <stdint.h>
#include <stdio.h>
#include <string.h>

static uint32_t state=UINT32_C(0x131d6a9a);
static unsigned long long top_cases, advance_cases;
static unsigned depth_rejects, top_skips, top_draws, top_clamps, advances, finishes;
static uint32_t rng(void) {state=state*UINT32_C(1664525)+UINT32_C(1013904223);return state;}
static int32_t sx16(uint16_t w){return w<32768u?(int32_t)w:(int32_t)w-65536;}
static int32_t signed_floor(int64_t x,int64_t step){
    int64_t q=x/step,r=x%step;
    return (int32_t)(q-((r<0)?1:0));
}
static int check_top(const ZTR59TopSpanInput *in) {
    ZTR59TopSpanOutput out={0};
    uint32_t d0=(in->d2>>8) | ((in->d2 & UINT32_C(0x80000000))?UINT32_C(0xff000000):0);
    uint32_t d3=in->d3,d4=in->d4;
    uint32_t pc=UINT32_C(0xD71C);
    unsigned height=0,table=0;
    if(zt_r59_plan_top_span_native(in,&out)!=0)return 0;
    if((uint16_t)d0>=in->depth_word) {
        int32_t projected=signed_floor((int64_t)sx16((uint16_t)d0)*sx16(in->vertical_factor),64);
        uint16_t initial=(uint16_t)(80u-(uint16_t)d0);
        int32_t h=signed_floor(sx16(initial),2);
        d3=(uint32_t)projected;
        h=sx16((uint16_t)((uint16_t)h+(uint16_t)d3));
        if(h<=0) {pc=UINT32_C(0xD6E4);top_skips++;}
        else {
            if(h>80){h=80;top_clamps++;}
            height=(unsigned)h;table=4u*(80u-height);pc=UINT32_C(0xD6C8);top_draws++;
        }
        d4=(in->d4 & UINT32_C(0xffff0000)) | (uint16_t)h;
    } else depth_rejects++;
    if(out.d0!=d0||out.d3!=d3||out.d4!=d4||out.a4!=in->a4+2u||
       out.next_pc!=pc||out.top_height!=height||out.table_offset!=table) {
        fprintf(stderr,"R59 TOP mismatch case=%llu D2=%08x D0=%08x/%08x D3=%08x/%08x D4=%08x/%08x next=%06x/%06x H=%u/%u slot=%u/%u\n",
                top_cases,in->d2,out.d0,d0,out.d3,d3,out.d4,d4,out.next_pc,pc,
                out.top_height,height,out.table_offset,table);
        return 0;
    }
    top_cases++;return 1;
}
static int check_advance(const ZTR59AdvanceInput *in) {
    ZTR59AdvanceOutput out={0};
    uint16_t d0w=(uint16_t)(in->d0-1u),d5w=(uint16_t)(in->d5-1u);
    uint32_t a0=in->a0+1u,a5=in->a5+(uint32_t)sx16((uint16_t)in->d6);
    if(sx16(d0w)<0){d0w=3u;a0+=316u;}
    if(zt_r59_advance_column_native(in,&out)!=0)return 0;
    if(out.d0!=((in->d0&UINT32_C(0xffff0000))|d0w)||
       out.d5!=((in->d5&UINT32_C(0xffff0000))|d5w)||
       out.d2!=in->d2+in->d1||out.a0!=a0||out.a5!=a5||
       out.next_pc!=(d5w?UINT32_C(0xD68A):UINT32_C(0xD73E))) {
        fprintf(stderr,"R59 ADV mismatch case=%llu D0=%08x D5=%08x D2=%08x A0=%08x A5=%08x next=%06x\n",
                advance_cases,out.d0,out.d5,out.d2,out.a0,out.a5,out.next_pc);
        return 0;
    }
    if(d5w)advances++;else finishes++;
    advance_cases++;return 1;
}
int main(void) {
    static const uint16_t corners[]={0,1,2,40,63,79,80,81,100,127,255,32767,32768,65535};
    ZTR59TopSpanInput t={0}; ZTR59TopSpanOutput o={0};
    ZTR59AdvanceInput a={0}; ZTR59AdvanceOutput b={0};
    ZTR59TopSpanOutput sentinel={UINT32_C(0xABADCAFE),UINT32_C(0x33445566),0,0,0,0,0};
    ZTR59AdvanceOutput saved={UINT32_C(0x33445566),0,0,0,0,0};
    o=sentinel;b=saved;
    if(zt_r59_plan_top_span_native(NULL,&o)!=-1||memcmp(&o,&sentinel,sizeof(o))||
       zt_r59_plan_top_span_native(&t,NULL)!=-1||
       zt_r59_advance_column_native(NULL,&b)!=-1||memcmp(&b,&saved,sizeof(b))||
       zt_r59_advance_column_native(&a,NULL)!=-1)return 1;
    for(unsigned i=0;i<sizeof(corners)/sizeof(corners[0]);i++){
        for(unsigned j=0;j<sizeof(corners)/sizeof(corners[0]);j++){
            for(unsigned k=0;k<sizeof(corners)/sizeof(corners[0]);k++){
                t.d2=(uint32_t)corners[i]*256u;
                t.depth_word=corners[j];t.vertical_factor=corners[k];
                t.d3=rng();t.d4=rng();t.a4=rng();
                if(!check_top(&t))return 2;
                a.d0=(rng()&UINT32_C(0xffff0000)) | corners[i];
                a.d5=(rng()&UINT32_C(0xffff0000)) | corners[j];
                a.d6=(rng()&UINT32_C(0xffff0000)) | corners[k];
                a.d1=rng();a.d2=rng();a.a0=rng();a.a5=rng();
                if(!check_advance(&a))return 3;
            }
        }
    }
    for(unsigned n=0;n<65536u;n++){
        t.d2=(n%3u==0u)?rng():((uint32_t)(uint16_t)rng()<<8);
        t.depth_word=(n%7u==0u)?(uint16_t)rng():(uint16_t)(rng()%256u);
        t.vertical_factor=(n%5u==0u)?(uint16_t)rng():(uint16_t)(rng()%512u);
        t.d3=rng();t.d4=rng();t.a4=rng();
        if(!check_top(&t))return 4;
        a.d0=rng();a.d1=rng();a.d2=rng();a.d5=(n%5u==0u)?
            (rng()&UINT32_C(0xffff0000))|1u:rng();
        a.d6=rng();a.a0=rng();a.a5=rng();
        if(!check_advance(&a))return 5;
    }
    if(!depth_rejects||!top_skips||!top_draws||!top_clamps||!advances||!finishes)return 6;
    printf("PASS R59 native original D69A-D6C7: %llu properties (reject=%u skip=%u draw=%u cap=%u)\n",
           top_cases,depth_rejects,top_skips,top_draws,top_clamps);
    printf("PASS R59 native original D71C-D73D: %llu properties (next=%u RTS=%u)\n",
           advance_cases,advances,finishes);
    return 0;
}
