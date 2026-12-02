#include "native_original_menu_selection.h"
#include <stddef.h>
#include <stdint.h>

#define RAM_FRAME 0xFF0000u
#define MENU_TEXT (RAM_FRAME + (uint16_t)-28678)
#define MENU_LAST (RAM_FRAME + (uint16_t)-22742)
#define MENU_WORLD (RAM_FRAME + (uint16_t)-22756)
#define MENU_SPECIAL (RAM_FRAME + (uint16_t)-22734)
#define MENU_COMPLETED (RAM_FRAME + (uint16_t)-22740)
#define MENU_NAME (RAM_FRAME + (uint16_t)-22724)
#define CHAR_TABLE 0x00057BC2u
#define ENTRY_TABLE 0x000576AAu
#define RETAIL_END 0x00200000u
#define MENU_CAPACITY 128u
#define VDP_CONTROL 0xC00004u
#define VDP_DATA 0xC00000u

static uint16_t read16(const ZTBus *bus, uint32_t a) {
    return bus->read16(bus->context,a);
}
static uint8_t read8(const ZTBus *bus, uint32_t a) {
    return bus->read8(bus->context,a);
}
static uint32_t vdp_command(uint16_t a) {
    return ((uint32_t)(0x4000u | (a & 0x3FFFu)) << 16u) | (a >> 14u);
}
static void clear_row(const ZTBus *bus, uint16_t location) {
    /* $575EE: MOVEQ #0,D7; DBF 64 longwords to VDP data port. */
    bus->write32(bus->context,VDP_CONTROL,vdp_command(location));
    for(unsigned i=0;i<64u;++i)bus->write32(bus->context,VDP_DATA,0u);
}

/* $5761E: (world*16+selection)*25 indexed ROM record; then the original
 * 9-byte player field + 4 spaces, or 13-byte fixed completion message. */
static int format_line(const ZTBus *bus, uint16_t selection, uint8_t out[MENU_CAPACITY],
                       unsigned *len) {
    uint16_t world=read16(bus,MENU_WORLD);
    uint16_t last=read16(bus,MENU_LAST);
    uint16_t row=(uint16_t)(selection + (uint16_t)(world<<4u));
    uint16_t offset=(uint16_t)((uint32_t)row*25u);
    int32_t pos=(int32_t)ENTRY_TABLE+(int16_t)offset;
    unsigned n=0;
    if(pos<0 || (uint32_t)pos+25u>RETAIL_END)return -1;
    for(unsigned i=0;i<25u;++i) {
        uint8_t b=read8(bus,(uint32_t)pos+i);
        if(!b)break;
        if(n>=MENU_CAPACITY-1u)return -1;
        out[n++]=b;
    }
    if(selection!=last) {
        for(unsigned i=0;i<9u;++i)out[n++]=read8(bus,MENU_NAME+(uint32_t)((uint16_t)(selection*9u)+i));
        for(unsigned i=0;i<4u;++i)out[n++]=(uint8_t)' ';
    }else {
        uint32_t msg=read16(bus,MENU_COMPLETED) ? 0x0005769Du : 0x00057690u;
        for(unsigned i=0;i<13u;++i)out[n++]=read8(bus,msg+i);
    }
    if(n>=MENU_CAPACITY)return -1;
    out[n]=0;
    *len=0;
    while(*len<n && out[*len]!=0u)(*len)++;
    return 0;
}

/* $057D2E: 128 blank tile words at location, centered upper+lower font rows.
 * The original 68000 has no exception handling for uninitialized strings;
 * the native boundary rejects impossible input before writing to the VDP. */
/* Original $057B5A special first-row text when FF A732 is nonzero. */
static int format_special(const ZTBus *bus,uint8_t out[MENU_CAPACITY],unsigned *len){
    uint32_t msg=read16(bus,MENU_WORLD)==1u ? 0x00057B90u : 0x00057BA9u;
    unsigned n=0;
    for(unsigned i=0;i<32u;++i){
        uint8_t b=read8(bus,msg+i);
        if(!b)break;
        if(n>=MENU_CAPACITY-14u)return -1;
        out[n++]=b;
    }
    for(unsigned i=0;i<9u;++i)out[n++]=read8(bus,MENU_SPECIAL+i);
    for(unsigned i=0;i<4u;++i)out[n++]=(uint8_t)' ';
    out[n]=0;
    *len=0;
    while(*len<n && out[*len]!=0u)(*len)++;
    return 0;
}
static int emit_text(const ZTBus *bus, uint16_t location,
                     const uint8_t line[MENU_CAPACITY], unsigned len,
                     uint32_t *last_command) {
    uint16_t start;
    if(len>40u)return -1; /* (20-len/2)*2 must be nonnegative */
    for(unsigned i=0;i<len;++i)
        if(line[i]<0x20u || (uint32_t)CHAR_TABLE+4u*(line[i]-0x20u)+3u>=RETAIL_END)
            return -1;
    start=(uint16_t)(location + (uint16_t)((20u-(len/2u))*2u));
    bus->write32(bus->context,VDP_CONTROL,vdp_command(location));
    for(unsigned i=0;i<128u;++i)bus->write16(bus->context,VDP_DATA,0x8000u);
    for(unsigned pass=0;pass<2u;++pass) {
        uint32_t command=vdp_command((uint16_t)(start+pass*0x80u));
        bus->write32(bus->context,VDP_CONTROL,command);
        *last_command=command;
        for(unsigned i=0;i<len;++i) {
            uint32_t glyph=CHAR_TABLE+4u*(line[i]-0x20u)+pass*2u;
            bus->write16(bus->context,VDP_DATA,read16(bus,glyph));
        }
    }
    return 0;
}

int zt_native_menu_selection_5755e(const ZTBus *bus, ZT44MenuRegs *r) {
    uint16_t original, upper, middle, lower, max_index, last_d2=0;
    uint32_t last_cmd=0;
    uint8_t text[3][MENU_CAPACITY];
    unsigned lengths[3]={0,0,0};
    unsigned needs[3]={0,0,0};
    uint16_t positions[3]={0xE080u,0xE180u,0xE280u};
    if(!bus||!r||!bus->read8||!bus->read16||!bus->write16||!bus->write32)
        return -1;
    original=(uint16_t)r->d1;
    max_index=read16(bus,MENU_LAST);
    if(original>max_index)return -3;
    upper=(uint16_t)(original-1u);
    middle=original;
    lower=(uint16_t)(original+1u);
    if((int16_t)upper>=0)needs[0]=1u;
    else if(read8(bus,MENU_SPECIAL))needs[0]=2u; /* $057B5A pending */
    needs[1]=1u;
    if(lower<=max_index)needs[2]=1u;
    for(unsigned i=0;i<3u;++i)if(needs[i]) {
        uint16_t selected = i==0u ? upper : i==1u ? middle : lower;
        int formatted=needs[i]==2u ? format_special(bus,text[i],&lengths[i]) :
                       format_line(bus,selected,text[i],&lengths[i]);
        if(formatted!=0 || lengths[i]>40u)return -3;
        for(unsigned j=0;j<lengths[i];++j)if(text[i][j]<0x20u)return -3;
    }
    /* Three spans retain original order; unselected ones are clear-only. */
    for(unsigned i=0;i<3u;++i) {
        if(needs[i]) {
            /* $5761E writes the line to $FF8FFA, then $57D2E draws it. */
            for(unsigned j=0;j<lengths[i];++j)
                bus->write8(bus->context,MENU_TEXT+j,text[i][j]);
            bus->write8(bus->context,MENU_TEXT+lengths[i],0u);
            if(emit_text(bus,positions[i],text[i],lengths[i],&last_cmd)!=0)return -4;
            last_d2=needs[i]==2u ? 0xFFFFu :
                    ((i==0u?upper:i==1u?middle:lower)==max_index ?
                     (i==0u?upper:i==1u?middle:lower) : 0xFFFFu);
            r->d0 &= 0xFFFF0000u; /* $57D2E last MOVE.B reads NUL. */
            r->d1=last_cmd;
            r->d2=(r->d2&0xFFFF0000u)|last_d2;
            r->d7=(r->d7&0xFFFF0000u)|0xFFFFu;
            r->a1=0x00057BC4u;
        } else {
            clear_row(bus,positions[i]);
            r->d0=(r->d0&0xFFFF0000u)|0xFFFFu;
            r->d1=(vdp_command(positions[i])&0xFFFF0000u)|
                   ((r->d1+1u)&0xFFFFu);
            r->d7=0u;
        }
    }
    r->a0=needs[2] ? MENU_TEXT+lengths[2]+1u : MENU_TEXT;
    if(needs[2])r->d1=last_cmd;
    else r->d1=(r->d1&0xFFFF0000u)|lower;
    return 0;
}
