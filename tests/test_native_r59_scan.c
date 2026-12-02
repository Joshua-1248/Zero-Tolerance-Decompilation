/* Independent ROM-FREE reference against source-backed original R59 column
 * scan. Fixtures are synthetic RAM/ROM bytes, not retail cartridge data.
 * The reference models every framebuffer-byte address directly from X,row
 * rather than calling a native scan/column/dispatch implementation. */
#include "native_raster_r59_scan.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define OFFSET_RAM(a) ((size_t)((a)-ZT_R59_RAM_BASE))
#define OFF_LEFT OFFSET_RAM(UINT32_C(0xFF0E64))
#define OFF_RIGHT OFFSET_RAM(UINT32_C(0xFF0E68))
#define OFF_TOP_START OFFSET_RAM(UINT32_C(0xFF0E66))
#define OFF_TOP_END OFFSET_RAM(UINT32_C(0xFF0E6A))
#define OFF_MODE OFFSET_RAM(UINT32_C(0xFF119A))
#define OFF_FACTOR OFFSET_RAM(UINT32_C(0xFF0E1A))
#define OFF_FRAME OFFSET_RAM(ZT_R59_FRAME_BASE)
#define OFF_DEPTH OFFSET_RAM(ZT_R59_DEPTH_BASE)
#define OFF_BANK OFFSET_RAM(ZT_R59_SOURCE_RAM_BASE)
#define ROM_OFFSET ((size_t)ZT_R59_SOURCE_ROM_BASE)
#define ROM_LEN (ROM_OFFSET+80u)
static uint32_t random_state=UINT32_C(0x135F6135);
static unsigned long long cases;
static uint32_t rnd(void){random_state=random_state*UINT32_C(1664525)+UINT32_C(1013904223);return random_state;}
static void wr16(uint8_t *p,size_t a,uint16_t x){p[a]=(uint8_t)(x>>8);p[a+1]=(uint8_t)x;}
static int32_t sx16(uint16_t x){return x<32768u?(int32_t)x:(int32_t)x-65536;}
static int64_t sx32(uint32_t x){return x<UINT32_C(0x80000000)?(int64_t)x:(int64_t)x-INT64_C(4294967296);}
static int32_t asr(int64_t x,int32_t d){return (int32_t)(x<0?-((-x+(d-1))/d):x/d);}
static unsigned limit(int32_t v){return v<=0?0u:v>=80?80u:(unsigned)v;}
static unsigned long long pixels;
static unsigned long long upper_count,lower_count;
static unsigned long long cull_count;

static int simulate(uint8_t *expected,const uint8_t *rom,unsigned left,
                    unsigned right,int mode,uint16_t a,uint16_t b,uint16_t factor,
                    const ZTR59ScanInput *in,
                    ZTR59ScanOutput *expected_out){
    unsigned width=right-left+1u,upper_total=0,lower_total=0;
    int32_t numerator=(sx16(b)-sx16(a))*256;
    int32_t quotient=numerator/(int32_t)width;
    uint32_t d1=(quotient< -32768||quotient>32767)
        ? (uint32_t)sx16((uint16_t)(uint32_t)numerator) : (uint32_t)quotient;
    uint32_t d2=(uint32_t)(sx16(a)*256);
    uint32_t d3=in->d3, d4=in->d4, a3=in->a3;
    unsigned x;
    memset(expected_out,0,sizeof(*expected_out));
    for(x=left;x<=right;x++){
        /* Signed ASR.L #8, original unsigned depth word comparison. */
        int32_t height=asr(sx32(d2),256);
        unsigned top=0,bottom=0;
        int32_t base,row_top,row_bottom,delta;
        if((uint16_t)height>=
            (uint16_t)((uint16_t)expected[OFF_DEPTH+2u*x]<<8|
                       expected[OFF_DEPTH+2u*x+1u])){
            delta=asr((int64_t)sx16((uint16_t)height)*sx16(factor),64);
            base=asr(sx16((uint16_t)(80u-(uint16_t)height)),2);
            row_top=sx16((uint16_t)((uint16_t)base+(uint16_t)delta));
            row_bottom=sx16((uint16_t)((uint16_t)base-(uint16_t)delta));
            top=limit(row_top);
            bottom=limit(row_bottom);
            d3=(uint32_t)delta;
            if(top){
                uint32_t off=4u*(80u-top);
                a3=UINT32_C(0x4766)+off;
                d4=(d4&UINT32_C(0xffff0000))|off;
            }
            if(bottom){
                uint32_t off=4u*(80u-bottom);
                a3=UINT32_C(0x4766)+off;
                d4=(d4&UINT32_C(0xffff0000))|off;
            } else d4=(d4&UINT32_C(0xffff0000)) | (uint16_t)row_bottom;
        }else cull_count++;
        /* The original interleaved byte plane indexing is 80*(x&~3)
         * +(x&3)+4*y, not a synthetic 128x80 packed pixel view. */
        size_t col=OFF_FRAME+80u*(x&~3u)+(x&3u);
        size_t src_base=mode ? OFF_BANK+(x&1u ? 0u:80u) : ROM_OFFSET;
        for(unsigned y=0;y<top;y++){
            expected[col+4u*y]=mode ? expected[src_base+y] : rom[src_base+y];
            pixels++;
        }
        for(unsigned y=80u-bottom;y<80u;y++){
            expected[col+4u*y]=mode ? expected[src_base+y] : rom[src_base+y];
            pixels++;
        }
        upper_total+=top;lower_total+=bottom;
        d2+=d1;
    }
    expected_out->d2=d2;
    expected_out->d1=d1;
    expected_out->d0=(in->d0&UINT32_C(0xffff0000)) |
             (uint32_t)(3u-((right+1u)&3u));
    expected_out->d3=d3; expected_out->d4=d4;
    expected_out->a3=a3;
    expected_out->a0=ZT_R59_FRAME_BASE+80u*((right+1u)&~3u)+
             ((right+1u)&3u);
    expected_out->a5=mode ? ((right&1u) ?
             ZT_R59_SOURCE_RAM_BASE+80u : ZT_R59_SOURCE_RAM_BASE+160u) :
             ZT_R59_SOURCE_ROM_BASE;
    expected_out->columns=(uint16_t)width;
    expected_out->upper_copied=upper_total;
    expected_out->lower_copied=lower_total;
    expected_out->source_mode=(uint8_t)!!mode;
    expected_out->a4=ZT_R59_DEPTH_BASE+2u*(right+1u);
    expected_out->d5=in->d5&UINT32_C(0xffff0000);
    expected_out->next_pc=UINT32_C(0xD73E);
    upper_count+=upper_total;lower_count+=lower_total;
    return 0;
}
static int one(uint8_t *ram,uint8_t *ref,uint8_t *rom,unsigned left,
               unsigned right,unsigned mode,uint16_t top,uint16_t end,
               uint16_t factor,unsigned trial){
    ZTR59ScanInput in={0};
    ZTR59ScanOutput out,expected;
    uint32_t saved_d0=rnd(),saved_d5=rnd();
    for(unsigned i=0;i<ZT_R59_RAM_SIZE;i++)ram[i]=(uint8_t)rnd();
    for(unsigned i=0;i<ROM_LEN;i++)rom[i]=(uint8_t)rnd();
    wr16(ram,OFF_LEFT,(uint16_t)left);wr16(ram,OFF_RIGHT,(uint16_t)right);
    wr16(ram,OFF_TOP_START,top);wr16(ram,OFF_TOP_END,end);
    wr16(ram,OFF_FACTOR,factor);wr16(ram,OFF_MODE,(uint16_t)mode);
    for(unsigned i=0;i<128;i++){
        uint16_t depth=(i%9==0)?(uint16_t)(trial%191u):
                       (i%7==0)?32768u:(i%11==0)?0xFFFFu:0u;
        wr16(ram,OFF_DEPTH+2u*i,depth);
    }
    for(unsigned i=0;i<160;i++)ram[OFF_BANK+i]=(uint8_t)(i*3u+trial);
    memcpy(ref,ram,ZT_R59_RAM_SIZE);
    in.ram=ram;in.ram_length=ZT_R59_RAM_SIZE;
    in.rom=rom;in.rom_length=ROM_LEN;
    in.d0=saved_d0;in.d1=rnd();in.d2=rnd();in.d3=rnd();in.d4=rnd();
    in.d5=saved_d5;in.d6=rnd();in.a3=rnd();in.sp=rnd();
    simulate(ref,rom,left,right,(int)mode,top,end,factor,&in,&expected);
    memset(&out,0x4a,sizeof(out));
    if(zt_r59_scan_columns_native(&in,&out)||
       memcmp(ram,ref,ZT_R59_RAM_SIZE)||
       out.next_pc!=UINT32_C(0xD73E)||out.columns!=expected.columns||
       out.d0!=expected.d0||out.d1!=expected.d1||
       out.d2!=expected.d2||out.d3!=expected.d3||
       out.d4!=expected.d4||out.d5!=expected.d5||
       out.a0!=expected.a0||out.a3!=expected.a3||out.a5!=expected.a5||
       out.a4!=expected.a4||out.source_mode!=expected.source_mode||
       out.upper_copied!=expected.upper_copied||
       out.lower_copied!=expected.lower_copied||
       out.sp!=in.sp||out.d6!=(in.d6&UINT32_C(0xffff0000))+(mode?80u:0u)){
        fprintf(stderr,"R135 failed: case=%u x=%u..%u mode=%u top=%u/%u f=%u D2=%08X/%08X A4=%08X/%08X U/L=%u,%u/%u,%u\n",
            trial,left,right,mode,top,end,factor,out.d2,expected.d2,
            out.a4,expected.a4,out.upper_copied,out.lower_copied,
            expected.upper_copied,expected.lower_copied);
        return 0;
    }
    cases++;
    return 1;
}
static int errors(uint8_t *ram,uint8_t *rom){
    ZTR59ScanInput in={0};ZTR59ScanOutput out,before;
    uint8_t original[ZT_R59_RAM_SIZE];
    memset(ram,0xB4,ZT_R59_RAM_SIZE);
    in.ram=ram;in.ram_length=ZT_R59_RAM_SIZE;
    in.rom=rom;in.rom_length=ROM_LEN;in.d2=UINT32_C(0xDA5234B1);
    wr16(ram,OFF_LEFT,0u);wr16(ram,OFF_RIGHT,127u);
    wr16(ram,OFF_MODE,0u);
    memcpy(original,ram,sizeof(original));
    memset(&out,0xA3,sizeof(out));before=out;
    if(zt_r59_scan_columns_native(NULL,&out)!=-1||
       zt_r59_scan_columns_native(&in,NULL)!=-1||
       memcmp(&out,&before,sizeof(out)))return 0;
    in.ram_length--;
    if(zt_r59_scan_columns_native(&in,&out)!=-1||
       memcmp(&out,&before,sizeof(out)))return 0;
    in.ram_length++;
    in.rom_length=ROM_OFFSET+79u;
    if(zt_r59_scan_columns_native(&in,&out)!=-2||
       memcmp(ram,original,sizeof(original))||
       memcmp(&out,&before,sizeof(out)))return 0;
    in.rom_length=ROM_LEN;
    wr16(ram,OFF_RIGHT,128u);
    if(zt_r59_scan_columns_native(&in,&out)!=-2||
       memcmp(&out,&before,sizeof(out)))return 0;
    wr16(ram,OFF_RIGHT,127u);
    /* A clipped empty interval returns at original early RTS, no writes. */
    wr16(ram,OFF_LEFT,40u);wr16(ram,OFF_RIGHT,39u);
    memcpy(original,ram,sizeof(original));
    if(zt_r59_scan_columns_native(&in,&out)||out.next_pc!=0xD5D6u||
       out.columns||out.d2!=in.d2||
       memcmp(ram,original,sizeof(original)))return 0;
    in.rom=NULL;in.rom_length=0; /* Early original RTS needs no ROM data. */
    if(zt_r59_scan_columns_native(&in,&out)||out.next_pc!=0xD5D6u||
       out.columns||out.d2!=in.d2||
       memcmp(ram,original,sizeof(original)))return 0;
    /* All source RAM columns work WITHOUT a ROM (RAM bank mode). */
    wr16(ram,OFF_LEFT,0u);wr16(ram,OFF_RIGHT,1u);
    wr16(ram,OFF_MODE,1u);
    in.rom=NULL;in.rom_length=0;
    if(zt_r59_scan_columns_native(&in,&out)||out.columns!=2u)return 0;
    return 1;
}
int main(void){
    uint8_t *ram=malloc(ZT_R59_RAM_SIZE),*ref=malloc(ZT_R59_RAM_SIZE),*rom=malloc(ROM_LEN);
    static const uint16_t factors[]={0,1,8,32,64,128,0xFFF0u,0xFF80u,255};
    if(!ram||!ref||!rom)return 2;
    if(!errors(ram,rom)){fputs("R135 input/rollback failed\n",stderr);return 2;}
    for(unsigned trial=0;trial<8192u;trial++){
        unsigned left=trial%128u;
        unsigned width=1u+((trial/13u)%128u);
        unsigned right=left+width-1u;
        if(right>127u)right=127u;
        unsigned mode=(trial/5u)%2u;
        uint16_t a=(uint16_t)((trial*3u)%160u);
        uint16_t b=(uint16_t)((trial*7u)%160u);
        uint16_t factor=factors[(trial/17u)%(sizeof(factors)/sizeof(factors[0]))];
        if(!one(ram,ref,rom,left,right,mode,a,b,factor,trial))return 3;
    }
    printf("PASS R135 original-memory-map native raster scan: %llu cases, %llu bytes copied (upper=%llu lower=%llu culled=%llu)\n",
         cases,pixels,upper_count,lower_count,cull_count);
    puts("PASS input rejection / no-ROM RAM banks / empty spans / atomic rollback");
    free(ram);free(ref);free(rom);
    return 0;
}
