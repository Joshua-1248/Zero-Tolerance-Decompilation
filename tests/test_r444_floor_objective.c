/* Original $B900/$B906 objective progression and private checkpoint scope.
 * ROM bytes are synthetic divisors, password permutation and alphabet. */
#include "../new/multiplayer/zt_mp_combat.h"
#include "../src/native_m68k_rt_r158.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
extern void module_dispatch(ZTCpu *,uint32_t,uint32_t);
static uint8_t world[65536],original[65536],member[3][65536],expected[3][65536],ref[65536],rom[2097152];
static unsigned word(const uint8_t*r,unsigned a){return r[a]*256u+r[a+1];}
static void put(uint8_t*r,unsigned a,unsigned v){r[a]=v>>8;r[a+1]=v;}
static uint32_t io_read(ZTCpu*c,uint32_t a,unsigned n){(void)c;(void)a;(void)n;return 0;}
static void io_write(ZTCpu*c,uint32_t a,uint32_t v,unsigned n){(void)c;(void)a;(void)v;(void)n;}
static void native(unsigned index){
    ZTCpu c={0};c.ram=ref;c.rom=rom;c.rom_len=sizeof rom;c.a[6]=0xff8000;c.a[7]=0xffef00;c.irq_at=INT64_MAX;c.step_limit=100000;c.io_read=io_read;c.io_write=io_write;
    module_dispatch(&c,0x57e0c,0);assert(!c.fault&&c.a[7]==0xffef04);
    if(index<15){c.a[7]=0xffef00;module_dispatch(&c,0x57ec4,0);if(c.fault)fprintf(stderr,"native fault %x %x\n",c.fault_pc,c.fault_info);assert(!c.fault&&c.a[7]==0xffef04);}
}
int main(void){
    for(unsigned i=0;i<56;i++)rom[0x5862a+i]=(uint8_t)i;
    for(unsigned i=0;i<32;i++)rom[0x585ea+i]=(uint8_t)('A'+i);
    for(unsigned i=1;i<=14;i++)put(rom,0x11240+2*i,8+i);
    ZtMpCombatMember roster[ZT_MP_ACTORS]={0};
    for(unsigned i=0;i<3;i++){roster[i].ram=member[i];roster[i].alive=i<2;}
    unsigned cases=0,advanced=0,private_codes=0;
    for(unsigned f=0;f<16;f++)for(unsigned latch=0;latch<2;latch++)for(unsigned old=0;old<2;old++)for(unsigned next=0;next<2;next++)for(unsigned n=0;n<=16;n++){
        memset(world,0,sizeof world);world[0x28fc]=35;world[0x271d]=2;put(world,0x272a,f);put(world,0x272c,latch?104:0);put(world,0x272e,77);put(world,0x2730,91);world[0x7bc7]=41;
        if(old)world[0x7cd6+1024*f]=1;
        if(next&&f<15)world[0x7cd6+1024*(f+1)]=1;
        memset(world+0x273c,0x6d,16*9);put(world,0x90e,7);memcpy(original,world,sizeof world);
        unsigned record=0x273c+9*f;
        for(unsigned i=0;i<3;i++){
            memset(member[i],0x5a,sizeof member[i]);member[i][0x28fc]=35;put(member[i],0x90e,i?n:16-n);put(member[i],0xde4,50+50*i);
            for(unsigned j=0;j<5;j++){member[i][0x28ec+j]=(uint8_t)(i+j);put(member[i],0x1036+4*j,j+1+i);put(member[i],0x1038+4*j,10+i*20+j);}
            memcpy(expected[i],member[i],65536);
            if(i==2)continue;
            memcpy(ref,original,65536);memcpy(ref+0x8ce,member[i]+0x8ce,66);memcpy(ref+0xde4,member[i]+0xde4,2);memcpy(ref+0x1036,member[i]+0x1036,20);memcpy(ref+0x28ec,member[i]+0x28ec,5);
            native(f);
            memcpy(expected[i]+0x8ce,ref+0x8ce,66);
            unsigned should_advance=f<15&&(latch||!old);assert(word(ref,0x272a)==f+should_advance);
            if(should_advance)memcpy(expected[i]+record,ref+record,9);
            if(!i){memcpy(world+0x272a,ref+0x272a,8);advanced+=should_advance;}else assert(!memcmp(world+0x272a,ref+0x272a,8));
        }
        uint8_t obj[8];memcpy(obj,world+0x272a,8);memcpy(world,original,65536);
        assert(zt_mp_floor_objective_scratch(world,7,roster,rom,sizeof rom));
        memcpy(original+0x272a,obj,8);assert(!memcmp(world,original,65536));
        for(unsigned i=0;i<3;i++)assert(!memcmp(member[i],expected[i],65536));
        if(word(world,0x272a)!=f){assert(memcmp(member[0]+record,member[1]+record,9));private_codes++;}
        cases++;
    }
    /* Failure at the second destination must publish neither the first nor world. */
    put(world,0x272a,0);put(world,0x272c,225);put(member[0],0x90e,0);put(member[1],0x90e,17);
    memcpy(original,world,65536);memcpy(expected,member,sizeof member);
    assert(!zt_mp_floor_objective_scratch(world,7,roster,rom,sizeof rom));assert(!memcmp(world,original,65536)&&!memcmp(member,expected,sizeof member));
    puts("PASS malformed second queue rollback");
    printf("PASS %u world cases, %u native advancements, %u distinct private checkpoint pairs; final floor bounded, defeated member unchanged\n",cases,advanced,private_codes);return 0;
}
