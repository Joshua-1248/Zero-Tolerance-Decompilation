/* R137: original R91 frontend control/data-transfer models, using a fake
 * ROM solely to test command structure. This does NOT render original game
 * graphics, run a VDP, or claim menu playback. No cartridge image bundled. */
#include "startup_menu_r44.h"
#include "menu_graphics_r43.h"
#include "menu_input_r43.h"
#include "zt_r41_bus.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    uint8_t ram[65536];
    uint8_t *rom;
    unsigned ctrl16, data16, ctrl32, data32;
    uint32_t first_command;
    unsigned calls, frames;
    uint32_t pcs[2048];
    uint8_t input[4];
} Rig;

static uint8_t read8(void *opaque, uint32_t a) {
    Rig *r=opaque;a&=0xffffffu;
    if(a>=0xff0000u)return r->ram[a&65535u];
    if(a<2097152u)return r->rom[a];
    return 0;
}
static uint16_t read16(void *opaque,uint32_t a){return (uint16_t)(((uint16_t)read8(opaque,a)<<8u)|read8(opaque,a+1u));}
static uint32_t read32(void *opaque,uint32_t a){return ((uint32_t)read16(opaque,a)<<16u)|read16(opaque,a+2u);}
static void write8(void *opaque,uint32_t a,uint8_t v){Rig *r=opaque;a&=0xffffffu;assert(a>=0xff0000u);r->ram[a&65535u]=v;}
static void write16(void *opaque,uint32_t a,uint16_t v){Rig *r=opaque;a&=0xffffffu;
    if(a==0xc00000u){r->data16++;return;}
    if(a==0xc00004u){r->ctrl16++;return;}
    assert(a>=0xff0000u);write8(opaque,a,(uint8_t)(v>>8u));write8(opaque,a+1u,(uint8_t)v);
}
static void write32(void *opaque,uint32_t a,uint32_t v){Rig *r=opaque;a&=0xffffffu;
    if(a==0xc00004u){if(!r->ctrl32)r->first_command=v;r->ctrl32++;return;}
    if(a==0xc00000u){r->data32++;return;}
    write16(opaque,a,(uint16_t)(v>>16u));write16(opaque,a+2u,(uint16_t)v);
}
static ZTBus make_bus(Rig*r){ZTBus b={r,read8,read16,read32,write8,write16,write32,NULL};return b;}
static void reset_rig(Rig*r){memset(r->ram,0,sizeof(r->ram));r->ctrl16=r->data16=r->ctrl32=r->data32=r->calls=r->frames=0;r->first_command=0;memset(r->input,0,sizeof(r->input));}
static void record_pc(Rig*r,uint32_t pc){assert(r->calls<2048u);r->pcs[r->calls++]=pc;}
static int startup_hook(void *opaque,const ZTBus *b,uint32_t pc,ZT44MenuRegs *regs){Rig*r=opaque;(void)regs;
    record_pc(r,pc);
    if(pc==0x079au){b->write8(b->context,zt41_addr(-32722),0u);b->write8(b->context,zt41_addr(-32718),0u);}
    return 0;
}
static int graphics_hook(void *opaque,const ZTBus *b,uint32_t pc,
                         uint32_t *a0,uint32_t *d0,uint32_t *d1,uint32_t *d2,uint32_t *d3,uint32_t *d6){
    (void)b;(void)a0;(void)d0;(void)d1;(void)d2;(void)d3;(void)d6;record_pc(opaque,pc);return 0;
}
static int selection_hook(void *opaque,const ZTBus *b,uint32_t pc,
                          uint32_t a0,uint16_t d0,uint16_t d1,uint16_t d3){
    Rig*r=opaque;(void)a0;(void)d0;(void)d1;(void)d3;record_pc(r,pc);
    if(pc==0x0804u){
        unsigned index=r->frames<4u?r->frames:3u;
        b->write8(b->context,0xff002eu,r->input[index]);
        b->write8(b->context,0xff0032u,0u);
        r->frames++;
    }
    return 0;
}
int main(void){
    Rig *r=calloc(1,sizeof(*r));
    ZTBus b;
    assert(r);r->rom=calloc(1u,2097152u);assert(r->rom);b=make_bus(r);
    /* Original R44 title/startup graphics copy; callbacks remain controlled
       stubs and cannot claim the real title or completed frame. */
    write32(r,zt41_addr(-28636),0xff2000u);
    write16(r,zt41_addr(-22742),5u);
    assert(zt44_startup_menu(&b,startup_hook,r,2u)==0);
    assert(r->calls==1038u);
    assert(r->pcs[0]==0x1a34u && r->pcs[r->calls-1u]==0x29dau);
    assert(read16(r,zt41_addr(-28630))==5u);
    assert(read32(r,zt41_addr(-32714))==zt41_addr(-31420));
    assert(r->data16>=4096u && r->ctrl32>0u && r->data32>1600u);

    /* R43 menu transfers are truly ROM-sourced, as in the original C.
       The program does not yet have a Genesis VDP compositor. */
    for(unsigned variation=0u; variation<4u; ++variation){
        reset_rig(r);
        write16(r,zt41_addr(-28578),(variation&1u)?0xffffu:0u);
        write16(r,zt41_addr(-22758),(variation&2u)?1u:0u);
        write16(r,zt41_addr(-28624),6u);
        write32(r,zt41_addr(-22754),0xff2000u);
        assert(zt43_menu_graphics_setup(&b,graphics_hook,r)==0);
        assert(r->calls==11u && r->pcs[10]==0x1d46u);
        assert(r->data16+r->ctrl16==997u);
        assert(r->ctrl32+r->data32==((variation&2u)?2285u:5413u));
        assert(read16(r,zt41_addr(-28624))==0u);
    }
    /* The original 0xC6362 is the FIVE-SLOT SELECTION CONTROLLER,
       not an invented two-button New Game/Options PC screen. */
    reset_rig(r);
    write16(r,0xff1030u,4u);
    write8(r,0xff28ecu+4u,1u);
    write8(r,0xff28ecu,1u);
    r->input[0]=1u;r->input[1]=2u;r->input[2]=128u;
    assert(zt43_menu_controller(&b,selection_hook,r,0xaa44u,3u)==0);
    assert(read16(r,0xff1030u)==4u);
    assert(r->frames==3u);
    assert(r->pcs[r->calls-1u]==0x1f866u);
    free(r->rom);free(r);
    puts("PASS original R91 Genesis startup/menu source models, four ROM graphics paths, five-slot input; NOT rendered");
    return 0;
}
