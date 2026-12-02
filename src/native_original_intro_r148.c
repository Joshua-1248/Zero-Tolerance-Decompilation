#include "native_original_intro_r148.h"
#include "native_original_vdp_setup_r143.h"
#include "native_original_joypad_r146.h"
#include <string.h>

static uint16_t rd16(const ZTBus*b,uint32_t a){return b->read16(b->context,a);}
static uint32_t rd32(const ZTBus*b,uint32_t a){return b->read32(b->context,a);}
static void wd16(const ZTBus*b,uint32_t a,uint16_t x){b->write16(b->context,a,x);}
static void wd32(const ZTBus*b,uint32_t a,uint32_t x){b->write32(b->context,a,x);}
/* Original $CB364 VDP word at BC00 + (D4 & FFFF) * 4.  Like the 68000,
 * the address calculation is performed as a 32-bit operation then encoded
 * into the VDP's two-word control command. */
static void intro_window_word(const ZTBus*b,uint16_t d4,uint16_t d0){
    uint32_t address=(uint32_t)(0xbc00u+(uint32_t)d4*4u);
    uint32_t command=(((address&0x3fffu)|0x4000u)<<16u)|(address>>14u);
    wd32(b,0xc00004u,command);
    wd16(b,0xc00000u,d0);
}
int zt_native_original_intro_preflight_r148(const ZTBus*b,uint16_t mode,
                                             ZTR148IntroResult *out){
    uint8_t targets[24];
    if(!b||!out||!b->read8||!b->read16||!b->read32||
       !b->write16||!b->write32)return -1;
    memset(out,0,sizeof(*out));
    for(unsigned i=0;i<24u;i++)targets[i]=b->read8(b->context,0xcb390u+i);
    /* Validate the six-way original ROM jump table before mutating VDP state. */
    if(mode>5u){out->blocked_pc=0x0caabcu;return -2;}
    out->index=(uint8_t)mode;
    out->dispatch_pc=((uint32_t)targets[mode*4u]<<24u)|
                     ((uint32_t)targets[mode*4u+1u]<<16u)|
                     ((uint32_t)targets[mode*4u+2u]<<8u)|targets[mode*4u+3u];
    if(out->dispatch_pc<0xcaaf0u||out->dispatch_pc>0xcaf1au){
        out->blocked_pc=0x0caabcu;return -2;
    }
    for(unsigned i=0;i<3u;i++){
        static const uint32_t pcs[]={0x01f610u,0x01f62cu,0x01f578u};
        if(zt_native_original_vdp_setup_r143(b,pcs[i])!=0)return -3;
    }
    wd16(b,0xc00004u,rd16(b,0xff291cu)==0x2100u?0x8b0bu:0x8b03u);
    wd16(b,0xc00004u,0x9003u);
    /* $CAAC2-$CAAEE: exact 256-word VDP animation-mask initialization.
     * The original $CB364 is one VDP command and one data word per row. */
    for(int i=255;i>=0;i--){
        unsigned d4=(unsigned)i;
        uint16_t word=(d4<=24u||d4>200u)?320u:0u;
        intro_window_word(b,(uint16_t)d4,word);
    }
    /* $CAA8E-$CAAAC: 1,200 original ROM longwords, no substituted artwork. */
    wd32(b,0xc00004u,0x56000002u);
    for(unsigned i=0u;i<1200u;i++)wd32(b,0xc00000u,rd32(b,0x125116u+i*4u));
    out->vdp_words=256u+2400u;
    /* Original dispatch target is intentionally NOT skipped. */
    out->blocked_pc=out->dispatch_pc;
    return 1;
}

#include "native_original_palette_r145.h"
/* $01F66C original VDP command, retaining the low-word LSR and SWAP. */
static uint32_t upload_command(uint16_t index){
    uint32_t d0=(uint32_t)index<<7u;
    d0=(d0&0xffff0000u)|((d0&0xffffu)>>2u);
    return (d0<<16u)|(d0>>16u)|0x40000000u;
}
/* The $01F748 name-map writer computes one VDP address per row from
 * A1 = E000 and writes D0=40 consecutive ROM-supplied tile IDs + D3=1. */
static uint32_t map_command(unsigned address){
    return ((((uint32_t)address&0x3fffu)|0x4000u)<<16u)|
              ((uint32_t)address>>14u);
}
int zt_native_original_intro_first_page_r148(const ZTBus*b,
            ZTR148Frame frame,void *context,uint32_t *next_pc){
    unsigned frames=0,updates=0;
    if(next_pc)*next_pc=0u;
    if(!b||!frame||!next_pc||!b->read32||!b->read16||
       !b->write16||!b->write32)return -1;
    /* $CAAF0 sound ID 3 must be routed by the main sound adapter; it is
       not silently synthesized here. Native page staging covers only VDP. */
    /* $CAB06: $01F66C copies 1025*8 original 68000 longwords to VRAM. */
    wd32(b,0xc00004u,upload_command(1u));
    for(unsigned i=0;i<1025u*8u;i++)
        wd32(b,0xc00000u,rd32(b,0xcd49au+i*4u));
    /* $CAB26: $01F748 receives A1=0,D0=40,D1=28,D2=128,D3=1. */
    for(unsigned y=0;y<28u;y++){
        wd32(b,0xc00004u,map_command(0xe000u+y*256u));
        for(unsigned x=0;x<40u;x++)
            wd16(b,0xc00000u,(uint16_t)(rd16(b,0xd54bau+(y*40u+x)*2u)+1u));
    }
    /* $01F84E two separate eight-longword ROM palette transfers. */
    for(unsigned i=0;i<8u;i++){
        wd32(b,0xff0776u+i*4u,rd32(b,0xd5d7au+i*4u));
        wd32(b,0xff07d6u+i*4u,rd32(b,0xcd47au+i*4u));
    }
    if(zt_native_original_palette_1f85e(b,0xff0776u,4u,frame,context,
                                         &frames,&updates)!=0)return -2;
    (void)frames;(void)updates;
    *next_pc=0x0cb1e4u;
    return 1;
}

/* Original $CAB78..$CABF6 continuation of the first intro branch.
 * $CAB82 fades the first scene out before this helper; $CAB88 onward
 * uploads the SECOND scene, its original 28x40 name table and palettes,
 * and $CABF0 enters the second $CB1E4 briefing at ROM $CB824.
 * The palette fade-in uses the same recovered $01F85E routine as page one.
 * No artificial artwork, lettering or menu state is supplied by the host. */
int zt_native_original_intro_second_page_r148(const ZTBus *b,
             ZTR148Frame frame,void *context,uint32_t *text_source){
    unsigned frames=0,updates=0;
    if(text_source)*text_source=0u;
    if(!b||!frame||!text_source||!b->read8||!b->read16||
       !b->read32||!b->write16||!b->write32)return -1;
    /* $CAB88: tile data at $D5DFA; D0=1, D1=962. */
    wd32(b,0xc00004u,upload_command(1u));
    for(unsigned i=0;i<962u*8u;i++)
        wd32(b,0xc00000u,rd32(b,0xd5dfau+i*4u));
    /* $CAB9C-$CABB6: 40 columns * 28 rows, source $DD63A. */
    for(unsigned y=0;y<28u;y++){
        wd32(b,0xc00004u,map_command(0xe000u+y*256u));
        for(unsigned x=0;x<40u;x++)
            wd16(b,0xc00000u,(uint16_t)(rd16(b,0xdd63au+(y*40u+x)*2u)+1u));
    }
    /* $CABBC and $CABCE: two 8-longword RAM palette blocks. */
    for(unsigned i=0;i<8u;i++){
        wd32(b,0xff0776u+i*4u,rd32(b,0xddefau+i*4u));
        wd32(b,0xff07d6u+i*4u,rd32(b,0xcd47au+i*4u));
    }
    if(zt_native_original_palette_1f85e(b,0xff0776u,4u,frame,context,
                                         &frames,&updates)!=0)return -2;
    *text_source=0xcb824u;
    return 1;
}

/* The Genesis intro text is not a host-drawn overlay.  $CB2F6 renders
 * each original ROM character through the cartridge's $CD30E two-row
 * tile-index table into the original VDP name table at $C000. */
static int intro_text_line(const ZTBus *b,uint32_t source,uint16_t counter){
    uint32_t address=(uint32_t)((((uint32_t)counter&0xffu)<<5u)+4u);
    if(source>=0x200000u || !b->read8) return -1;
    address=(address | 0xC000u)&0xffffu;
    for(unsigned row=0;row<2u;row++){
        unsigned col=0;
        uint32_t at=source;
        uint32_t cmd=((((address+row*256u)&0x3fffu)|0x4000u)<<16u)|
                     ((address+row*256u)>>14u);
        wd32(b,0xc00004u,cmd);
        /* A 37-byte original text record contains at most 36 printable
         * characters and a terminating zero; never read outside the ROM. */
        while(col<37u){
            uint8_t chr=b->read8(b->context,at++);
            uint32_t glyph;
            if(chr==0u)break;
            if(chr<32u || chr>127u)return -1;
            glyph=0x0cd30eu+(uint32_t)(chr-32u)*4u+row*2u;
            wd16(b,0xc00000u,rd16(b,glyph));
            col++;
        }
        if(col==37u)return -1;
    }
    return 0;
}
int zt_native_original_intro_text_begin_r148(const ZTBus *b,
                              uint32_t source,ZTR148IntroText *state){
    if(!b||!state||!b->read8||!b->read16||!b->write16||
       !b->write32||source<0xcb3a8u||source>0xcd30du)return -1;
    /* Original $01F75E clears 4096 consecutive words in name table C000;
     * $01F698 sets the initial background offset to zero. */
    wd32(b,0xc00004u,0x40000003u);
    for(unsigned i=0;i<4096u;i++)wd16(b,0xc00000u,0u);
    memset(state,0,sizeof(*state));
    state->source=source;
    wd32(b,0xff2700u,source);
    wd16(b,0xff2706u,0u);
    wd32(b,0xc00004u,0x40000010u);
    wd16(b,0xc00000u,0u);
    return 0;
}
int zt_native_original_intro_text_tick_r148(const ZTBus *b,
                                               ZTR148IntroText *state){
    uint8_t current,previous;
    uint16_t count;
    if(!b||!state||!b->read8||!b->read16||!b->write16||
       !b->write32||!b->read32)return -1;
    if(state->finished)return (int)state->finished;
    state->frames++;
    /* $CB202: normally four VBlank waits; button 0 shortens it to one. */
    current=b->read8(b->context,0xff002eu);
    if(++state->vblank_phase < ((current&1u)?1u:4u))return 0;
    state->vblank_phase=0u;
    /* Controller polling at $CB22A occurs once after that wait. The
     * calling native frontend supplies host-controller hardware state via
     * its existing $000804 adapter, not a synthetic button register. */
    if(zt_native_original_joypad_804(b)!=0)return -2;
    current=b->read8(b->context,0xff002eu);
    previous=b->read8(b->context,0xff0032u);
    if((current&0x80u)&&!(previous&0x80u)){
        state->finished=1u;return 1;
    }
    if(current&0x42u)return 0;
    count=rd16(b,0xff2706u);
    if((count&15u)==0u){
        uint32_t at=rd32(b,0xff2700u);
        if(intro_text_line(b,at,count)!=0)return -3;
        state->lines_written++;
        if(b->read8(b->context,at)!=0u){
            wd32(b,0xff2700u,at+37u);
        }else if(at==0xcd30du){
            state->finished=2u;return 2;
        }else{
            wd32(b,0xff2700u,0xcd0bdu);
        }
    }
    count=(uint16_t)(count+1u);
    wd16(b,0xff2706u,count);
    wd32(b,0xc00004u,0x40000010u);
    wd16(b,0xc00000u,count);
    state->counter=count;
    return 0;
}
