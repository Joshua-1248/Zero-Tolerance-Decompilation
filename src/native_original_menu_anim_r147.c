#include "native_original_menu_anim_r147.h"
#include "native_original_builder_r144.h"

static uint16_t r16(const ZTBus*b,uint32_t a){return b->read16(b->context,a);}
static uint32_t r32(const ZTBus*b,uint32_t a){return b->read32(b->context,a);}
static void w16(const ZTBus*b,uint32_t a,uint16_t v){b->write16(b->context,a,v);}
static void w32(const ZTBus*b,uint32_t a,uint32_t v){b->write32(b->context,a,v);}
int zt_native_original_menu_refresh_c68f0(const ZTBus *b){
    uint16_t selected,offset,vrambase;
    uint32_t ptr;
    if(!b || !b->read16 || !b->read32 || !b->write16 || !b->write32)return -1;
    selected=r16(b,0xff1030u);
    if(selected>=5u)return -2;
    ptr=r32(b,0x0c634eu+selected*4u);
    offset=r16(b,0xff26f6u+selected*2u);
    vrambase=(r16(b,0xff2704u)==0xe082u)?0xf082u:0xe082u;
    if(ptr>=0x200000u || (ptr&1u)!=0u || ptr>0x1ffff8u)return -3;
    w16(b,0xff2704u,vrambase);
    return zt_native_original_pattern_2022(b,ptr,offset,vrambase,0u);
}
/* Original $C6A50..$C6AA2 and $1F6FE/$1F750: clear the no-longer
 * active menu plane using the original calculated VDP control command. */
int zt_native_original_menu_cleanup_c6a50(const ZTBus *b,
                                             uint32_t d0, uint16_t d2){
    uint16_t mode,d1;
    uint32_t a1,d4;
    if(!b || !b->read16 || !b->write16 || !b->write32)return -1;
    mode=r16(b,0xff2704u);
    if(mode==0xe082u){d1=32u;d0=0u;d2=64u;}
    else d1=0u;
    /* $1F6FE: ASL.L #1,D0; ASL.L #1,D2; MULU.W D1,D2; ADD.L D0,D2. */
    a1=(uint32_t)(d0<<1u)+(uint32_t)((uint16_t)((uint32_t)d2<<1u))*d1;
    a1+=0xc000u;
    d4=a1<<2u;
    d4=(d4&0xffff0000u)|((d4&0xffffu)>>2u);
    d4=(d4<<16u)|(d4>>16u);
    d4|=0x40000000u;
    d4&=0x7fff0003u;
    w32(b,0xc00004u,d4);
    for(unsigned i=0u;i<2048u;i++)w16(b,0xc00000u,0u);
    return 0;
}
int zt_native_original_menu_anim_r147(const ZTBus *b,int direction,
                                  ZTR147Vblank frame,void *ctx,unsigned *frames){
    uint16_t selected,shift;
    if(frames)*frames=0u;
    if(!b || !frame || !frames || (direction!=1 && direction!=-1) ||
       !b->read8 || !b->read16 || !b->read32 || !b->write16 || !b->write32)return -1;
    selected=r16(b,0xff1030u);
    if(selected>=5u)return -2;
    /* $C68F0 -> $C6934 -> optional $C6A16. */
    if(zt_native_original_menu_refresh_c68f0(b)!=0 ||
       zt_native_original_profile_c6934(b)!=0)return -3;
    if(b->read8(b->context,0xff28ecu+selected)!=1u &&
       zt_native_original_profile_c6a16(b)!=0)return -4;
    /* DBF #31 executes 32 original frames. Host delay represents VBlank,
       while the state, VDP commands and sprite shift are original-derived. */
    for(unsigned i=0u;i<32u;i++){
        if(frame(ctx,b)!=0)return -5;
        shift=r16(b,0xff2706u);
        shift=(uint16_t)(shift+(direction>0?8u:(uint16_t)-8));
        w16(b,0xff2706u,shift);
        /* $01F6AA and $01F698: original horizontal scroll word writes. */
        w32(b,0xc00004u,0x40020010u);
        w16(b,0xc00000u,shift);
        w32(b,0xc00004u,0x40000010u);
        w16(b,0xc00000u,shift);
        if(zt_native_original_sprite_c6686(b)!=0)return -6;
        ++*frames;
    }
    /* $C6686 finishes at $1F810 with D0 = FF06F2 + (13 << 19),
     * D2 = #256. Those registers feed the original $C6A50 cleanup. */
    return zt_native_original_menu_cleanup_c6a50(b,
                  r32(b,0xff06f2u)+(13u<<19u),256u);
}
