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
static void fallback(void){
    const int delta[]={0,-1,1,-32,32,31,33,-31,-33};
    const unsigned callbacks[]={0x14a56,0x13526,0x13554,0x13298,0x144fe};
    unsigned compared=0,restored=0,removed=0,retained=0,deferred=0,late=0;
    for(unsigned k=0;k<9600;k++){
        memset(ram,0,sizeof ram);unsigned mode=k%5,choice=(k/5)%10,level=(k/50)%48,floor=(k/50)%16,peer=(k/50)%36;
        w(0x272c,1);ram[0x28fc]=level;ram[0x1029]=floor;w(0xdec,3500);w(0xdee,3500);
        ZtMpActorPeer peers[36]={0};peers[peer]=(ZtMpActorPeer){1,1,level,floor,3500,3500};
        ZtMpActorLife life={0};assert(zt_mp_pool_refresh(ram,&life));unsigned slot,other;uint64_t gen;
        assert(zt_mp_pool_allocate(ram,&life,&slot,&gen)==1);assert(zt_mp_pool_allocate(ram,&life,&other,&gen)==1);
        unsigned a=at(slot),b=at(other),x=6528,y=6528,cell=0x7cd6+floor*1024+25*32+25;
        w(a+32,x);w(a+34,y);w(a+56,x+100);w(a+58,y);ram[a+50]=floor;ram[a+52]=((k/50)&1)?8:9;ram[a+53]=20;w(a+54,200);
        l(a+18,0x1a92a);l(a+6,0xff119c);l(a+22,callbacks[mode]);ram[a+62]=(uint8_t)rnd();w(0xeb6,(uint16_t)(-ram[a+62]+((k/100)&1)));
        ram[a+70]=(uint8_t)rnd();unsigned tile=1+rnd()%255;ram[0x62c6+ram[a+70]]=tile;
        for(unsigned i=0;i<9;i++)ram[(int)cell+delta[i]]=i==choice?0:1;
        w(b+32,4000);w(b+34,4000);ram[b+50]=floor;l(b+18,0x158cc);w(b+36,12);w(b+46,2);w(0xff6,1);
        assert(zt_mp_pool_refresh(ram,&life));ZtMpActorClock clock={0};ZtMpActorBehaviorEffects e={0};ZtMpActorLife old=life;memcpy(before,ram,sizeof ram);
        if(mode==4){ZtMpActorBehaviorEffects olde=e;assert(zt_mp_actor_behavior_pass(ram,&life,&clock,1,rom,sizeof rom,peers,&e)==0&&!clock.initialized&&!memcmp(ram,before,sizeof ram)&&!memcmp(&life,&old,sizeof life)&&!memcmp(&e,&olde,sizeof e));deferred++;continue;}
        if(mode==0){
            l(b+18,0x144fe);assert(zt_mp_pool_refresh(ram,&life));ZtMpActorLife late_old=life;ZtMpActorBehaviorEffects olde=e;static uint8_t late_ram[65536];memcpy(late_ram,ram,sizeof ram);
            assert(zt_mp_actor_behavior_pass(ram,&life,&clock,1,rom,sizeof rom,peers,&e)==0&&!clock.initialized&&!memcmp(ram,late_ram,sizeof ram)&&!memcmp(&life,&late_old,sizeof life)&&!memcmp(&e,&olde,sizeof e));
            l(b+18,0x158cc);assert(zt_mp_pool_refresh(ram,&life));late++;
        }
        memcpy(ref,ram,sizeof ram);native_pass();int rc=zt_mp_actor_behavior_pass(ram,&life,&clock,1,rom,sizeof rom,peers,&e);assert(rc==1&&e.fallback==(UINT64_C(1)<<slot)&&e.peer[slot]==peer&&e.debris==(UINT64_C(1)<<other));
        for(unsigned j=0;j<65536;j++){if((j>=0x119c&&j<0x11e8)||(j>=0xef00&&j<0xf004)||(j>=0xdec&&j<0xdf0))assert(ram[j]==before[j]);else if(ram[j]!=ref[j]){fprintf(stderr,"k=%u mode=%u choice=%u offset=%04x got=%02x expected=%02x\n",k,mode,choice,j,ram[j],ref[j]);assert(0);}}
        assert(life.generation[slot]==old.generation[slot]&&life.generation[other]==old.generation[other]);
        if(mode==3){assert(!e.gate.removed&&life.snapshot.count==2);retained++;}else{assert(e.gate.removed==(UINT64_C(1)<<slot)&&life.snapshot.count==1);removed++;}
        if(mode==0&&choice<9){assert(ram[(int)cell+delta[choice]]==tile);restored++;}compared++;
    }
    printf("PASS %u native living soldier fallback comparisons (%u tile restorations, %u removals, %u retained), %u unsupported callback rollbacks\n",compared,restored,removed,retained,deferred);
    printf("PASS %u late unsupported callback rollbacks after earlier fallback\n",late);
}
int main(int argc,char **argv){assert(argc==2);FILE *f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom&&fgetc(f)==EOF);fclose(f);assert(zt_test_is_exact_retail_rom(rom,sizeof rom));fallback();return 0;}
