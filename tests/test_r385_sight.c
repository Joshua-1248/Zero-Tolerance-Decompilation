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
extern void f_0166A0(ZTCpu *);
static int native_sight(unsigned floor,unsigned x,unsigned y,unsigned tx,unsigned ty){
    memcpy(ref,ram,sizeof ram);ref[at(0)+50]=floor;
    ZTCpu c={0};c.ram=ref;c.rom=rom;c.rom_len=sizeof rom;c.a[0]=0xff0000+at(0);c.a[6]=0xff8000;c.a[7]=0xfff000;c.irq_at=INT64_MAX;c.step_limit=500000;
    c.d[0]=x;c.d[1]=y;c.d[3]=tx;c.d[4]=ty;f_0166A0(&c);assert(!c.fault&&c.a[7]==0xfff004&&c.d[3]<=1);return !c.d[3];
}
static void sight(void){
    unsigned prop[256]={0},count[256]={0};
    for(unsigned i=0;i<256;i++)if(!count[rom[0xe23eu+i]]++)prop[rom[0xe23eu+i]]=i;
    unsigned clear=0,blocked=0;
    for(unsigned k=0;k<12288;k++){
        unsigned floor=k%16,mode=(k/16)%8;memset(ram,0,sizeof ram);
        for(unsigned i=0;i<256;i++)ram[0x7bc6+i]=prop[0];
        ram[0x7bc7]=count[mode]?prop[mode]:prop[1];
        for(unsigned i=0;i<1024;i++)ram[0x7cd6+floor*1024+i]=(rnd()%((k&16)?4:32)==0);
        unsigned x=256+rnd()%7680,y=256+rnd()%7680,tx=256+rnd()%7680,ty=256+rnd()%7680;
        if(k%4==0){tx=x+(rnd()%180)-90;ty=y+(rnd()%180)-90;}
        int expected=native_sight(floor,x,y,tx,ty);memcpy(before,ram,sizeof ram);
        int got=zt_mp_actor_sight(ram,rom,sizeof rom,floor,x,y,tx,ty);
        if(got!=expected)fprintf(stderr,"case=%u mode=%u floor=%u (%u,%u)->(%u,%u) got=%d expected=%d\n",k,mode,floor,x,y,tx,ty,got,expected);
        assert(got==expected&&!memcmp(before,ram,sizeof ram));if(got)clear++;else blocked++;
    }
    assert(zt_mp_actor_sight(ram,rom,sizeof rom,16,4000,4000,5000,5000)==-1);
    assert(zt_mp_actor_sight(ram,rom,sizeof rom,0,4000,4000,0,5000)==-1);
    assert(zt_mp_actor_sight(ram,rom,0,0,4000,4000,5000,5000)==-1);
    printf("PASS %u direct native sight comparisons (%u clear, %u blocked), three invalid input checks\n",clear+blocked,clear,blocked);
}
static void recovery(void){
    unsigned compared=0,deferred=0;
    unsigned wall=0;while(rom[0xe23eu+wall]!=1)wall++;
    for(unsigned k=0;k<2304;k++){
        memset(ram,0,sizeof ram);unsigned floor=(k/2)%16,level=(k/2)%48,peer=(k/2)%36;
        ram[0x28fc]=level;ram[0x1029]=floor;w(0xdec,3200);w(0xdee,3200);w(0xeb6,1);l(6,(uint32_t)rnd()<<16|rnd());
        ZtMpActorPeer peers[36]={0};peers[peer]=(ZtMpActorPeer){1,1,level,floor,3200,3200};
        ZtMpActorLife life={0};assert(zt_mp_pool_refresh(ram,&life));unsigned slot;uint64_t gen;assert(zt_mp_pool_allocate(ram,&life,&slot,&gen)==1);unsigned a=at(slot);
        unsigned x=4800+rnd()%200,y=3200;w(a+32,x);w(a+34,y);w(a+56,x);w(a+58,y);ram[a+50]=floor;ram[a+52]=9;ram[a+53]=7;w(a+54,200);l(a+18,0x1a92a);l(a+6,0xff119c);
        ram[0x7bc7]=wall;if(!(k&1))ram[0x7cd6+floor*1024+12*32+15]=1;
        assert(zt_mp_pool_refresh(ram,&life));ZtMpActorClock clock={0};ZtMpActorBehaviorEffects e={0};ZtMpActorLife old=life;memcpy(before,ram,sizeof ram);
        if(k&1){ZtMpActorBehaviorEffects olde=e;assert(zt_mp_actor_behavior_pass(ram,&life,&clock,1,rom,sizeof rom,peers,&e)==0&&!clock.initialized&&!memcmp(ram,before,sizeof ram)&&!memcmp(&life,&old,sizeof life)&&!memcmp(&e,&olde,sizeof e));deferred++;continue;}
        memcpy(ref,ram,sizeof ram);native_pass();assert(zt_mp_actor_behavior_pass(ram,&life,&clock,1,rom,sizeof rom,peers,&e)==1&&e.obstructed==(UINT64_C(1)<<slot)&&e.recovered==e.obstructed&&e.peer[slot]==peer);
        for(unsigned j=0;j<65536;j++){if((j>=0x119c&&j<0x11e8)||(j>=0xef00&&j<0xf004)||(j>=0xdec&&j<0xdf0))assert(ram[j]==before[j]);else if(ram[j]!=ref[j]){fprintf(stderr,"case=%u offset=%04x got=%02x expected=%02x\n",k,j,ram[j],ref[j]);assert(0);}}
        compared++;
    }
    printf("PASS %u native obstructed windup recovery comparisons, %u clear-shot atomic deferrals\n",compared,deferred);
}
int main(int argc,char **argv){assert(argc==2);FILE *f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom&&fgetc(f)==EOF);fclose(f);assert(zt_test_is_exact_retail_rom(rom,sizeof rom));sight();recovery();return 0;}
