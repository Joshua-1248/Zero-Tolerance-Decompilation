#include "native_campaign_postload_r152.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define RAM_BASE UINT32_C(0xff0000)
#define RECORD_MAX 2450u
typedef struct {uint32_t address,value;unsigned size;} Write;
typedef struct {uint8_t ram[65536];Write writes[RECORD_MAX];unsigned count;} Mem;
static uint8_t rd8(void*ctx,uint32_t addr){
    Mem*m=(Mem*)ctx;assert(addr>=RAM_BASE && addr<=0xffffffu);
    return m->ram[addr&0xffffu];
}
static uint16_t rd16(void*ctx,uint32_t addr){
    return (uint16_t)((uint16_t)rd8(ctx,addr)<<8u|rd8(ctx,addr+1u));
}
static void wr16(void*ctx,uint32_t addr,uint16_t value){
    Mem*m=(Mem*)ctx;
    assert(addr>=RAM_BASE && addr<0xffffffu && !(addr&1u));
    assert(m->count<RECORD_MAX);
    m->writes[m->count++]=(Write){addr,value,2u};
    m->ram[addr&0xffffu]=(uint8_t)(value>>8u);
    m->ram[(addr+1u)&0xffffu]=(uint8_t)value;
}
static void wr32(void*ctx,uint32_t addr,uint32_t value){
    Mem*m=(Mem*)ctx;
    assert(addr>=RAM_BASE && addr<=0xfffffcu && !(addr&1u));
    assert(m->count<RECORD_MAX);
    m->writes[m->count++]=(Write){addr,value,4u};
    m->ram[addr&0xffffu]=(uint8_t)(value>>24u);
    m->ram[(addr+1u)&0xffffu]=(uint8_t)(value>>16u);
    m->ram[(addr+2u)&0xffffu]=(uint8_t)(value>>8u);
    m->ram[(addr+3u)&0xffffu]=(uint8_t)value;
}
static void seed(Mem*m,unsigned level,unsigned selector){
    memset(m,0xa5,sizeof(*m));
    m->count=0u;
    m->ram[0x1028u]=(uint8_t)(level>>8u);
    m->ram[0x1029u]=(uint8_t)level;
    m->ram[0x0e04u]=(uint8_t)(selector>>8u);
    m->ram[0x0e05u]=(uint8_t)selector;
}
static ZTBus bus(Mem*m){
    ZTBus b={0}; b.context=m;b.read8=rd8;b.read16=rd16;
    b.write16=wr16;b.write32=wr32;return b;
}
static void expect(const Write*w,uint32_t address,uint32_t value,unsigned size){
    assert(w->address==address && w->value==value && w->size==size);
}
int main(void){
    uint8_t rom[65536]={0};
    Mem a;
    ZTGridR6 grid;
    unsigned count=0u;
    for(unsigned level=0u;level<16u;level++){
        for(unsigned selector=0u;selector<48u;selector++){
            size_t table=0x8124u+(selector<<2u);
            uint16_t x=(uint16_t)(0x1000u+selector),y=(uint16_t)(0xf000u+selector);
            rom[table]=(uint8_t)(x>>8u);rom[table+1u]=(uint8_t)x;
            rom[table+2u]=(uint8_t)(y>>8u);rom[table+3u]=(uint8_t)y;
            seed(&a,level,selector);
            ZTBus b=bus(&a);
            assert(zt_native_campaign_postload_1256_1294_r152(rom,sizeof(rom),&b,&grid)==0);
            assert(grid.layout_selector==selector&&grid.initial_x==x&&grid.initial_y==y);
            assert(grid.level_index==level&&grid.grid_address==0xff7cd6u+level*1024u);
            assert(a.count==2442u);
            expect(&a.writes[0],0xff0e00u,x,2u);
            expect(&a.writes[1],0xff0e02u,y,2u);
            expect(&a.writes[2],0xff0e22u,0u,2u);
            expect(&a.writes[3],0xff0de0u,0u,2u);
            expect(&a.writes[4],0xff0ddeu,0u,2u);
            expect(&a.writes[5],0xff2726u,0u,2u);
            expect(&a.writes[6],0xff1024u,grid.grid_address,4u);
            for(unsigned n=0u;n<0x980u;n++)
                expect(&a.writes[7u+n],0xff11e8u+2u*n,0u,2u);
            expect(&a.writes[2439],0xff24e8u,0u,2u);
            expect(&a.writes[2440],0xff24eau,0u,4u);
            expect(&a.writes[2441],0xff0ff6u,0u,2u);
            for(unsigned n=0x11e8u;n<0x24eeu;n++)assert(a.ram[n]==0u);
            assert(a.ram[0x11e7u]==0xa5u && a.ram[0x24eeu]==0xa5u);
            assert(rd16(&a,0x0ff6u+RAM_BASE)==0u);
            assert(rd16(&a,0xff0e04u)==selector); /* original direction preserved */
            count++;
        }
    }
    /* Table bounds rejected before any bus writes, original input untouched. */
    seed(&a,0u,0u);
    {ZTBus b=bus(&a);ZTGridR6 before={1u,2u,3u,4u,5u};
     grid=before;
     assert(zt_native_campaign_postload_1256_1294_r152(rom,0x100u,&b,&grid)==-2);
     assert(a.count==0u && memcmp(&grid,&before,sizeof(grid))==0);
     a.ram[0x1028u]=0x00u;a.ram[0x1029u]=0x20u;
     assert(zt_native_campaign_postload_1256_1294_r152(rom,sizeof(rom),&b,&grid)==-3);
     assert(a.count==0u && memcmp(&grid,&before,sizeof(grid))==0);
    }
    /* Original $1E0DE reset independently validated; not called early. */
    seed(&a,0u,0u);
    {ZTBus b=bus(&a);
     assert(zt_native_campaign_anim_queue_reset_e0de_r152(&b)==0);
     assert(a.count==6u);
     expect(&a.writes[0],0xff090eu,0u,2u);
     expect(&a.writes[1],0xff0910u,0u,2u);
     expect(&a.writes[2],0xff088cu,0xffffu,2u);
     expect(&a.writes[3],0xff08ccu,0u,2u);
     expect(&a.writes[4],0xff2716u,0u,2u);
     expect(&a.writes[5],0xff2718u,0u,2u);
    }
    printf("PASS R152 original $1256-$1294 postload, $133A4 priority/actor reset, and $1E0DE queue reset: %u synthetic scenarios\n",count);
    return 0;
}
