/* Original frame-head objective reminder and native queue capacity. */
#include "../src/multiplayer/zt_mp_lifecycle.h"
#include "../src/multiplayer/zt_mp_gameplay.h"
#include "../src/native_m68k_rt_r158.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
extern void module_dispatch(ZTCpu *,uint32_t,uint32_t);
static uint8_t world[65536],player[4][65536],ref[65536],rom[2097152];
static ZtMpCombatMember roster[ZT_MP_ACTORS];
static unsigned word(const uint8_t *r,unsigned a){return 256u*r[a]+r[a+1];}
static void put(uint8_t *r,unsigned a,unsigned v){r[a]=v>>8;r[a+1]=v;}
static unsigned lng(const uint8_t *r,unsigned a){return word(r,a)*65536u+word(r,a+2);}
static void stop(ZTCpu *c){if(c->last_pc==0x1e12a)FAULT(c,c->last_pc,0x441);}
static void native(unsigned timer,unsigned count){
    memcpy(ref,player[0],sizeof ref);put(ref,0x272c,timer);put(ref,0x90e,count);
    ZTCpu c={0};c.ram=ref;c.rom=rom;c.rom_len=sizeof rom;c.a[6]=0xff8000;c.a[7]=0xfff000;c.irq_at=INT64_MAX;c.step_limit=1000;c.raster_hook=stop;
    module_dispatch(&c,0x1e0fa,0);assert(c.fault_info==0x441&&c.fault_pc==0x1e12a);
}
int main(void){
    for(unsigned i=0;i<4;i++){roster[i].ram=player[i];roster[i].alive=1;}
    unsigned cases=0;
    for(unsigned timer=0;timer<=65535;timer++){
        /* Every 16-bit timer value, all queue lengths on the reachable range. */
        unsigned max=timer<=225?16:0;
        for(unsigned n=0;n<=max;n++){
            put(world,0x272c,timer);memset(player[0]+0x8ce,0x5a,64);put(player[0],0x90e,n);
            native(timer,n);
            assert(zt_mp_objective_reminder_scratch(world,1,roster));
            assert(word(world,0x272c)==word(ref,0x272c));assert(!memcmp(player[0]+0x8ce,ref+0x8ce,66));cases++;
        }
    }
    printf("PASS %u original $1E0FA prefix and queue-capacity comparisons\n",cases);
    /* One timer advance, two living recipients, one dead, one out of world. */
    memset(player,0,sizeof player);memset(world,0,sizeof world);roster[2].alive=0;put(player[1],0x90e,16);player[3][0x28fc]=1;
    put(world,0x272c,105);assert(zt_mp_objective_reminder_scratch(world,7,roster));assert(word(world,0x272c)==104);assert(word(player[0],0x90e)==1&&lng(player[0],0x8ce)==0x1e7ea);assert(word(player[1],0x90e)==16&&word(player[2],0x90e)==0&&word(player[3],0x90e)==0);
    put(player[1],0x90e,0);put(world,0x272c,1);assert(zt_mp_objective_reminder_scratch(world,7,roster));assert(word(world,0x272c)==225);assert(word(player[0],0x90e)==2&&lng(player[0],0x8d2)==0x1e64c&&word(player[1],0x90e)==1);
    assert(zt_mp_objective_complete_scratch(world,7,roster,104));assert(word(player[0],0x90e)==2);assert(zt_mp_objective_complete_scratch(world,7,roster,0));assert(word(player[0],0x90e)==3&&lng(player[0],0x8d6)==0x1e7b8);assert(word(player[1],0x90e)==2&&lng(player[1],0x8d2)==0x1e7b8);
    put(world,0x272c,105);put(player[1],0x90e,17);assert(!zt_mp_objective_reminder_scratch(world,7,roster));assert(word(world,0x272c)==105&&word(player[0],0x90e)==3);
    assert(!zt_mp_objective_reminder_scratch(world,15,roster));assert(word(world,0x272c)==105);
    puts("PASS shared clock, private queue isolation, full queue, completion edge and invalid-destination rejection");
    /* Native text queue consumes the scheduled message in the same frame. */
    memset(player[0],0,65536);put(world,0x272c,105);memset(rom+0x1e7ea,32,36);put(rom,0x1e04c,0xe573);uint16_t panel[36]={0};unsigned valid=0;
    assert(zt_mp_objective_reminder_scratch(world,1,roster));assert(zt_mp_radio_tick(player[0],rom,sizeof rom,panel,&valid));assert(valid&&word(player[0],0x90e)==0&&word(player[0],0x910)==20);for(unsigned i=0;i<36;i++)assert(panel[i]==0xe573);
    puts("PASS same-frame original radio display after reminder scheduling");return 0;
}
