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
static void rescan(void){
    unsigned cases=0,deferrals=0,retargets=0,scans=0;
    for(unsigned k=0;k<8192;k++){
        memset(ram,0,sizeof ram);unsigned mode=k%8,level=(k/8)%48,floor=(k/8)%16,peer=(k/128)%36;
        ram[0x28fc]=level;ram[0x1029]=floor;w(0xdec,1000);w(0xdee,1000);
        ZtMpActorPeer peers[36]={0};
        for(unsigned n=0;n<36;n++)peers[n]=(ZtMpActorPeer){1,1,level,floor,7500,7500};
        peers[peer].x=4000;peers[peer].y=4000;
        ZtMpActorLife life={0};assert(zt_mp_pool_refresh(ram,&life));unsigned slot,owner;uint64_t gen;
        assert(zt_mp_pool_allocate(ram,&life,&slot,&gen)==1);assert(zt_mp_pool_allocate(ram,&life,&owner,&gen)==1);
        unsigned a=at(slot),b=at(owner);unsigned x=4600+rnd()%400,y=4400+rnd()%400;
        w(a+32,x);w(a+34,y);w(a+56,x+100);w(a+58,y-100);ram[a+50]=floor;ram[a+52]=(mode&1)?9:8;ram[a+53]=20;
        l(a+18,0x1a92a);l(a+6,(mode&2)?0xff0000u+b:0xff119c);w(a+54,200);
        w(b+32,7300);w(b+34,7300);ram[b+31]=10;ram[b+50]=floor;
        if(mode==4||mode==5){w(b+32,5200);w(b+34,5200);l(a+6,0xff0000u+b);}
        ram[a+62]=(uint8_t)rnd();w(0xeb6,(uint16_t)(-ram[a+62]+((mode==4||mode==5)?1:0)));
        if(mode>=6){l(a+22,0x144fe);w(a+32,1000);w(a+34,1000);w(a+56,1100);w(a+58,1100);}
        assert(zt_mp_pool_refresh(ram,&life));ZtMpActorClock clock={0};ZtMpActorBehaviorEffects e={0};ZtMpActorLife old=life;memcpy(before,ram,sizeof ram);
        if(mode>=6){ZtMpActorBehaviorEffects olde=e;assert(zt_mp_actor_behavior_pass(ram,&life,&clock,1,rom,sizeof rom,peers,&e)==0&&!clock.initialized&&!memcmp(&e,&olde,sizeof e)&&!memcmp(&life,&old,sizeof life)&&!memcmp(ram,before,sizeof ram));deferrals++;continue;}
        memcpy(ref,ram,sizeof ram);ref[0xdec]=4000>>8;ref[0xded]=4000&255;ref[0xdee]=4000>>8;ref[0xdef]=4000&255;native_pass();
        int rc=zt_mp_actor_behavior_pass(ram,&life,&clock,1,rom,sizeof rom,peers,&e);assert(rc==1&&e.peer[slot]==peer);
        for(unsigned j=0;j<65536;j++){if((j>=0x119c&&j<0x11e8)||(j>=0xef00&&j<0xf004)||(j>=0xdec&&j<0xdf0))assert(ram[j]==before[j]);else if(ram[j]!=ref[j]){fprintf(stderr,"case=%u mode=%u offset=%04x got=%02x expected=%02x\n",k,mode,j,ram[j],ref[j]);assert(0);}}
        assert((e.rescanned!=0)==(mode<4));if(mode<4)scans++;if(mode==2||mode==3)retargets++;cases++;
    }
    printf("PASS %u native comparisons (%u periodic scans, %u NPC-to-participant retargets), %u atomic range deferrals\n",cases,scans,retargets,deferrals);
}
static void boundary(void){
    unsigned cases=0,deferrals=0;
    for(unsigned k=0;k<1536;k++){
        memset(ram,0,sizeof ram);unsigned level=(k/4)%48,floor=(k/4)%16,mode=k%4,peer=(k/16)%36;
        ram[0x28fc]=level;ram[0x1029]=floor;w(0xdec,4000);w(0xdee,4000);
        ZtMpActorPeer peers[36]={0};peers[peer]=(ZtMpActorPeer){1,1,level,floor,4000,4000};
        ZtMpActorLife life={0};assert(zt_mp_pool_refresh(ram,&life));unsigned first,slot;uint64_t gen;
        assert(zt_mp_pool_allocate(ram,&life,&first,&gen)==1);assert(zt_mp_pool_allocate(ram,&life,&slot,&gen)==1);
        unsigned a=at(slot),b=at(first),x=4000+2559+(mode&1)-32;
        w(b+32,4300);w(b+34,4300);ram[b+50]=floor;l(b+18,0x158cc);w(b+36,10);w(b+46,2);w(0xff6,1);
        w(a+32,x);w(a+34,4000);w(a+56,x+100);w(a+58,4000);ram[a+50]=floor;ram[a+52]=(mode&2)?9:8;ram[a+53]=20;w(a+54,200);
        l(a+18,0x1a92a);l(a+6,0xff119c);ram[a+62]=(uint8_t)rnd();w(0xeb6,(uint16_t)-ram[a+62]);
        assert(zt_mp_pool_refresh(ram,&life));ZtMpActorClock clock={0};ZtMpActorBehaviorEffects e={0};ZtMpActorLife old=life;memcpy(before,ram,sizeof ram);memcpy(ref,ram,sizeof ram);native_pass();
        if(mode&1){assert(!ref[a+4]&&!ref[a+5]);l(a+22,0x144fe);assert(zt_mp_pool_refresh(ram,&life));old=life;memcpy(before,ram,sizeof ram);ZtMpActorBehaviorEffects olde=e;assert(zt_mp_actor_behavior_pass(ram,&life,&clock,1,rom,sizeof rom,peers,&e)==0&&!clock.initialized&&!memcmp(ram,before,sizeof ram)&&!memcmp(&life,&old,sizeof life)&&!memcmp(&e,&olde,sizeof e));deferrals++;continue;}
        assert(ref[a+4]||ref[a+5]);assert(zt_mp_actor_behavior_pass(ram,&life,&clock,1,rom,sizeof rom,peers,&e)==1&&e.rescanned==(UINT64_C(1)<<slot)&&e.debris==(UINT64_C(1)<<first));
        for(unsigned j=0;j<65536;j++){if((j>=0x119c&&j<0x11e8)||(j>=0xef00&&j<0xf004)||(j>=0xdec&&j<0xdf0))assert(ram[j]==before[j]);else assert(ram[j]==ref[j]);}cases++;
    }
    printf("PASS %u exact 2559 range comparisons, %u exact 2560 native removal/fallback deferrals with preceding debris rollback\n",cases,deferrals);
}
int main(int argc,char **argv){assert(argc==2);FILE *f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom&&fgetc(f)==EOF);fclose(f);assert(zt_test_is_exact_retail_rom(rom,sizeof rom));rescan();boundary();return 0;}
