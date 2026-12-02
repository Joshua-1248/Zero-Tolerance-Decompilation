#include "native_raster_r59_scan.h"
#include "native_raster_r59_math.h"
#include "native_raster_r59_slope.h"
#include "native_raster_r59_column.h"
#include "native_raster_r59_advance.h"
#include <stdlib.h>
#include <string.h>

/* The retail game stores these words big-endian in the Genesis $FFxxxx RAM
 * block relative to A6=$FF8000. All offsets below originate in R91
 * raster_vertical_clip_r59_decoded.asm, not a guessed framebuffer layout. */
static uint16_t be16(const uint8_t *ram, size_t offset) {
    return (uint16_t)((uint16_t)ram[offset]<<8)|(uint16_t)ram[offset+1u];
}
static uint32_t fix_bank(uint32_t a5) {
    /* Original loop entry $D68A: SUBA.W #160,A5; compare against $FF6226;
     * add 160 back except at the upper end of its 2x80 RAM source banks. */
    return a5==UINT32_C(0x00FF62C6) ? UINT32_C(0x00FF6226) : a5;
}

int zt_r59_scan_columns_native(const ZTR59ScanInput *in,ZTR59ScanOutput *out) {
    uint8_t *scratch;
    uint16_t left,right,top_start,top_end,mode,factor;
    ZTR59ColumnInput ci={0};
    ZTR59ColumnOutput co;
    ZTR59SlopeInput si;
    ZTR59SlopeOutput so;
    ZTR59RasterMemoryWindow dest,src;
    ZTR59ScanOutput result={0};
    uint32_t a0,a5,a4,d0,d1,d2,d3,d4,d5,d6,a3;
    unsigned index;
    int rc;
    if(!in||!out||!in->ram||in->ram_length!=ZT_R59_RAM_SIZE)return -1;
    /* Original signed prefix has already enforced left/right in [0,127]. */
    left=be16(in->ram,UINT32_C(0x0E64));
    right=be16(in->ram,UINT32_C(0x0E68));
    top_start=be16(in->ram,UINT32_C(0x0E66));
    top_end=be16(in->ram,UINT32_C(0x0E6A));
    mode=be16(in->ram,UINT32_C(0x119A));
    factor=be16(in->ram,UINT32_C(0x0E1A));
    if(left>127u||right>127u)return -2;
    ci.left=left;ci.right=right;ci.mode=mode;
    ci.d0=in->d0;ci.d1=in->d1;ci.d5=in->d5;ci.d6=in->d6;
    if(zt_r59_prepare_column_native(&ci,&co))return -2;
    result.source_mode=(uint8_t)!!mode;
    result.d0=co.d0;result.d1=co.d1;result.d2=in->d2;
    result.d3=in->d3;result.d4=in->d4;result.d5=co.d5;
    result.d6=co.d6;result.a0=co.a0;result.a4=co.a4;
    result.a5=co.a5;result.a3=in->a3;result.sp=in->sp;
    if(co.short_column) {
        result.next_pc=UINT32_C(0xD5D6);
        *out=result;
        return 0;
    }
    /* Do not require source bytes for an early RTS at $D670: original code
     * never accesses its ROM source when there are zero columns to draw. */
    if(!mode&&(!in->rom||in->rom_length<
       (size_t)ZT_R59_SOURCE_ROM_BASE+80u))return -2;
    si.top_start=top_start;si.top_end=top_end;
    si.d5=co.d5;si.a5=co.a5;
    rc=zt_r59_prepare_slope_native(&si,&so);
    if(rc)return -2; /* Any DIVS overflow follows the recovered EXT.L. */
    d0=co.d0;d1=so.d1;d2=so.d2;d3=in->d3;d4=in->d4;
    d5=co.d5;d6=co.d6;a0=co.a0;a4=co.a4;a5=so.a5;a3=in->a3;
    /* An entire-column group is transactional against bad host memory.
     * The copy is RAM, not a synthetic frame, and the successful result is
     * written back only after the original byte-raster steps all succeed. */
    scratch=(uint8_t *)malloc(ZT_R59_RAM_SIZE);
    if(!scratch)return -1;
    memcpy(scratch,in->ram,ZT_R59_RAM_SIZE);
    dest.bytes=scratch;dest.length=ZT_R59_RAM_SIZE;
    dest.base_address=ZT_R59_RAM_BASE;
    src.bytes=mode ? scratch : (uint8_t *)(void *)in->rom;
    src.length=mode ? ZT_R59_RAM_SIZE : in->rom_length;
    src.base_address=mode ? ZT_R59_RAM_BASE : 0u;
    for(index=0;index<(unsigned)(right-left+1u);index++) {
        ZTR59RasterColumnInput column={0};
        ZTR59RasterColumnOutput drawn;
        ZTR59AdvanceInput ai;
        ZTR59AdvanceOutput advanced;
        size_t depth_off;
        /* Original $D6A2 (A4)+: a 16-bit BE depth test followed by A4+=2. */
        if(a4<ZT_R59_RAM_BASE){free(scratch);return -2;}
        depth_off=(size_t)(a4-ZT_R59_RAM_BASE);
        if(depth_off>ZT_R59_RAM_SIZE-2u){free(scratch);return -2;}
        column.top.d2=d2;column.top.d3=d3;column.top.d4=d4;
        column.top.a4=a4;
        column.top.depth_word=be16(scratch,depth_off);
        column.top.vertical_factor=factor;
        column.a0=a0;column.a5=a5;column.a3=a3;column.sp=in->sp;
        if(zt_r59_draw_column_native(&column,&dest,&src,&drawn)){
            free(scratch);return -2;
        }
        result.upper_copied+=drawn.upper_rows;
        result.lower_copied+=drawn.lower_rows;
        d3=drawn.d3;d4=drawn.d4;a3=drawn.a3;a4=drawn.a4;
        ai.d0=d0;ai.d1=d1;ai.d2=d2;ai.d5=d5;ai.d6=d6;
        ai.a0=drawn.a0;ai.a5=drawn.a5;
        if(zt_r59_advance_column_native(&ai,&advanced)){
            free(scratch);return -2;
        }
        d0=advanced.d0;d2=advanced.d2;d5=advanced.d5;
        a0=advanced.a0;a5=advanced.a5;
        if(index+1u<(unsigned)(right-left+1u)) {
            if(advanced.next_pc!=UINT32_C(0xD68A)){
                free(scratch);return -2;
            }
            a5=fix_bank(a5);
        } else if(advanced.next_pc!=UINT32_C(0xD73E)){
            free(scratch);return -2;
        }
        ++result.columns;
    }
    result.d0=d0;result.d1=d1;result.d2=d2;result.d3=d3;
    result.d4=d4;result.d5=d5;result.d6=d6;
    result.a0=a0;result.a3=a3;result.a4=a4;result.a5=a5;
    result.next_pc=UINT32_C(0xD73E);
    memcpy(in->ram,scratch,ZT_R59_RAM_SIZE);
    free(scratch);
    *out=result;
    return 0;
}
