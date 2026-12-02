#include "audio_dispatch_r38.h"
#include <string.h>
#define R38_ROM_TABLE 0x0C5EB4u
#define R38_RAM(x) (0xFF0000u + (x))
static uint8_t read8(const ZTBus *b,uint32_t adr){return b->read8(b->context,adr);}
static uint16_t read16(const ZTBus *b,uint32_t adr){return b->read16(b->context,adr);}
static uint32_t read32(const ZTBus *b,uint32_t adr){return b->read32(b->context,adr);}
static void write16(const ZTBus *b,uint32_t adr,uint16_t value){b->write16(b->context,adr,value);}
static void write32(const ZTBus *b,uint32_t adr,uint32_t value){b->write32(b->context,adr,value);}
static int good(const ZTBus *b,ZTExternalAudioR38 f,ZTAudioDispatchResultR38 *r){
    return b && b->read8 && b->read16 && b->read32 && b->write16 && b->write32 && f && r;
}
static int invoke(const ZTBus *b,ZTExternalAudioR38 f,void *ctx,
                  ZTAudioDispatchResultR38 *r,uint32_t pc,
                  const uint32_t *args,size_t count){
    if(r->n_calls >= 4u)return -3;
    r->called_pc[r->n_calls++]=pc;
    return f(ctx,b,pc,args,count)==0 ? 0 : -2;
}
static int dispatch(const ZTBus*b,uint32_t d0,ZTExternalAudioR38 f,
                    void*ctx,ZTAudioDispatchResultR38*r){
    uint32_t off;
    uint8_t cls,first,second;
    uint16_t flags;
    uint32_t args[4];
    int st;
    /* 0xC615C..C617E: original 68000 word LSL and indexed ROM read. */
    off=(((uint16_t)d0)&0xFFu)*3u;
    cls=read8(b,R38_ROM_TABLE+off);
    first=read8(b,R38_ROM_TABLE+off+1u);
    second=read8(b,R38_ROM_TABLE+off+2u);
    r->sound_class=cls;r->first_arg=first;r->second_arg=second;
    flags=read16(b,R38_RAM(0x0014u));
    switch(cls){
    case 0:
        /* 0xC61A4..C61C6: only when FF0014 bit 0 is present. */
        if((flags&1u)==0u)return 0;
        args[0]=second;args[1]=first;
        st=invoke(b,f,ctx,r,0x0C5D88u,args,2u);if(st)return st;
        args[0]=first;
        return invoke(b,f,ctx,r,0x0C5D6Au,args,1u);
    case 1: {
        uint16_t index;
        uint32_t last;
        uint32_t code;
        if((flags&4u)==0u)return 0;
        /* FF270A selects original 0xD/0xE channel and save slot. */
        code=(read16(b,R38_RAM(0x270Au))==13u)?13u:14u;
        last=read32(b,R38_RAM(code==13u?0x270Cu:0x2710u));
        if((int32_t)last>=0){
            args[0]=code;args[1]=last;
            st=invoke(b,f,ctx,r,0x0C5DF0u,args,2u);if(st)return st;
        }
        write32(b,R38_RAM(code==13u?0x270Cu:0x2710u),second);
        args[0]=code;args[1]=first;args[2]=second;
        st=invoke(b,f,ctx,r,0x0C5DCAu,args,3u);if(st)return st;
        args[0]=code;args[1]=second;
        st=invoke(b,f,ctx,r,0x0C5DE8u,args,2u);if(st)return st;
        index=read16(b,R38_RAM(0x270Au));
        write16(b,R38_RAM(0x270Au),(index>=14u)?13u:(uint16_t)(index+1u));
        return 0;
    }
    case 2:
        if((flags&8u)==0u || read16(b,R38_RAM(0x2716u)) || read16(b,R38_RAM(0x2718u)))return 0;
        break;
    case 3:
        if(read16(b,R38_RAM(0x2718u)))return 0;
        break;
    default: return 0; /* original 0xC61A0 BRA 0xC62E4 */
    }
    /* 0xC62A2/0xC62C8: four longword args, then 0xC5DE8. */
    args[0]=15u;args[1]=second;args[2]=15u;args[3]=first;
    st=invoke(b,f,ctx,r,0x0C5EAAu,args,4u);if(st)return st;
    args[0]=15u;args[1]=first;
    return invoke(b,f,ctx,r,0x0C5DE8u,args,2u);
}
int zt_audio_dispatch_r38(const ZTBus*b,uint32_t d0,ZTExternalAudioR38 f,
                          void*ctx,ZTAudioDispatchResultR38*r){
    if(!good(b,f,r))return -1;
    memset(r,0,sizeof(*r));return dispatch(b,d0,f,ctx,r);
}
int zt_audio_queue_r38(const ZTBus*b,uint16_t d0,ZTExternalAudioR38 f,
                       void*ctx,ZTAudioDispatchResultR38*r){
    int st;
    if(!good(b,f,r))return -1;
    write16(b,R38_RAM(0xA708u),d0);memset(r,0,sizeof(*r));
    st=dispatch(b,d0,f,ctx,r);r->used_original_entry_word=1u;return st;
}
int zt_audio_flush_r38(const ZTBus*b,ZTExternalAudioR38 f,void*ctx,
                       ZTAudioDispatchResultR38*r){
    uint8_t cls,first,second;
    uint32_t off,args[1];
    if(!good(b,f,r))return -1;
    memset(r,0,sizeof(*r));
    off=(read16(b,R38_RAM(0xA708u))&0xFFu)*3u;
    write16(b,R38_RAM(0xA708u),0u);
    cls=read8(b,R38_ROM_TABLE+off);first=read8(b,R38_ROM_TABLE+off+1u);
    second=read8(b,R38_ROM_TABLE+off+2u);
    r->sound_class=cls;r->first_arg=first;r->second_arg=second;
    if(cls==1u || cls==2u)return 0;
    /* 0xC631A/0xC6322/0xC632A: case 0 invokes; 1 and 2 skip;
     * 3 and higher fall through and invoke. */
    args[0]=first;
    return invoke(b,f,ctx,r,0x0C5D80u,args,1u);
}
