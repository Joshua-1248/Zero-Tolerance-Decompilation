/* ROM-independent checks of the original startup bridge at R139. */
#include "native_original_startup.h"
#include "native_original_vblank.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct { unsigned char ram[65536]; unsigned char *rom; unsigned io32, io16; } Fake;
static uint8_t r8(void*c,uint32_t a) {Fake*f=c;if(f->rom&&a<0x200000u)return f->rom[a];return f->ram[a&65535u];}
static uint16_t r16(void*c,uint32_t a) {return (uint16_t)(((uint16_t)r8(c,a)<<8u)|r8(c,a+1u));}
static uint32_t r32(void*c,uint32_t a) {return ((uint32_t)r16(c,a)<<16u)|r16(c,a+2u);}
static void w8(void*c,uint32_t a,uint8_t v) {Fake*f=c;f->ram[a&65535u]=v;}
static void w16(void*c,uint32_t a,uint16_t v) {Fake*f=c; if (a==0xC00000u||a==0xC00004u)f->io16++;w8(c,a,(uint8_t)(v>>8u));w8(c,a+1u,(uint8_t)v);}
static void w32(void*c,uint32_t a,uint32_t v) {Fake*f=c;if (a==0xC00000u||a==0xC00004u)f->io32++;w16(c,a,(uint16_t)(v>>16u));w16(c,a+2u,(uint16_t)v);}
static int no_pulse(void *ctx,const ZTBus*b){(void)ctx;(void)b;return 0;}
static int yes_pulse(void *ctx,const ZTBus*b){(void)ctx; b->write16(b->context,0xFF0000u,(uint16_t)(b->read16(b->context,0xFF0000u)+1u));return 0;}
int main(void) {
    Fake f={0};
    ZTBus b={&f,r8,r16,r32,w8,w16,w32,NULL};
    ZTNativeOriginalStartup s;
    ZTZ80SoundQueueR17 audio={0};
    w16(&f,0xFF0000u,0xFFFFu);
    w16(&f,0xFF2916u,0x0003u);
    w16(&f,0xFF08CCu,0x0000u);
    w16(&f,0xFF2718u,0x0002u);
    assert(zt_native_vblank_minimal(&b)==0);
    assert(r16(&f,0xFF0000u)==0);
    assert(r16(&f,0xFF2916u)==4);
    assert(r16(&f,0xFF08CCu)==0xFFFFu);
    assert(r16(&f,0xFF2718u)==1);
    assert(zt_native_wait_vblank(&b,no_pulse,NULL,2u)==1);
    assert(zt_native_wait_vblank(&b,yes_pulse,NULL,2u)==0);
    assert(zt_native_wait_vblank(NULL,yes_pulse,NULL,1u)==-1);
    assert(zt_native_vdp_blank_1a0c(&b)==0);
    assert(f.io32>=3u);
    memset(&s,0xA5,sizeof(s));
    assert(zt_native_original_startup(&b,&s)==-2);
    assert(s.blocked_pc==0x0C633Au);
    assert(s.completed_calls==2u);
    assert(s.frames==1u);
    memset(&s,0xA5,sizeof(s));
    assert(zt_native_original_startup_with_audio(&b,&audio,&s)==-2);
    assert(s.blocked_pc==0x001F72u);
    assert(s.completed_calls==5u);
    assert(s.frames==1u);
    assert(audio.ram[ZT_Z80_RING_DATA_R17]==0xFFu);
    assert(audio.ram[ZT_Z80_RING_DATA_R17+1u]==0x0Cu);
    assert(audio.ram[ZT_Z80_RING_CURSOR_R17]==2u);
    /* A valid synthetic descriptor lets the original menu proceed through
       the new native bulk transfer; next missing target is E238 tile painter.
       This is not an original-ROM execution trace. */
    f.rom=calloc(1,0x200000u);
    assert(f.rom);
    f.rom[0x12D43Eu]=0;f.rom[0x12D43Fu]=1; /* one group */
    f.rom[0x12D440u]=1;f.rom[0x12D441u]=0; /* +0x100 */
    f.rom[0x12D442u]=0;f.rom[0x12D443u]=3; /* cols */
    f.rom[0x12D444u]=0;f.rom[0x12D445u]=2; /* rows */
    assert(zt_native_original_startup_with_audio(&b,&audio,&s)==-2);
    assert(s.blocked_pc==0x0C5BB6u);
    assert(s.completed_calls==1033u);
    free(f.rom);f.rom=NULL;
    assert(zt_native_original_startup(NULL,&s)==-1);
    puts("PASS R141 original VBlank, VDP clears, sound event, synthetic bulk/E238 tile palette and next blocker 0x0C5BB6");
    return 0;
}
