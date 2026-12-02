/* R141 ROM-independent original-menu text and VDP-write fixture.
 * These tests do not claim complete 68000 register or renderer parity. */
#include "native_original_menu_selection.h"
#include "native_menu_vdp.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {uint8_t *rom;uint8_t ram[65536];ZTNativeMenuVDP vdp;unsigned commands;unsigned text_writes;} Fake;
static uint8_t r8(void *p,uint32_t a){Fake*f=p;return a<0x200000u?f->rom[a]:f->ram[a&65535u];}
static uint16_t r16(void*p,uint32_t a){return (uint16_t)(((uint16_t)r8(p,a)<<8u)|r8(p,a+1u));}
static uint32_t r32(void*p,uint32_t a){return ((uint32_t)r16(p,a)<<16u)|r16(p,a+2u);}
static void w8(void*p,uint32_t a,uint8_t v){Fake*f=p; if(a>=0xff8ffau&&a<0xff907au)++f->text_writes;f->ram[a&65535u]=v;}
static void w16(void*p,uint32_t a,uint16_t v){Fake*f=p;if(a==0xc00004u)zt_native_menu_vdp_control(&f->vdp,v);else if(a==0xc00000u)zt_native_menu_vdp_data_write(&f->vdp,v);else{w8(p,a,(uint8_t)(v>>8u));w8(p,a+1u,(uint8_t)v);}}
static void w32(void*p,uint32_t a,uint32_t v){Fake*f=p;if(a==0xc00004u || a==0xc00000u){if(a==0xc00004u)++f->commands;zt_native_menu_vdp_write32(&f->vdp,a,v);}else{w16(p,a,(uint16_t)(v>>16u));w16(p,a+2u,(uint16_t)v);}}
static void set16(Fake *f,uint32_t a,uint16_t v){f->ram[a&65535u]=(uint8_t)(v>>8u);f->ram[(a+1u)&65535u]=(uint8_t)v;}
int main(void){
    Fake*f=calloc(1,sizeof(*f));ZTBus b;ZT44MenuRegs r={0},before;
    const char *entries[]={"SLOT ZERO", "SLOT ONE", "SLOT TWO"};
    assert(f);f->rom=calloc(1,0x200000u);assert(f->rom);
    b=(ZTBus){f,r8,r16,r32,w8,w16,w32,NULL};
    for(unsigned i=0;i<3u;i++)memcpy(f->rom+0x576aau+i*25u,entries[i],strlen(entries[i]));
    memcpy(f->rom+0x57690u,"NOT SECURED  ",13u);
    memcpy(f->rom+0x5769du,"**SECURED**  ",13u);
    for(unsigned c=0;c<96u;c++){
        f->rom[0x57bc2u+c*4u]=(uint8_t)c;
        f->rom[0x57bc2u+c*4u+1u]=(uint8_t)(c+1u);
        f->rom[0x57bc2u+c*4u+2u]=(uint8_t)(c+2u);
        f->rom[0x57bc2u+c*4u+3u]=(uint8_t)(c+3u);
    }
    set16(f,0xffa72au,2u);set16(f,0xffa71cu,0u);
    memcpy(f->ram+0xa73cu,"PLAYERONE",9u);
    r.d1=1u;assert(zt_native_menu_selection_5755e(&b,&r)==0);
    assert(f->commands==9u); /* three rows of clear+2 glyph passes */
    assert(f->text_writes>0u);assert(f->vdp.transfers>0u);
    assert(memcmp(f->ram+0x8ffau,"SLOT TWO",8u)==0);
    assert(f->vdp.unsupported_commands==0u);
    /* Missing top row: original $575EE clears 128 tile words. */
    memset(f->ram,0,sizeof(f->ram));zt_native_menu_vdp_reset(&f->vdp);
    f->commands=0;set16(f,0xffa72au,2u);r.d1=0u;
    assert(zt_native_menu_selection_5755e(&b,&r)==0);
    assert(f->commands==7u); /* clear-only + full center + full bottom */
    /* Original $57B5A special negative-index branch (source from ROM). */
    memcpy(f->ram+0xa732u,"SPECIAL01",9u);before=r;r.d1=0;
    unsigned old_commands=f->commands, old_text=f->text_writes;
    memcpy(f->rom+0x57ba9u,"HIGH RISE",10u);
    assert(zt_native_menu_selection_5755e(&b,&r)==0);
    assert(f->commands>old_commands && f->text_writes>old_text);
    old_commands=f->commands;old_text=f->text_writes;
    /* Invalid selection must reject transactionally. */
    f->ram[0xa732u]=0;r.d1=0x7fffu;
    before=r;
    assert(zt_native_menu_selection_5755e(&b,&r)==-3);
    assert(memcmp(&before,&r,sizeof(r))==0);
    assert(f->commands==old_commands && f->text_writes==old_text);
    free(f->rom);free(f);
    puts("PASS R141 original menu selection formatter/font tile writes, 3 rows, clip/rollback");
    return 0;
}
