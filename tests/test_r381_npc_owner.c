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
static void compare_behavior(ZtMpActorLife *life,ZtMpActorClock *clock,unsigned tick,ZtMpActorPeer *peers,unsigned *debris,unsigned *reactions,unsigned *removed){
    memcpy(ref,ram,sizeof ram);memcpy(before,ram,sizeof ram);native_pass();ZtMpActorBehaviorEffects e={0};ZtMpActorLife old=*life;
    int rc=zt_mp_actor_behavior_pass(ram,life,clock,tick,rom,sizeof rom,peers,&e);assert(rc==1);
    for(unsigned i=0;i<65536;i++){
        if((i>=0x119c&&i<0x11e8)||(i>=0xef00&&i<0xf004)||i==0xdec||i==0xded||i==0xdee||i==0xdef)assert(ram[i]==before[i]);
        else if(ram[i]!=ref[i]){fprintf(stderr,"tick=%u offset=%04x actual=%02x expected=%02x\n",tick,i,ram[i],ref[i]);assert(0);}
    }
    assert(e.gate.removed==(old.snapshot.occupied&~life->snapshot.occupied));
    for(unsigned j=0;j<64;j++){uint64_t b=UINT64_C(1)<<j;if(e.debris&b)(*debris)++;if(e.reactions&b){(*reactions)++;assert(e.peer[j]==0);}if(e.gate.removed&b)(*removed)++;assert(old.generation[j]==life->generation[j]);}
    assert(clock->last_tick==tick);
    ZtMpActorClock saved=*clock;old=*life;memcpy(before,ram,sizeof ram);assert(zt_mp_actor_behavior_pass(ram,life,clock,tick,rom,sizeof rom,peers,&e)==-1&&!memcmp(before,ram,sizeof ram)&&!memcmp(&saved,clock,sizeof saved)&&!memcmp(&old,life,sizeof old));
}
static unsigned transitions,impacts,flights,deleted;
static void run_case(unsigned k,unsigned env,unsigned prop,unsigned tile,unsigned phase){
    memset(ram,0,sizeof ram);unsigned floor=k%16,level=k%48;ram[0x28fc]=level;ram[0x1029]=floor;w(0x271c,env);w(0xff6,1);w(0xdec,4096);w(0xdee,4096);
    ZtMpActorPeer peers[36]={0};peers[0]=(ZtMpActorPeer){1,1,level,floor,4096,4096};
    ZtMpActorLife life={0};assert(zt_mp_pool_refresh(ram,&life));unsigned slot;uint64_t gen;assert(zt_mp_pool_allocate(ram,&life,&slot,&gen)==1);unsigned a=at(slot);
    unsigned px=4096+((k*37)%256),py=4096+((k*97)%256);w(a+32,px);w(a+34,py);ram[a+50]=floor;ram[0x7bc6+tile]=prop;
    if(phase==0){
        l(a+18,0x158cc);w(a+42,(uint16_t)((int)(rnd()%513)-256));w(a+44,(uint16_t)((int)(rnd()%513)-256));w(a+36,(uint16_t)((int)(rnd()%80)-40));w(a+46,(uint16_t)((int)(rnd()%23)-12));
        for(unsigned j=0;j<1024;j++)ram[0x7cd6+floor*1024+j]=(uint8_t)(rnd()%3?tile:0);
    }else{
        l(a+18,0x1a92a);l(a+6,0xff119c);ram[a+52]=10;ram[a+53]=1;w(a+54,200);l(6,(uint32_t)rnd()<<16|rnd());
    }
    assert(zt_mp_pool_refresh(ram,&life));ZtMpActorClock clock={0};unsigned debris=0,reactions=0,removed=0;
    compare_behavior(&life,&clock,1,peers,&debris,&reactions,&removed);
    if(phase){assert(ram[a+52]==8&&reactions==1);transitions++;}
    else{assert(debris==1);if(removed)deleted++;else if(ram[a+52]==1)impacts++;else flights++;}
}
static void pursuit(void){
    unsigned cases=0,rollback=0;
    for(unsigned k=0;k<2048;k++){
        memset(ram,0,sizeof ram);unsigned level=k%48,floor=k%16;ram[0x28fc]=level;ram[0x1029]=floor;w(0xeb6,1);w(0xdec,4096);w(0xdee,4096);
        ZtMpActorPeer peers[36]={0};peers[0]=(ZtMpActorPeer){1,1,level,floor,4096,4096};
        ZtMpActorLife life={0};assert(zt_mp_pool_refresh(ram,&life));unsigned slot;uint64_t gen;assert(zt_mp_pool_allocate(ram,&life,&slot,&gen)==1);unsigned a=at(slot);
        int x=4096+(int)(rnd()%900)+300,y=4096+(int)(rnd()%900)+300;w(a+32,(unsigned)x);w(a+34,(unsigned)y);ram[a+50]=floor;
        l(a+18,0x1a92a);l(a+6,0xff119c);ram[a+52]=8;ram[a+53]=(uint8_t)(2+rnd()%30);w(a+54,200);
        w(a+56,(unsigned)(x+(k&1?100:-100)));w(a+58,(unsigned)(y+(k&2?100:-100)));ram[a+62]=0;
        assert(zt_mp_pool_refresh(ram,&life));ZtMpActorClock clock={0};ZtMpActorBehaviorEffects e={0};memcpy(ref,ram,sizeof ram);memcpy(before,ram,sizeof ram);native_pass();
        assert(zt_mp_actor_behavior_pass(ram,&life,&clock,1,rom,sizeof rom,peers,&e)==1&&e.pursuit==(UINT64_C(1)<<slot)&&e.peer[slot]==0);
        for(unsigned j=0;j<65536;j++){if((j>=0x119c&&j<0x11e8)||(j>=0xef00&&j<0xf004)||(j>=0xdec&&j<0xdf0))assert(ram[j]==before[j]);else assert(ram[j]==ref[j]);}cases++;
        /* Force out-of-range rescan, attack action, or close
         * target. All must roll back without a partial movement. */
        switch(k%3){case 0:l(a+22,0x144fe);w(0xeb6,0);w(a+32,7400);w(a+34,7400);w(a+56,7500);w(a+58,7500);break;case 1:ram[a+52]=9;ram[a+53]=7;break;default:ram[a+53]=20;w(a+32,4140);w(a+34,4100);w(a+56,4120);w(a+58,4100);break;}
        assert(zt_mp_pool_refresh(ram,&life));ZtMpActorLife old=life;ZtMpActorBehaviorEffects olde=e;memcpy(before,ram,sizeof ram);
        assert(zt_mp_actor_behavior_pass(ram,&life,&clock,2,rom,sizeof rom,peers,&e)==0&&clock.last_tick==1&&!memcmp(before,ram,sizeof ram)&&!memcmp(&old,&life,sizeof old)&&!memcmp(&olde,&e,sizeof e));rollback++;
    }
    printf("PASS %u native ordinary-pursuit comparisons and %u atomic deferrals\n",cases,rollback);
}
static void moving_peers(void){
    unsigned cases=0;
    for(unsigned k=0;k<36;k++)for(unsigned j=0;j<16;j++){
        memset(ram,0,sizeof ram);unsigned level=(k+j)%48,floor=j;ram[0x28fc]=level;ram[0x1029]=floor;w(0xdec,1000);w(0xdee,1000);w(0xe00,123);w(0xe02,456);
        ZtMpActorPeer peers[36]={0};ZtMpActorPeerVelocity v[36]={0};
        for(unsigned n=0;n<36;n++){peers[n]=(ZtMpActorPeer){1,1,level,floor,7000,7000};v[n]=(ZtMpActorPeerVelocity){(uint16_t)rnd(),(uint16_t)rnd()};}
        peers[k].x=4000+j;peers[k].y=4200-j;
        ZtMpActorLife life={0};assert(zt_mp_pool_refresh(ram,&life));unsigned slot;uint64_t gen;assert(zt_mp_pool_allocate(ram,&life,&slot,&gen)==1);unsigned a=at(slot);
        l(a+18,0x1a92a);l(a+6,0xff119c);w(a+32,4300);w(a+34,4500);ram[a+50]=floor;ram[a+52]=10;ram[a+53]=1;w(a+54,10);l(6,(uint32_t)rnd()<<16|rnd());
        assert(zt_mp_pool_refresh(ram,&life));ZtMpActorClock clock={0};ZtMpActorBehaviorEffects e={0};memcpy(before,ram,sizeof ram);memcpy(ref,ram,sizeof ram);
        ref[0xdec]=(uint8_t)(peers[k].x>>8);ref[0xded]=(uint8_t)peers[k].x;ref[0xdee]=(uint8_t)(peers[k].y>>8);ref[0xdef]=(uint8_t)peers[k].y;
        ref[0xe00]=(uint8_t)(v[k].dx>>8);ref[0xe01]=(uint8_t)v[k].dx;ref[0xe02]=(uint8_t)(v[k].dy>>8);ref[0xe03]=(uint8_t)v[k].dy;
        native_pass();assert(zt_mp_actor_behavior_pass_motion(ram,&life,&clock,1,rom,sizeof rom,peers,v,&e)==1&&e.recovered==(UINT64_C(1)<<slot)&&e.peer[slot]==k);
        for(unsigned n=0;n<65536;n++){if((n>=0x119c&&n<0x11e8)||(n>=0xef00&&n<0xf004)||(n>=0xdec&&n<0xdf0)||(n>=0xe00&&n<0xe04))assert(ram[n]==before[n]);else assert(ram[n]==ref[n]);}cases++;
    }
    printf("PASS %u moving-participant recovery comparisons across all 36 slots\n",cases);
}
static void npc_owners(void){
    unsigned cases=0,deferrals=0;
    for(unsigned k=0;k<1024;k++){
        memset(ram,0,sizeof ram);unsigned level=k%48,floor=k%16;ram[0x28fc]=level;ram[0x1029]=floor;w(0xdec,3000);w(0xdee,3000);
        ZtMpActorPeer peers[36]={0};ZtMpActorPeerVelocity v[36]={0};
        unsigned peer=k%36;peers[peer]=(ZtMpActorPeer){1,1,level,floor,3000,3000};v[peer]=(ZtMpActorPeerVelocity){123,456};
        ZtMpActorLife life={0};assert(zt_mp_pool_refresh(ram,&life));unsigned slot,owner;uint64_t gen;
        if(k&16){assert(zt_mp_pool_allocate(ram,&life,&owner,&gen)==1);assert(zt_mp_pool_allocate(ram,&life,&slot,&gen)==1);}
        else{assert(zt_mp_pool_allocate(ram,&life,&slot,&gen)==1);assert(zt_mp_pool_allocate(ram,&life,&owner,&gen)==1);}
        unsigned a=at(slot),b=at(owner);w(b+32,5000+rnd()%1000);w(b+34,5000+rnd()%1000);w(b+42,(uint16_t)rnd());w(b+44,(uint16_t)rnd());ram[b+31]=10;ram[b+50]=floor;
        l(a+18,0x1a92a);l(a+6,0xff0000u+b);w(a+32,4300);w(a+34,4500);ram[a+50]=floor;ram[a+52]=10;ram[a+53]=1;w(a+54,10);l(6,(uint32_t)rnd()<<16|rnd());
        assert(zt_mp_pool_refresh(ram,&life));ZtMpActorClock clock={0};ZtMpActorBehaviorEffects e={0};memcpy(before,ram,sizeof ram);memcpy(ref,ram,sizeof ram);native_pass();
        assert(zt_mp_actor_behavior_pass_motion(ram,&life,&clock,1,rom,sizeof rom,peers,v,&e)==1&&e.recovered==(UINT64_C(1)<<slot));
        for(unsigned n=0;n<65536;n++){if((n>=0x119c&&n<0x11e8)||(n>=0xef00&&n<0xf004)||(n>=0xdec&&n<0xdf0)||(n>=0xe00&&n<0xe04))assert(ram[n]==before[n]);else if(ram[n]!=ref[n]){fprintf(stderr,"npc %u offset %04x actual %02x expected %02x\n",k,n,ram[n],ref[n]);assert(0);}}cases++;
        ram[a+52]=10;ram[a+53]=1;ram[a+31]=0;
        switch(k%4){case 0:l(a+6,0xff0000u+b+1);break;case 1:ram[b+50]=(floor+1)%16;break;case 2:l(a+6,0xff0000u+at(63));break;default:w(b+32,8192);break;}
        assert(zt_mp_pool_refresh(ram,&life));ZtMpActorLife old=life;ZtMpActorBehaviorEffects olde=e;memcpy(before,ram,sizeof ram);
        assert(zt_mp_actor_behavior_pass_motion(ram,&life,&clock,2,rom,sizeof rom,peers,v,&e)==0&&clock.last_tick==1&&!memcmp(before,ram,sizeof ram)&&!memcmp(&old,&life,sizeof old)&&!memcmp(&olde,&e,sizeof e));deferrals++;
    }
    printf("PASS %u NPC-owner recovery comparisons and %u invalid-owner atomic deferrals\n",cases,deferrals);
}
int main(int argc,char **argv){assert(argc==2);FILE *f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom&&fgetc(f)==EOF);fclose(f);assert(zt_test_is_exact_retail_rom(rom,sizeof rom));
    const unsigned tiles[]={1,3,6,8,110,111,143,145,150,162,163,42};
    for(unsigned k=0;k<6144;k++)run_case(k,k%3,(k/3)%8,tiles[(k/24)%12],0);
    for(unsigned k=0;k<1024;k++)run_case(k,0,0,0,1);
    printf("PASS 6144 moving-debris native list comparisons: %u flight/settling, %u wall impacts, %u removals; %u living reaction transitions\n",flights,impacts,deleted,transitions);
    pursuit();moving_peers();npc_owners();return 0;
}
