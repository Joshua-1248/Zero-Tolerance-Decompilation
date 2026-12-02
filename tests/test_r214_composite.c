#define _POSIX_C_SOURCE 200809L
#include "native_menu_vdp.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
static uint32_t seed=0x21413579u;
static unsigned rnd(void){seed^=seed<<13;seed^=seed>>17;seed^=seed<<5;return seed;}
static uint64_t hash=UINT64_C(14695981039346656037);
static void add(unsigned v){hash=(hash^v)*UINT64_C(1099511628211);}
static double now(void){struct timespec t;assert(!clock_gettime(CLOCK_MONOTONIC,&t));return t.tv_sec+t.tv_nsec/1e9;}
static void setup(ZTNativeMenuVDP *v,unsigned k){
    zt_native_menu_vdp_reset(v);
    for(unsigned i=0;i<sizeof v->vram;i++)v->vram[i]=(uint8_t)rnd();
    for(unsigned i=0;i<sizeof v->cram;i++)v->cram[i]=(uint8_t)rnd();
    for(unsigned i=0;i<sizeof v->vsram;i++)v->vsram[i]=(uint8_t)rnd();
    v->reg[0]=(k&4u)?0x20:0;v->reg[1]=(k%19u)?0x40:0;v->reg[1]|=(k&8u)?8u:0;
    v->reg[2]=0x30;v->reg[3]=0x38;v->reg[4]=7;v->reg[5]=0x50;
    v->reg[7]=(uint8_t)rnd();v->reg[11]=(uint8_t)(k&7u);
    v->reg[12]=(uint8_t)((k&1u)|((k%11u==0)?6u:0u)|((k%13u==0)?8u:0u));
    v->reg[13]=0x2c;v->reg[16]=(uint8_t)((k%4u)|(((k/4u)%4u)<<4));
    v->reg[17]=(uint8_t)rnd();v->reg[18]=(uint8_t)rnd();v->odd_field=(k>>1)&1u;
    unsigned base=0xa000u,n=(k&1u)?80u:64u;
    for(unsigned i=0;i<n;i++){
        unsigned at=base+8*i,y=96u+rnd()%290u,x=rnd()%480u;
        v->vram[at]=(uint8_t)(y>>8);v->vram[at+1]=(uint8_t)y;v->vram[at+2]=(uint8_t)(rnd()&15u);
        v->vram[at+3]=(uint8_t)(i+1u<n?i+1u:(k%7u==0?1u:0u));
        v->vram[at+6]=(uint8_t)(x>>8);v->vram[at+7]=(uint8_t)x;
    }
    if(k&2u){v->sat_cache_live=1;for(unsigned i=0;i<n;i++)memcpy(v->sat_cache[i],v->vram+base+8*i,4);}
}
int main(void){
    static ZTNativeMenuVDP v;static uint32_t rgb[336*240],plain[336*240];
    static uint16_t owner[336*240],owner2[336*240];static uint8_t palette[336*240],palette2[336*240],under[336*240];
    for(unsigned k=0;k<96;k++){
        setup(&v,k);unsigned w=k&1u?320u:256u,h=k&8u?240u:224u;
        memset(rgb,0x91,sizeof rgb);memset(plain,0x91,sizeof plain);memset(owner,0x92,sizeof owner);memset(palette,0x93,sizeof palette);
        assert(!zt_r211_vdp_frame_owner(&v,rgb,owner,palette,336,w,h));
        assert(!zt_native_menu_vdp_frame(&v,plain,336,w,h));assert(!memcmp(rgb,plain,sizeof rgb));
        zt_native_menu_vdp_scan_sprites(&v,h/2);zt_native_menu_vdp_scan_sprites(&v,h);
        add(v.sprite_collision);add(v.sprite_overflow);add(v.sprite_mask_carry);
        for(unsigned i=0;i<336*240;i++){add(rgb[i]);add(owner[i]);add(palette[i]);}
        assert(!zt_r221_vdp_frame_owner(&v,rgb,owner,palette,336,w,h));
        assert(!memcmp(rgb,plain,sizeof rgb));
        memcpy(owner2,owner,sizeof owner);memcpy(palette2,palette,sizeof palette);memset(under,0x91,sizeof under);
        assert(!zt_r225_vdp_frame_owner(&v,rgb,owner2,palette2,under,336,w,h));
        assert(!memcmp(rgb,plain,sizeof rgb)&&!memcmp(owner,owner2,sizeof owner)&&!memcmp(palette,palette2,sizeof palette));
        for(unsigned y=0;y<h;y++)for(unsigned x=0;x<336;x++){
            unsigned p=under[y*336+x];
            if(x>=w)assert(p==0x91);
            else if(!(v.reg[1]&0x40)||(v.reg[12]&8)||((v.reg[12]&6)==6)||((v.reg[0]&0x20)&&x<8))assert(p==255);
            else assert(p<64);
        }
    }
    printf("96 scene RGB/owner/palette/flags digest %016llx\n",(unsigned long long)hash);
#ifdef R214_EXPECTED
    assert(hash==R214_EXPECTED);
#endif
    setup(&v,5);v.reg[1]=0x40;v.reg[12]=1;v.reg[11]=0;
    double start=now();for(unsigned i=0;i<240;i++)assert(!zt_r211_vdp_frame_owner(&v,rgb,owner,palette,336,320,224));
    printf("240 full ownership composites: %.3f ms (%.3f ms/frame)\n",(now()-start)*1000,(now()-start)*1000/240);
    puts("R214 compositor PASS");
    /* Transparent B with priority: low sprite can be covered by a future
     * opaque B sample; equal/high sprite cannot. RGB is unchanged. */
    zt_native_menu_vdp_reset(&v);v.reg[1]=0x40;v.reg[12]=1;v.reg[16]=1;
    v.reg[4]=7;v.reg[2]=0x30;v.reg[5]=0x50;v.reg[13]=0x2c;
    v.vram[0xe000]=0x80;v.vram[0xe001]=1;
    v.vram[0xa001]=128;v.vram[0xa004]=1;v.vram[0xa005]=0x90;
    v.vram[0xa007]=128;v.vram[400u*32u]=0x11;v.cram[3]=0x0e;
    assert(!zt_r221_vdp_frame_owner(&v,rgb,owner,palette,336,320,224));
    assert(owner[0]==ZT_R221_BACKGROUND_OWNER&&palette[0]==1&&rgb[0]==0xffff0000u);
    v.vram[0xe000]|=0x40; /* transparent B tile bank 2, visible low sprite bank 0 */
    assert(!zt_r221_vdp_frame_owner(&v,rgb,owner,palette,336,320,224));
    assert(owner[0]==ZT_R221_BACKGROUND_OWNER&&palette[0]==0x81u&&rgb[0]==0xffff0000u);
    v.vram[0xa004]|=0x80;
    assert(!zt_r221_vdp_frame_owner(&v,rgb,owner,palette,336,320,224));
    assert(owner[0]==UINT16_MAX&&rgb[0]==0xffff0000u);
    puts("PASS R225 96 scene RGB/ownership parity and hidden-layer validity");
    puts("PASS R222 exact transparent B palette independent of visible layer; R221 96 scene RGB parity and priority guards");
}
