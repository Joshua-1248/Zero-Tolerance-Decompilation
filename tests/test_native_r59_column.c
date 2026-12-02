/* ROM-FREE native integration property tests, NOT Motorola 68000 differential.
 * Independent scalar projection and original forward-copy ordering, including
 * upper->lower overlap, full-width spans, reversed/shared source/dest buffers.
 */
#include "native_raster_r59_column.h"
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define DEST_BASE UINT32_C(0x00FF2000)
#define SOURCE_BASE UINT32_C(0x0000D000)
#define DATA_SIZE 1024u

static uint32_t random_state=UINT32_C(0x134D6BEE);
static unsigned long long cases;
static unsigned with_upper, with_lower, depth_culls, neither, alias_cases;
static uint32_t rnd(void) {
    random_state=random_state*UINT32_C(1664525)+UINT32_C(1013904223);
    return random_state;
}
static int32_t sx16(uint16_t v) {return v<32768u?(int32_t)v:(int32_t)v-65536;}
static int32_t signed_half(int32_t v) {return v<0 ? -((-v+1)/2) : v/2;}
static int32_t signed_div64(int32_t v) {return v<0 ? -((-v+63)/64) : v/64;}
static unsigned clamp_height(int32_t v) {return v<=0?0u:(v>80?80u:(unsigned)v);}
static uint32_t setword(uint32_t d, uint16_t w) {return (d&UINT32_C(0xffff0000))|w;}

typedef struct {
    unsigned upper, lower;
    uint32_t d0,d3,d4,a3, a4;
    int culled;
} RefPlan;

static RefPlan expected_plan(const ZTR59RasterColumnInput *in) {
    RefPlan p={0};
    int64_t signed_d2 = in->top.d2 & UINT32_C(0x80000000)
        ? (int64_t)in->top.d2-INT64_C(4294967296) : (int64_t)in->top.d2;
    int32_t proj=(int32_t)(signed_d2<0 ? -((-signed_d2+255)/256) : signed_d2/256);
    int32_t half, advance, top, bottom;
    p.d0=(uint32_t)proj;
    p.d3=in->top.d3;p.d4=in->top.d4;p.a3=in->a3;p.a4=in->top.a4+2u;
    if ((uint16_t)p.d0 < in->top.depth_word) {p.culled=1;return p;}
    advance = signed_div64(sx16((uint16_t)p.d0)*sx16(in->top.vertical_factor));
    p.d3=(uint32_t)advance;
    half = signed_half(sx16((uint16_t)(80u-(uint16_t)p.d0)));
    top=sx16((uint16_t)((uint16_t)half+(uint16_t)p.d3));
    bottom=sx16((uint16_t)((uint16_t)half-(uint16_t)p.d3));
    p.upper=clamp_height(top);
    p.lower=clamp_height(bottom);
    if(p.upper) {
        unsigned offset=(80u-p.upper)*4u;
        p.d4=setword(p.d4,(uint16_t)offset);
        p.a3=UINT32_C(0x4766)+offset;
    }
    if(p.lower) {
        unsigned offset=(80u-p.lower)*4u;
        p.d4=setword(p.d4,(uint16_t)offset);
        p.a3=UINT32_C(0x4766)+offset;
    } else p.d4=setword(p.d4,(uint16_t)bottom);
    return p;
}

static int run_case(unsigned i,int alias) {
    uint8_t actual_dest[DATA_SIZE], actual_source[DATA_SIZE];
    uint8_t ref_dest[DATA_SIZE],ref_source[DATA_SIZE];
    ZTR59RasterMemoryWindow dest, src;
    ZTR59RasterColumnInput in={0};
    ZTR59RasterColumnOutput out={0};
    RefPlan ref;
    unsigned dest_delta=8u+(rnd()%24u);
    unsigned src_delta=alias ? dest_delta+2u : 8u+(rnd()%24u);
    int32_t depths[]={0,1,2,16,32,40,64,70,80,100,127,150,-8,-40};
    uint16_t factors[]={0,1,2,4,8,16,32,64,128,192,256,0xfffeu,0xfff8u,0xffc0u,0xff80u};
    int32_t depth=depths[i%(sizeof(depths)/sizeof(depths[0]))];
    unsigned k;
    for(k=0;k<DATA_SIZE;k++){
        actual_dest[k]=(uint8_t)rnd();actual_source[k]=(uint8_t)rnd();
    }
    memcpy(ref_dest,actual_dest,sizeof(ref_dest));
    memcpy(ref_source,actual_source,sizeof(ref_source));
    in.top.d2=(uint32_t)((int64_t)depth*256);
    in.top.d3=rnd();in.top.d4=rnd();in.top.a4=rnd();
    in.top.vertical_factor=factors[(i/7u)%(sizeof(factors)/sizeof(factors[0]))];
    in.top.depth_word=(i%11u==0u) ? (uint16_t)(depth+1) : 0u;
    in.a0=DEST_BASE+dest_delta;
    in.a5=(alias ? DEST_BASE : SOURCE_BASE)+src_delta;
    in.a3=rnd();in.sp=rnd();
    dest.bytes=actual_dest;dest.length=sizeof(actual_dest);dest.base_address=DEST_BASE;
    src.bytes=alias ? actual_dest : actual_source;
    src.length=DATA_SIZE;src.base_address=alias ? DEST_BASE : SOURCE_BASE;
    ref=expected_plan(&in);
    if(ref.culled)depth_culls++;
    if(ref.upper)with_upper++;
    if(ref.lower)with_lower++;
    if(!ref.upper&&!ref.lower)neither++;
    if(alias)alias_cases++;
    if(ref.upper)for(k=0;k<ref.upper;k++){
        ref_dest[dest_delta+4u*k]=alias ? ref_dest[src_delta+k] : ref_source[src_delta+k];
    }
    if(ref.lower)for(k=0;k<ref.lower;k++){
        unsigned skip=80u-ref.lower;
        ref_dest[dest_delta+4u*(skip+k)]=alias ?
            ref_dest[src_delta+skip+k] : ref_source[src_delta+skip+k];
    }
    if(zt_r59_draw_column_native(&in,&dest,&src,&out) ||
       out.d0!=ref.d0 || out.d3!=ref.d3 || out.d4!=ref.d4 ||
       out.a3!=ref.a3 || out.a4!=ref.a4 || out.a0!=in.a0 ||
       out.a5!=in.a5 || out.sp!=in.sp ||
       out.next_pc!=UINT32_C(0xD71C) ||
       out.upper_rows!=ref.upper || out.lower_rows!=ref.lower ||
       memcmp(actual_dest,ref_dest,sizeof(ref_dest)) ||
       (!alias && memcmp(actual_source,ref_source,sizeof(ref_source)))) {
        fprintf(stderr,"R134 mismatch case=%u alias=%d depth=%d factor=%04X upper=%u/%u lower=%u/%u d4=%08X/%08X d3=%08X/%08X\n",
             i,alias,depth,in.top.vertical_factor,out.upper_rows,ref.upper,
             out.lower_rows,ref.lower,out.d4,ref.d4,out.d3,ref.d3);
        return 0;
    }
    cases++;
    return 1;
}

static int check_invalid_and_preflight(void) {
    ZTR59RasterColumnInput in={0};
    ZTR59RasterColumnOutput out,unchanged;
    ZTR59RasterMemoryWindow dest,src;
    uint8_t dest_data[512],src_data[128],dest_before[512],src_before[128];
    memset(dest_data,0xa5,sizeof(dest_data));memset(src_data,0x5a,sizeof(src_data));
    memcpy(dest_before,dest_data,sizeof(dest_data));memcpy(src_before,src_data,sizeof(src_data));
    dest.bytes=dest_data;dest.length=sizeof(dest_data);dest.base_address=DEST_BASE;
    src.bytes=src_data;src.length=sizeof(src_data);src.base_address=SOURCE_BASE;
    in.top.d2=40u*256u;in.top.depth_word=0u;
    in.top.vertical_factor=0u;in.a0=DEST_BASE;in.a5=SOURCE_BASE;
    in.top.d4=UINT32_C(0x8FEDCA00);in.sp=UINT32_C(0xFF7018);
    memset(&out,0x3c,sizeof(out));unchanged=out;
    if(zt_r59_draw_column_native(NULL,&dest,&src,&out)!=-1 ||
       zt_r59_draw_column_native(&in,&dest,&src,NULL)!=-1 ||
       memcmp(&out,&unchanged,sizeof(out)))return 0;
    /* upper writes would fit but lower's bottom-most row would not. */
    src.length=79u;
    if(zt_r59_draw_column_native(&in,&dest,&src,&out)!=-2 ||
       memcmp(&out,&unchanged,sizeof(out)) ||
       memcmp(dest_before,dest_data,sizeof(dest_data)) ||
       memcmp(src_before,src_data,sizeof(src_data)))return 0;
    src.length=sizeof(src_data);dest.length=316u;
    if(zt_r59_draw_column_native(&in,&dest,&src,&out)!=-2 ||
       memcmp(&out,&unchanged,sizeof(out)) ||
       memcmp(dest_before,dest_data,sizeof(dest_data)))return 0;
    dest.length=sizeof(dest_data);
    src.base_address=SOURCE_BASE+1u;
    if(zt_r59_draw_column_native(&in,&dest,&src,&out)!=-2 ||
       memcmp(&out,&unchanged,sizeof(out)) ||
       memcmp(dest_before,dest_data,sizeof(dest_data)))return 0;
    /* Depth-cull returns without reading or writing either memory window. */
    in.top.depth_word=41u;
    if(zt_r59_draw_column_native(&in,NULL,NULL,&out)!=0 ||
       out.upper_rows || out.lower_rows || out.next_pc!=UINT32_C(0xD71C))return 0;
    return 1;
}
int main(void) {
    unsigned i;
    if(!check_invalid_and_preflight()) {fputs("R134 invalid/preflight failed\n",stderr);return 1;}
    for(i=0;i<32768u;i++) {
        if(!run_case(i,0) || !run_case(i,1))return 2;
    }
    if(!with_upper||!with_lower||!depth_culls||!neither||!alias_cases)return 3;
    printf("PASS R134 68000 raster-column integrated source-backed native properties: %llu (upper=%u lower=%u culled=%u empty=%u aliased=%u)\n",
           cases,with_upper,with_lower,depth_culls,neither,alias_cases);
    puts("PASS R134 preflight: invalid argument/bounds rejected without mutation");
    return 0;
}
