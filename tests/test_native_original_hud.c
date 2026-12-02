/* R142: ROM-independent tests of original $00D98E status tiles.
 * Entirely synthetic ROM table; no Sega cartridge bytes distributed. */
#include "native_original_hud_d98e.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define ROM_BYTES 0x200000u
#define TABLE_BASE 0x16E618u
#define VDP_DATA 0xC00000u
#define VDP_CTRL 0xC00004u
#define STATUS 0xFF0DE4u
#define BUSY 0xFF0002u

typedef struct {uint32_t addr,val;unsigned size;} Event;
typedef struct {
    uint8_t *rom;
    uint8_t ram[65536];
    Event events[32];
    unsigned count,clamps;
    uint16_t name;
} Fixture;
static uint8_t rd8(void *v,uint32_t a) {
    Fixture *f=v;
    return a<ROM_BYTES?f->rom[a]:f->ram[a&65535u];
}
static uint16_t rd16(void *v,uint32_t a) {
    Fixture *f=v;
    if(a==VDP_DATA) return f->name;
    return (uint16_t)((uint16_t)rd8(v,a)<<8u|rd8(v,a+1u));
}
static uint32_t rd32(void *v,uint32_t a) {
    return (uint32_t)rd16(v,a)<<16u|rd16(v,a+2u);
}
static void wr8(void *v,uint32_t a,uint8_t n) {
    Fixture*f=v; f->ram[a&65535u]=n;
}
static void wr16(void *v,uint32_t a,uint16_t n) {
    Fixture*f=v;
    if(a==STATUS) ++f->clamps;
    if(a==VDP_DATA||a==VDP_CTRL) {
        assert(f->count<32u);
        f->events[f->count++]=(Event){a,n,2u};
    } else {wr8(v,a,(uint8_t)(n>>8u));wr8(v,a+1u,(uint8_t)n);}
}
static void wr32(void *v,uint32_t a,uint32_t n) {
    Fixture*f=v;
    if(a==VDP_DATA||a==VDP_CTRL){
        assert(f->count<32u);
        f->events[f->count++]=(Event){a,n,4u};
    } else {wr16(v,a,(uint16_t)(n>>16u));wr16(v,a+2u,(uint16_t)n);}
}
static void set16(Fixture *f,uint32_t a,uint16_t n){
    f->ram[a&65535u]=(uint8_t)(n>>8u);
    f->ram[(a+1u)&65535u]=(uint8_t)n;
}
static uint32_t sample(unsigned i){return 0x10203040u^(0x0103070bu*i);}
static uint32_t mask_for(unsigned n){
    if(n>80u)return 0x77777777u;
    if(n>60u)return 0x76767676u;
    if(n>40u)return 0x66666666u;
    if(n>20u)return 0x65656565u;
    return 0x55555555u;
}
static void run(Fixture *f,int input,uint16_t name){
    const ZTBus bus={f,rd8,rd16,rd32,wr8,wr16,wr32,NULL};
    unsigned level,quotient;
    uint32_t mask,ror,cmd;
    int expected=input;
    if(expected<0)expected=0;
    if(expected>100)expected=100;
    memset(f->ram,0,sizeof(f->ram));
    set16(f,STATUS,(uint16_t)input);
    f->count=f->clamps=0; f->name=name;
    assert(zt_native_original_hud_d98e(&bus)==0);
    assert(rd16(f,STATUS)==(uint16_t)expected);
    assert(f->clamps==(unsigned)(input<0||input>100));
    assert(f->count==18u);
    assert(f->events[0].addr==VDP_CTRL && f->events[0].size==4u && f->events[0].val==0x04CA0003u);
    level=(name&0x7ffu)<<5u;
    cmd=((uint32_t)(0x4000u|(level&0x3fffu))<<16u)|(level>>14u);
    assert(f->events[1].addr==VDP_CTRL && f->events[1].size==4u && f->events[1].val==cmd);
    quotient=expected==0?0u:(unsigned)expected-1u;
    mask=mask_for(quotient);
    ror=(mask>>4u)|(mask<<28u);
    for(unsigned pass=0;pass<2u;pass++){
        unsigned digit=pass==0?quotient/10u:quotient%10u;
        for(unsigned i=0;i<8u;i++){
            Event e=f->events[2u+pass*8u+i];
            uint32_t want=sample(digit*8u+i)|((i&1u)?ror:mask);
            assert(e.addr==VDP_DATA && e.size==4u && e.val==want);
        }
    }
}
int main(void){
    static const int values[]={-32768,-999,-1,0,1,2,9,10,11,19,20,21,39,40,41,59,60,61,79,80,81,98,99,100,101,32767};
    static const uint16_t names[]={0x0000u,0x0456u,0x07ffu,0x0fffu};
    Fixture*f=calloc(1,sizeof(*f));
    unsigned cases=0;
    assert(f);f->rom=calloc(1,ROM_BYTES);assert(f->rom);
    for(unsigned i=0;i<80u;i++){
        uint32_t n=sample(i);
        f->rom[TABLE_BASE+i*4u]=(uint8_t)(n>>24u);
        f->rom[TABLE_BASE+i*4u+1u]=(uint8_t)(n>>16u);
        f->rom[TABLE_BASE+i*4u+2u]=(uint8_t)(n>>8u);
        f->rom[TABLE_BASE+i*4u+3u]=(uint8_t)n;
    }
    for(unsigned a=0;a<sizeof(values)/sizeof(values[0]);a++)
    for(unsigned b=0;b<sizeof(names)/sizeof(names[0]);b++){
        run(f,values[a],names[b]);
        ++cases;
    }
    {
        const ZTBus bus={f,rd8,rd16,rd32,wr8,wr16,wr32,NULL};
        f->count=f->clamps=0;
        set16(f,BUSY,1u);
        assert(zt_native_original_hud_d98e(&bus)==-2);
        assert(f->count==0u&&f->clamps==0u);
        set16(f,BUSY,0u);
    }
    assert(zt_native_original_hud_d98e(NULL)==-1);
    free(f->rom);free(f);
    printf("PASS R142 original $D98E HUD status %u synthetic cases + busy abort\n",cases);
    return 0;
}
