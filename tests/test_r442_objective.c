/* ROM-free source parity for native frame-head recount and radio ordering. */
#include "../src/multiplayer/zt_mp_lifecycle.h"
#include "../src/multiplayer/zt_mp_gameplay.h"
#include "../src/native_m68k_rt_r158.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
extern void module_dispatch(ZTCpu *,uint32_t,uint32_t);
static uint8_t ram[65536],ref[65536],rom[2097152],player[65536];
static unsigned word(const uint8_t*r,unsigned a){return r[a]*256u+r[a+1];}
static void put(uint8_t*r,unsigned a,unsigned v){r[a]=v>>8;r[a+1]=v;}
static unsigned writes,digits[2];
static void io(ZTCpu*c,uint32_t a,uint32_t v,unsigned n){
    if(writes==0&&a==0xc00004&&n==4&&v==0x44820003){writes++;return;}
    if(writes==0&&a==0xc00004&&n==2&&v==0x4482)return;
    if(writes==0&&a==0xc00006&&n==2&&v==3){writes++;return;}
    if(writes>=1&&writes<=2&&a==0xc00000&&n==2){digits[writes-1]=v;writes++;return;}
    FAULT(c,c->last_pc,a);
}
int main(void){
    unsigned cases=0,redraws=0;
    for(unsigned f=0;f<16;f++)for(unsigned phase=0;phase<64;phase++)for(unsigned pattern=0;pattern<8;pattern++){
        memset(ram,0,sizeof ram);put(ram,0xeb6,phase+(pattern&1?0xffc0:0));put(ram,0x272a,f);put(ram,0x272e,77);put(ram,0x2730,pattern==1?0:50);put(ram,0x90e,pattern==0?16:pattern);
        if(pattern==7)put(ram,0x272c,225);
        ZtMpActorLife life={0};assert(zt_mp_pool_refresh(ram,&life));
        if(pattern>=2){for(unsigned j=0;j<5;j++){unsigned slot;uint64_t gen;assert(zt_mp_pool_allocate(ram,&life,&slot,&gen)==1);unsigned a=0x11e8+76*slot;put(ram,a+4,j==0?0x14:j==1?0x94:j==2?0x10:j==3?0x04:0x14);ram[a+50]=(uint8_t)(j==4?(f+1)%16:f);assert(zt_mp_pool_refresh(ram,&life));}}
        for(unsigned j=0;j<256;j++)ram[0x7bc6+j]=(uint8_t)j;
        /* Each type byte, including the inclusive endpoints and exclusions. */
        unsigned tiles=pattern==3?256:pattern==4?1024:pattern==5?8:0;
        for(unsigned j=0;j<tiles;j++)ram[0x7cd6+1024*f+j]=(uint8_t)(pattern==4?41:pattern==5?100+j:j);
        memcpy(ref,ram,sizeof ram);writes=0;
        if(!word(ref,0x272c)&&!(word(ref,0xeb6)&63)){
            ZTCpu c={0};c.ram=ref;c.rom=rom;c.rom_len=sizeof rom;c.a[6]=0xff8000;c.a[7]=0xffef00;c.irq_at=INT64_MAX;c.step_limit=50000;c.io_write=io;
            module_dispatch(&c,0x57e0c,0);if(c.fault)fprintf(stderr,"fault %x info %x sp %x writes %u f %u p %u\n",c.fault_pc,c.fault_info,c.a[7],writes,f,pattern);assert(!c.fault&&c.a[7]==0xffef04);
            if(writes){assert(writes==3&&digits[0]==0xe58e + word(ref,0x272e)/10&&digits[1]==0xe58e + word(ref,0x272e)%10);redraws++;}
        }
        assert(zt_mp_objective_periodic_scratch(ram,&life));
        assert(!memcmp(ram+0x272c,ref+0x272c,6));assert(!memcmp(ram+0x8ce,ref+0x8ce,66));cases++;
    }
    printf("PASS %u periodic gate/recount/queue comparisons; %u native HUD redraws\n",cases,redraws);
    memset(ram,0,sizeof ram);memset(player,0,sizeof player);ZtMpActorLife life={0};assert(zt_mp_pool_refresh(ram,&life));ZtMpCombatMember roster[36]={0};roster[0].ram=player;roster[0].alive=1;
    assert(zt_mp_objective_periodic_scratch(ram,&life));assert(word(ram,0x272c)==225);assert(zt_mp_objective_complete_scratch(ram,1,roster,0));assert(zt_mp_objective_reminder_scratch(ram,1,roster));assert(word(ram,0x272c)==224&&word(player,0x90e)==1&&word(player,0x8ce)==1&&word(player,0x8d0)==0xe7b8);
    memset(rom+0x1e7b8,32,36);put(rom,0x1e04c,0xe573);uint16_t panel[36]={0};unsigned valid=0;assert(zt_mp_radio_tick(player,rom,sizeof rom,panel,&valid)&&valid&&!word(player,0x90e));
    memset(ram,0,sizeof ram);put(ram,0x90e,17);put(ram,0x272e,77);assert(!zt_mp_objective_periodic_scratch(ram,&life)&&word(ram,0x272e)==77&&!word(ram,0x272c));
    puts("PASS same-frame completion notice and invalid queue rejection");return 0;
}
