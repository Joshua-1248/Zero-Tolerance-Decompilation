/* R144: source-backed original 68000 $0C6520..$0C6684.
 * References: R91 asm/jit_cluster_18_0c6520_r64_decoded.asm,
 * intro_vdp_shared_helpers_r55_decoded.asm, vdp_bulk_transfer_r62_decoded.asm,
 * jit_cluster_19_0c6a16_r64_decoded.asm.
 * Native original graphics staging; not a title compositor or Z80 emulator. */
#include "native_original_builder_r144.h"
#include <stddef.h>
#include <stdint.h>

static uint16_t rd16(const ZTBus *b,uint32_t a){return b->read16(b->context,a&0xffffffu);}
static uint32_t rd32(const ZTBus *b,uint32_t a){return b->read32(b->context,a&0xffffffu);}
static void wd16(const ZTBus *b,uint32_t a,uint16_t x){b->write16(b->context,a&0xffffffu,x);}
static void wd32(const ZTBus *b,uint32_t a,uint32_t x){b->write32(b->context,a&0xffffffu,x);}
static void ctrl(const ZTBus *b,uint32_t x){wd32(b,0xc00004u,x);}
static void pixel16(const ZTBus *b,uint16_t x){wd16(b,0xc00000u,x);}
static void pixel32(const ZTBus *b,uint32_t x){wd32(b,0xc00000u,x);}
/* Original $001FC0 and $0C6AA4 VDP address command. */
static uint32_t command(uint16_t x){return (((uint32_t)(x&0x3fffu)|0x4000u)<<16u)|(x>>14u);}
static int rom_range(uint32_t a,size_t n){return a<0x200000u && n<=0x200000u-a;}

/* MOV.W header at A0, ADDA.W second header word, then DBF count of eight
 * longword VDP writes. Original A0 is caller-owned, D0.W accumulates count*32. */
static int original_1fc0(const ZTBus *b,uint32_t *source,uint16_t *d0){
    uint16_t count,delta;
    uint32_t a;
    if(!rom_range(*source,4u))return -1;
    count=rd16(b,*source);
    delta=rd16(b,*source+2u);
    a=(*source+(int16_t)delta)&0xffffffu;
    if(!rom_range(a,(size_t)count*32u))return -2;
    ctrl(b,command(*d0));
    *d0=(uint16_t)(*d0+(uint16_t)(count*32u));
    for(unsigned i=0;i<(unsigned)count*8u;i++)pixel32(b,rd32(b,a+i*4u));
    *source=a+(uint32_t)count*32u;
    return 0;
}

/* $01F66C command: low-word-shift, SWAP, bit30 set. The original $01F7DA
 * draws 8 longwords per ROM-specified 32-byte tile, with a row major index. */
static uint32_t command_1f66c(uint16_t d0){
    uint32_t x=(uint32_t)d0<<7u;
    x=(x&0xffff0000u)|((x&0xffffu)>>2u);
    return (x<<16u)|(x>>16u)|0x40000000u;
}
static int original_1f7da(const ZTBus *b,uint32_t base,uint32_t table,
                          uint16_t d0,uint16_t d1,uint16_t d2){
    int8_t wb=(int8_t)(uint8_t)d1,hb=(int8_t)(uint8_t)d2;
    int count=(int)(wb>>3)*(int)(hb>>3);
    if(count<=0||count>4096||!rom_range(table,(size_t)count*2u))return -1;
    for(int t=0;t<count;t++){
        uint32_t tile=rd16(b,table+(uint32_t)t*2u);
        uint32_t a=base+tile*32u;
        if(!rom_range(a,32u))return -2;
        ctrl(b,command_1f66c((uint16_t)(d0+(uint16_t)t)));
        for(unsigned i=0;i<8u;i++)pixel32(b,rd32(b,a+i*4u));
    }
    return 0;
}
/* $01F810 uses FF06F2 as base sprite-table command, index*0x80000. */
static void sprite_1f810(const ZTBus *b,unsigned index,uint16_t d1,
                          uint16_t d2,uint16_t d3,uint16_t d4){
    ctrl(b,rd32(b,0xff06f2u)+(uint32_t)(index<<19u));
    pixel16(b,d3);pixel16(b,d1);pixel16(b,d4);pixel16(b,d2);
}
/* $0C6AA4: exactly two zero-terminated text rows using ROM font table
 * C7196 and C7198, indexed by (glyph - 32)*4. */
static int font_c6aa4(const ZTBus *b,uint32_t source,uint16_t dest){
    if(!rom_range(source,1u))return -1;
    for(unsigned row=0;row<2u;row++){
        ctrl(b,command((uint16_t)(dest+(uint16_t)(row*128u))));
        for(unsigned i=0;i<128u;i++){
            unsigned glyph;
            uint32_t off;
            if(!rom_range(source+i,1u))return -2;
            glyph=b->read8(b->context,source+i);
            if(glyph==0u)break;
            off=0xc7196u+(uint32_t)((uint16_t)(glyph-32u)<<2u)+row*2u;
            if(!rom_range(off,2u))return -3;
            pixel16(b,rd16(b,off));
            if(i==127u)return -4;
        }
    }
    return 0;
}

static const struct {uint16_t name,width,y,attr;} sprites[14]={
        {0x0b01u,416u,168u,0xa546u},{0x0b02u,416u,272u,0xb546u},
        {0x0b03u,416u,424u,0xa546u},{0x0b04u,416u,528u,0xb546u},
        {0x0f05u,412u,220u,0xa552u},{0x0f06u,412u,476u,0xa552u},
        {7u,136u,137u,0xe562u},{8u,136u,225u,0xf562u},
        {9u,256u,137u,0xed62u},{10u,256u,225u,0xfd62u},
        {11u,136u,393u,0xe562u},{12u,136u,481u,0xf562u},
        {13u,256u,393u,0xed62u},{0u,256u,481u,0xfd62u}
    };
/* $0C6686..$0C683A, the same original 14-sprite drawing helper
 * used during startup AND during every frame of the menu rotation. */
int zt_native_original_sprite_c6686(const ZTBus *b) {
    uint16_t shift;
    if(!b || !b->read16 || !b->read32 || !b->write16 || !b->write32)return -1;
    shift=(uint16_t)(511u-(rd16(b,0xff2706u)&511u));
    for(unsigned i=0;i<14u;i++)
        sprite_1f810(b,i,sprites[i].name,sprites[i].width,
            (uint16_t)((sprites[i].y+shift)&511u),sprites[i].attr);
    return 0;
}

int zt_native_original_builder_c6520(const ZTBus *b){
    static const uint32_t copy_sources[4]={0xc7322u,0xc7e72u,0xca972u,0xc7302u};
    uint16_t d0=32u,d7=0u;
    if(!b||!b->read8||!b->read16||!b->read32||!b->write16||!b->write32)return -1;
    /* $1F84E called four times, each copying eight longs to contiguous
     * FF0776..FF07F5. */
    for(unsigned i=0;i<4u;i++){
        if(!rom_range(copy_sources[i],32u))return -2;
        for(unsigned j=0;j<8u;j++)wd32(b,0xff0776u+i*32u+j*4u,
                                      rd32(b,copy_sources[i]+j*4u));
    }
    /* Table at C634E holds exactly five original $1FC0 source pointers. */
    for(unsigned i=0;i<5u;i++){
        uint32_t a=rd32(b,0xc634eu+4u*i);
        if(!rom_range(a,4u))return -3;
        if(i==0u){d7=rd16(b,a);wd16(b,0xff26f6u,d0);}
        else if(i==1u){d0=(uint16_t)d7;d7=(uint16_t)(d7+(uint16_t)(rd16(b,a)<<5u));}
        else if(i<4u){d0=d7;d7=(uint16_t)(d7+(uint16_t)(rd16(b,a)<<5u));}
        else d0=d7;
        if(original_1fc0(b,&a,&d0)!=0)return -4;
        if(i==0u){d7=(uint16_t)((uint16_t)(d7+1u)<<5u);wd16(b,0xff26f8u,d7);}
        else if(i<4u)wd16(b,0xff26f8u+2u*i,d7);
    }
    /* Exact retail upload counts from $C65B8..$C65F0. */
    ctrl(b,0x56000002u);
    for(unsigned i=0;i<1200u;i++)pixel32(b,rd32(b,0x125116u+i*4u));
    ctrl(b,0x74400001u);
    for(unsigned i=0;i<2160u;i++)pixel32(b,rd32(b,0xc7ef2u+i*4u));
    if(original_1f7da(b,0xc7342u,0xc76a2u,1350u,24u,32u)!=0)return -5;
    if(original_1f7da(b,0xc7342u,0xc76f2u,1362u,32u,32u)!=0)return -6;
    ctrl(b,0x6c400002u);
    for(unsigned i=0;i<8u;i++)pixel32(b,rd32(b,0xca9f2u+i*4u));
    if(zt_native_original_sprite_c6686(b)!=0)return -7;
    /* $01F698/$01F6AA: horizontal-scroll initialization. */
    ctrl(b,0x40000010u);pixel16(b,0u);
    ctrl(b,0x40020010u);pixel16(b,0u);
    if(font_c6aa4(b,0xc716cu,0xee00u)!=0)return -7;
    if(font_c6aa4(b,0xc716cu,0xfe00u)!=0)return -8;
    return 0;
}

/* $002022..$002070: row-major sprite/tile name-table transfer.
 * A0 points at the original ROM descriptor: words +4/+6 are columns/rows.
 * The original 68000 DBF uses rows x columns and a 128-byte VRAM row stride.
 * The unsupported zero-width/height case is rejected rather than entering
 * the original unbounded DBF loop. */
int zt_native_original_pattern_2022(const ZTBus *b,uint32_t source,
                                    uint16_t offset,uint16_t vdp_dest,uint16_t delta){
    unsigned cols,rows;
    uint16_t additive;
    if(!b||!b->read16||!b->write16||!b->write32||!rom_range(source,8u))return -1;
    cols=rd16(b,source+4u);rows=rd16(b,source+6u);
    if(!cols||!rows||cols>256u||rows>256u||!rom_range(source+8u,2u*cols*rows))return -2;
    additive=(uint16_t)((offset>>5u)+delta);
    for(unsigned y=0;y<rows;y++){
        ctrl(b,command(vdp_dest));
        vdp_dest=(uint16_t)(vdp_dest+128u);
        for(unsigned x=0;x<cols;x++)
            pixel16(b,(uint16_t)(rd16(b,source+8u+2u*(y*cols+x))+additive));
    }
    return 0;
}

/* $0C6934: six two-line strings followed by six wider profile lines.
 * Each selection is a 318-byte, five-entry ROM record. */
int zt_native_original_profile_c6934(const ZTBus *b){
    uint16_t choice,mode,top,lower;uint32_t source;
    if(!b||!b->read8||!b->read16||!b->write16||!b->write32)return -1;
    choice=rd16(b,0xff1030u);
    if(choice>=5u)return -2;
    mode=rd16(b,0xff2704u);
    source=0xc6b36u+318u*choice;
    top=mode==0xe082u?0xe0a4u:0xf0a4u;
    lower=mode==0xe082u?0xe682u:0xf682u;
    for(unsigned i=0;i<6u;i++){
        if(font_c6aa4(b,source+(uint32_t)(18u*i),
                      (uint16_t)(top+(uint16_t)(256u*i)))!=0)return -3;
    }
    source+=108u;
    for(unsigned i=0;i<6u;i++){
        if(font_c6aa4(b,source+(uint32_t)(35u*i),
                      (uint16_t)(lower+(uint16_t)(256u*i)))!=0)return -4;
    }
    return 0;
}
/* $0C69B8: final summary line for the current character. */
int zt_native_original_profile_c69b8(const ZTBus *b){
    uint16_t choice,mode;uint32_t source;
    if(!b||!b->read16||!b->read8||!b->write16||!b->write32)return -1;
    choice=rd16(b,0xff1030u);
    if(choice>=5u)return -2;
    mode=rd16(b,0xff2704u);
    source=0xc6b36u+318u*choice+283u;
    return font_c6aa4(b,source,mode==0xe082u?0xeb82u:0xfb82u);
}

/* $0C6A16+$01F70A: original 28-row, 40-column menu background tile map.
 * The selected source is retail-ROM CA0B2, destination VRAM C000/D000,
 * 128-byte row stride and additive 0x43A2 tile/priority component. */
int zt_native_original_profile_c6a16(const ZTBus *b){
    uint32_t a0=0xca0b2u;
    uint32_t a1;
    if(!b||!b->read16||!b->write16||!b->write32||!rom_range(a0,40u*28u*2u))return -1;
    a1=rd16(b,0xff2704u)==0xe082u?0xc000u:0xd000u;
    for(unsigned y=0u;y<28u;y++){
        /* Original $1F70A D4 command algorithm, mask 0x7fff0003. */
        uint32_t commandword=a1<<2u;
        commandword=(commandword&0xffff0000u)|((commandword&0xffffu)>>2u);
        commandword=(commandword<<16u)|(commandword>>16u);
        commandword=(commandword|0x40000000u)&0x7fff0003u;
        ctrl(b,commandword);
        for(unsigned x=0u;x<40u;x++){
            uint16_t tile=rd16(b,a0+(y*40u+x)*2u);
            pixel16(b,(uint16_t)(tile+0x43a2u));
        }
        a1+=128u;
    }
    return 0;
}
