/* No ROM: check the original instruction-derived $D6C8..$D71B dispatcher
 * and $4766..$48A6 vertical copy against independent scalar invariants.
 * This is NOT a retail-ROM differential comparison. */
#include "native_raster_r59_dispatch.h"
#include "native_raster_r59_copy.h"
#include <stdint.h>
#include <stdio.h>
#include <string.h>

static uint32_t seed = UINT32_C(0x1320d6c8);
static unsigned long long upper_cases, lower_cases, copy_cases;
static unsigned lower_skips, lower_draws, lower_clamps;
static uint32_t rng(void) {
    seed = seed * UINT32_C(1664525) + UINT32_C(1013904223);
    return seed;
}
static int32_t sx16(uint16_t v) {return v < 32768u ? (int32_t)v : (int32_t)v - 65536;}
static int32_t floor_half(int32_t v) {return v < 0 ? (v - 1)/2 : v/2;}
static uint32_t replace_low(uint32_t v, uint16_t lo) {return (v & UINT32_C(0xffff0000)) | lo;}
static int check_upper(const ZTR59UpperDispatchInput *in) {
    ZTR59RasterDispatchOutput out = {0};
    unsigned rows = (uint16_t)in->d4;
    uint32_t offset = (80u - rows) * 4u;
    if (zt_r59_prepare_upper_dispatch_native(in, &out) != 0 ||
        out.d4 != replace_low(in->d4, (uint16_t)offset) ||
        out.a0 != in->a0 || out.a5 != in->a5 ||
        out.sp != in->sp - 8u ||
        out.a3 != UINT32_C(0x4766) + offset ||
        out.table_entry_address != UINT32_C(0x4622) + offset ||
        out.next_pc != UINT32_C(0xD6DE) ||
        out.copied_rows != rows || out.skipped_rows != 80u-rows) {
        fprintf(stderr,"R132 upper plan mismatch at %llu (rows=%u)\n",upper_cases,rows);
        return 0;
    }
    upper_cases++;
    return 1;
}
static int check_lower(const ZTR59LowerDispatchInput *in) {
    ZTR59RasterDispatchOutput out = {0};
    int32_t height = floor_half(sx16((uint16_t)(80u - (uint16_t)in->d0)));
    uint32_t offset, expected_a0, expected_a5, expected_a3, expected_sp, expected_d4;
    uint32_t expected_pc, expected_entry;
    uint16_t rows=0, skipped=0;
    height = sx16((uint16_t)((uint16_t)height - (uint16_t)in->d3));
    expected_d4=replace_low(in->d4,(uint16_t)height);
    expected_a0=in->a0;expected_a5=in->a5;
    expected_a3=in->a3;expected_sp=in->sp;
    expected_entry=0;
    expected_pc=UINT32_C(0xD71C);
    if(height>0){
        if(height>80){height=80;lower_clamps++;}
        rows=(uint16_t)height;
        skipped=(uint16_t)(80u-rows);
        offset=(uint32_t)skipped*4u;
        expected_d4=replace_low(in->d4,(uint16_t)offset);
        expected_a0+=offset;expected_a5+=(uint32_t)skipped;
        expected_a3=UINT32_C(0x4766)+offset;
        expected_entry=UINT32_C(0x4622)+offset;
        expected_sp-=8u;
        expected_pc=UINT32_C(0xD716);
        lower_draws++;
    } else lower_skips++;
    if(zt_r59_prepare_lower_dispatch_native(in,&out)!=0||
       out.d4!=expected_d4||out.a0!=expected_a0||out.a5!=expected_a5||
       out.a3!=expected_a3||out.sp!=expected_sp||
       out.table_entry_address!=expected_entry||out.next_pc!=expected_pc||
       out.copied_rows!=rows||out.skipped_rows!=skipped){
        fprintf(stderr,"R132 lower plan mismatch at %llu d0=%08X d3=%08X d4=%08X h=%d PC=%06X/%06X D4=%08X/%08X\n",
            lower_cases,in->d0,in->d3,in->d4,height,out.next_pc,expected_pc,out.d4,expected_d4);
        return 0;
    }
    lower_cases++;
    return 1;
}
static int check_copy(unsigned rows, int overlapping) {
    uint8_t native_buf[512], reference[512];
    uint8_t *native_dst, *ref_dst;
    const uint8_t *native_src, *ref_src;
    size_t dst_len, src_len;
    int rc;
    unsigned i;
    for (i=0;i<sizeof(native_buf);i++)native_buf[i]=(uint8_t)rng();
    memcpy(reference,native_buf,sizeof(reference));
    if(overlapping){
        native_dst=native_buf+80u;native_src=native_buf+82u;
        ref_dst=reference+80u;ref_src=reference+82u;
        dst_len=sizeof(native_buf)-80u;src_len=sizeof(native_buf)-82u;
    }else{
        native_dst=native_buf;native_src=native_buf+360u;
        ref_dst=reference;ref_src=reference+360u;
        dst_len=360u;src_len=sizeof(native_buf)-360u;
    }
    /* The original unrolled instructions are a strictly forward copy, and
     * overlapping source/destination must not be handled as memcpy/memmove. */
    for(i=0;i<rows;i++)ref_dst[4u*i]=ref_src[i];
    rc=zt_r59_vertical_copy_native(native_dst,dst_len,native_src,src_len,rows);
    if(rc!=0||memcmp(reference,native_buf,sizeof(reference))!=0){
        fprintf(stderr,"R132 copy mismatch at %llu rows=%u alias=%d rc=%d\n",copy_cases,rows,overlapping,rc);
        return 0;
    }
    /* Invalid destination/source lengths cannot leave partial writes. */
    if(rows>0u) {
        if(zt_r59_vertical_copy_native(native_dst,4u*(rows-1u),native_src,src_len,rows)!=-1 ||
           zt_r59_vertical_copy_native(native_dst,dst_len,native_src,rows-1u,rows)!=-1){
            fputs("R132 copy accepted truncated buffer\n",stderr);return 0;
        }
        /* Failed calls must not have changed the successful copy's result. */
        if(memcmp(reference,native_buf,sizeof(reference))!=0)return 0;
    }
    copy_cases++;
    return 1;
}
int main(void) {
    static const uint16_t edges[]={0,1,2,39,40,41,79,80,81,100,127,255,32767,32768,65534,65535};
    ZTR59UpperDispatchInput u={0};
    ZTR59LowerDispatchInput l={0};
    ZTR59RasterDispatchOutput o={0},sentinel={UINT32_C(0x11223344),0,0,0,0,0,0,0,0};
    uint8_t arr[320]={0};
    o=sentinel;
    if(zt_r59_prepare_upper_dispatch_native(NULL,&o)!=-1 || memcmp(&o,&sentinel,sizeof(o)) ||
       zt_r59_prepare_upper_dispatch_native(&u,NULL)!=-1 ||
       zt_r59_prepare_lower_dispatch_native(NULL,&o)!=-1 || memcmp(&o,&sentinel,sizeof(o)) ||
       zt_r59_prepare_lower_dispatch_native(&l,NULL)!=-1 ||
       zt_r59_vertical_copy_native(NULL,0,NULL,0,0)!=0 ||
       zt_r59_vertical_copy_native(arr,sizeof(arr),arr,sizeof(arr),81u)!=-2)return 1;
    for (unsigned h=0;h<=80u;h++) {
        for(unsigned j=0;j<100u;j++){
            if(!check_copy(h,(int)(j&1u)))return 2;
        }
        if(h>0){
            u.d4=(rng()&UINT32_C(0xffff0000)) | h;
            u.a0=rng();u.a5=rng();u.a3=rng();u.sp=rng();
            if(!check_upper(&u))return 3;
            /* Force every valid lower span height, including 80. */
            l.d0=80u;l.d3=(uint32_t)(uint16_t)(0u-h);
            l.d4=rng();l.a0=rng();l.a5=rng();l.a3=rng();l.sp=rng();
            if(!check_lower(&l))return 4;
        }
    }
    for(unsigned i=0;i<sizeof(edges)/sizeof(edges[0]);i++) {
        for(unsigned j=0;j<sizeof(edges)/sizeof(edges[0]);j++) {
            for(unsigned k=0;k<sizeof(edges)/sizeof(edges[0]);k++) {
                l.d0=(rng()&UINT32_C(0xffff0000))|edges[i];
                l.d3=(rng()&UINT32_C(0xffff0000))|edges[j];
                l.d4=(rng()&UINT32_C(0xffff0000))|edges[k];
                l.a0=rng();l.a5=rng();l.a3=rng();l.sp=rng();
                if(!check_lower(&l))return 5;
            }
        }
    }
    for(unsigned i=0;i<65536u;i++){
        unsigned h=1u+rng()%80u;
        u.d4=(rng()&UINT32_C(0xffff0000))|h;
        u.a0=rng();u.a5=rng();u.a3=rng();u.sp=rng();
        if(!check_upper(&u))return 6;
        l.d0=rng();l.d3=rng();l.d4=rng();
        l.a0=rng();l.a5=rng();l.a3=rng();l.sp=rng();
        if(!check_lower(&l))return 7;
    }
    o=sentinel;
    u.d4=0u;
    if(zt_r59_prepare_upper_dispatch_native(&u,&o)!=-2 || memcmp(&o,&sentinel,sizeof(o)))return 8;
    u.d4=81u;
    if(zt_r59_prepare_upper_dispatch_native(&u,&o)!=-2 || memcmp(&o,&sentinel,sizeof(o)))return 9;
    if(!lower_draws||!lower_skips||!lower_clamps)return 10;
    printf("PASS R132 upper dispatch: %llu native properties\n",upper_cases);
    printf("PASS R132 lower dispatch: %llu native properties (draw=%u skip=%u clamp=%u)\n",
         lower_cases,lower_draws,lower_skips,lower_clamps);
    printf("PASS R132 byte-raster: %llu native buffer/copy properties\n",copy_cases);
    return 0;
}
