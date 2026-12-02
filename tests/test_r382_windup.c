#define main r374_main_unused
#include "test_r374_pickups.c"
#undef main
#include "../new/multiplayer/zt_mp_actor_pool.h"
extern void f_0131E8(ZTCpu *);
extern void f_01A92A(ZTCpu *);
static uint8_t ref[65536],before[65536];
static unsigned at(unsigned i){return 0x11e8u+i*76u;}
static uint32_t rng=0x379c1234;
static unsigned rnd(void){rng=rng*1664525u+1013904223u;return rng>>16;}
static void native_pass(void){ZTCpu c={0};c.ram=ref;c.rom=rom;c.rom_len=sizeof rom;c.a[6]=0xff8000;c.a[7]=0xfff000;c.irq_at=INT64_MAX;c.step_limit=500000;f_0131E8(&c);assert(!c.fault&&c.a[7]==0xfff004);}
static void windup(void){
    unsigned cases=0,deferrals=0,exits=0;
    for(unsigned k=0;k<4096;k++){
        memset(ram,0,sizeof ram);unsigned floor=(k/16)%16,level=(k/16)%48,mode=k%16;
        ram[0x28fc]=level;ram[0x1029]=floor;w(0xeb6,1);w(0xdec,4096);w(0xdee,4096);
        ZtMpActorPeer peers[36]={0};peers[0]=(ZtMpActorPeer){1,1,level,floor,4096,4096};
        ZtMpActorLife life={0};assert(zt_mp_pool_refresh(ram,&life));unsigned slot;uint64_t gen;assert(zt_mp_pool_allocate(ram,&life,&slot,&gen)==1);unsigned a=at(slot);
        unsigned x=4500+rnd()%700,y=4500+rnd()%700;w(a+32,x);w(a+34,y);ram[a+50]=floor;l(a+18,0x1a92a);l(a+6,0xff119c);w(a+54,200);l(6,(uint32_t)rnd()<<16|rnd());
        w(a+56,x+100);w(a+58,y-100);ram[a+52]=9;ram[a+53]=9;ram[a+62]=0;
        switch(mode){case 0:ram[a+52]=8;ram[a+53]=1;break;case 1:ram[a+52]=8;ram[a+53]=20;w(a+56,x);w(a+58,y);break;
        case 2:ram[a+53]=10;break;case 3:ram[a+53]=9;break;case 4:ram[a+53]=8;break;case 5:ram[a+53]=4;break;case 6:ram[a+53]=3;break;case 7:ram[a+53]=2;break;case 8:ram[a+53]=1;break;case 9:ram[a+53]=0;break;
        case 10:ram[a+53]=7;break;case 11:ram[a+53]=6;break;case 12:ram[a+53]=5;break;case 13:l(a+22,0x144fe);w(0xeb6,0);w(a+32,7400);w(a+34,7400);w(a+56,7500);w(a+58,7500);break;case 14:ram[a+53]=1;w(a+54,0xffff);break;case 15:l(a+22,0x144fe);w(a+32,7400);w(a+34,7400);w(a+56,7500);w(a+58,7500);break;}
        assert(zt_mp_pool_refresh(ram,&life));ZtMpActorClock clock={0};ZtMpActorBehaviorEffects e={0};memcpy(before,ram,sizeof ram);ZtMpActorLife old=life;
        if(mode>=10){ZtMpActorBehaviorEffects olde=e;int rc=zt_mp_actor_behavior_pass(ram,&life,&clock,1,rom,sizeof rom,peers,&e);if(rc!=0)fprintf(stderr,"mode=%u rc=%d\n",mode,rc);assert(rc==0&&!clock.initialized&&!memcmp(ram,before,sizeof ram)&&!memcmp(&life,&old,sizeof life)&&!memcmp(&e,&olde,sizeof e));deferrals++;continue;}
        memcpy(ref,ram,sizeof ram);native_pass();assert(zt_mp_actor_behavior_pass(ram,&life,&clock,1,rom,sizeof rom,peers,&e)==1&&e.windup==(UINT64_C(1)<<slot)&&e.peer[slot]==0);
        for(unsigned j=0;j<65536;j++){if((j>=0x119c&&j<0x11e8)||(j>=0xef00&&j<0xf004)||(j>=0xdec&&j<0xdf0))assert(ram[j]==before[j]);else if(ram[j]!=ref[j]){fprintf(stderr,"mode=%u offset=%04x got=%02x expected=%02x\n",mode,j,ram[j],ref[j]);assert(0);}}
        assert((e.recovered!=0)==(mode==8));if(mode==8)exits++;cases++;
    }
    printf("PASS %u native windup comparisons (%u living exits), %u atomic deferrals\n",cases,exits,deferrals);
}
int main(int argc,char **argv){assert(argc==2);FILE *f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom&&fgetc(f)==EOF);fclose(f);assert(zt_test_is_exact_retail_rom(rom,sizeof rom));windup();return 0;}
