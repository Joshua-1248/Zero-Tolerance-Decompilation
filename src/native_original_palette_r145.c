#include "native_original_palette_r145.h"
#include <stddef.h>

static uint16_t r16(const ZTBus *b,uint32_t a) {
    return b->read16(b->context,a&0xFFFFFFu);
}
static void w16(const ZTBus *b,uint32_t a,uint16_t w) {
    b->write16(b->context,a&0xFFFFFFu,w);
}
static void w32(const ZTBus *b,uint32_t a,uint32_t w) {
    b->write32(b->context,a&0xFFFFFFu,w);
}
static void palette_group(const ZTBus *b,uint32_t src,unsigned group) {
    /* $01F648: group 0..3, sixteen original word transfers per palette. */
    w32(b,0xC00004u,(0xC000u+(group&3u)*32u)<<16u);
    for(unsigned n=0;n<16u;n++)
        w16(b,0xC00000u,r16(b,src+n*2u));
}
int zt_native_original_palette_1f85e(const ZTBus *b,uint32_t source,
                                      uint16_t delay,ZTNativePaletteFrame frame,
                                      void *context,unsigned *frames,
                                      unsigned *updates) {
    const uint32_t staging=0xFF06F6u;
    unsigned frame_total=0u, update_total=0u;
    if(frames)*frames=0u;
    if(updates)*updates=0u;
    if(!b||!b->read16||!b->write16||!b->write32||!frame||
       source<0xFF0000u||source>0xFFFF80u||delay>256u)return -1;
    /* $01F870..$01F892: original zeroed palette words in ROM, then clear
       the 128-byte 64-entry staging palette at $FF06F6. */
    palette_group(b,0x01FBFEu,0u);
    for(unsigned i=0;i<64u;i++)w16(b,staging+i*2u,0u);
    /* $01F896..$01F934: channel-by-channel brighten, one DAC step per wait.
       The 68k checks each channel independently; matching some bits does not
       prevent the other two channels from advancing. A watchdog catches
       impossible source values without pretending to complete the fade. */
    for(unsigned iteration=0;iteration<32u;iteration++) {
        unsigned equal=1u;
        for(unsigned n=0;n<delay;n++) {
            if(frame(context,b)!=0)return -2;
            frame_total++;
        }
        for(unsigned i=0;i<64u;i++) {
            uint16_t target=r16(b,source+i*2u);
            uint16_t current=r16(b,staging+i*2u);
            if((target&0x0E00u)!=(current&0x0E00u))current=(uint16_t)(current+0x0200u);
            if((target&0x00E0u)!=(current&0x00E0u))current=(uint16_t)(current+0x0020u);
            if((target&0x000Eu)!=(current&0x000Eu))current=(uint16_t)(current+0x0002u);
            w16(b,staging+i*2u,current);
            if(current!=target)equal=0u;
        }
        if(equal) {
            if(frames)*frames=frame_total;
            if(updates)*updates=update_total;
            return 0;
        }
        for(unsigned group=0u;group<4u;group++)
            palette_group(b,staging+group*32u,group);
        update_total++;
    }
    if(frames)*frames=frame_total;
    if(updates)*updates=update_total;
    return -3;
}

/* Original $01F866/$01F93A..$01F9F4, source retained in $FF06F6 while
 * each CRAM channel decrements toward zero. The final $01F610 is a full
 * 64-word CRAM clear, including cases when target started all black. */
int zt_native_original_palette_1f866(const ZTBus *b,uint32_t source,
                                      uint16_t delay,ZTNativePaletteFrame frame,
                                      void *context,unsigned *frames,
                                      unsigned *updates){
    const uint32_t staging=0xFF06F6u;
    unsigned total=0,changed=0;
    if(frames)*frames=0;
    if(updates)*updates=0;
    if(!b||!b->read16||!b->write16||!b->write32||!frame||
       source<0xFF0000u||source>0xFFFF80u||delay>256u)return -1;
    /* $01F940 palette group zero initial upload; $01F950 copies
       exactly 32 longwords (64 words) from A0 to staging RAM. */
    palette_group(b,source,0u);
    for(unsigned i=0;i<64u;i++)w16(b,staging+i*2u,r16(b,source+i*2u));
    for(unsigned iteration=0;iteration<32u;iteration++){
        int equal=1;
        for(unsigned n=0;n<delay;n++){
            if(frame(context,b)!=0)return -2;
            total++;
        }
        for(unsigned i=0;i<64u;i++){
            uint16_t current=r16(b,staging+i*2u);
            if(current&0x0e00u)current=(uint16_t)(current-0x0200u);
            if(current&0x00e0u)current=(uint16_t)(current-0x0020u);
            if(current&0x000eu)current=(uint16_t)(current-0x0002u);
            w16(b,staging+i*2u,current);
            if(current)equal=0;
        }
        if(equal){
            /* $01F9EE calls the exact $01F610 complete 64-word CRAM clear. */
            w32(b,0xc00004u,0xc0000000u);
            for(unsigned i=0;i<64u;i++)w16(b,0xc00000u,0u);
            if(frames)*frames=total;
            if(updates)*updates=changed;
            return 0;
        }
        for(unsigned group=0;group<4u;group++)palette_group(b,staging+32u*group,group);
        changed++;
    }
    return -3;
}
