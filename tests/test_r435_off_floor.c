/* Original $131E8 -> $14076 -> $28B4 callback and private effect delivery. */
#define main r388_main_unused
#include "test_r388_gameplay.c"
#undef main
extern void module_dispatch(ZTCpu *,uint32_t,uint32_t);
static uint8_t expected[3][14];
static unsigned called, explosion, sound_count, sound_id[4], sound_hold[4];
static void hook(ZTCpu*c){
    unsigned pc=c->last_pc;
    if(pc==0x28b4){assert((c->d[0]&65535)==288);called++;}
    if(pc==0x14114)explosion++;
    if(explosion&&(pc==0xd740||pc==0xd760)){assert(sound_count<4);sound_id[sound_count++]=c->d[0]&65535;}
    if(explosion&&(pc==0xa794||pc==0x14142)){assert(sound_count);sound_hold[sound_count-1]=w(c->ram,0x2718);}
}
static unsigned fixture(ZtMpActorLife*life,unsigned prop,unsigned height,unsigned floor){
    unsigned slot;uint64_t gen;assert(zt_mp_pool_allocate(world_ram,life,&slot,&gen)==1);
    unsigned a=0x11e8+76*slot;put(world_ram,a+32,7808);put(world_ram,a+34,3200);put(world_ram,a+36,height);put(world_ram,a+42,128);world_ram[a+50]=(uint8_t)floor;world_ram[a+52]=1;lng(world_ram,a+18,0x14076);
    world_ram[0x7cd6+1024*floor+12*32+30]=100;world_ram[0x7bc6+100]=(uint8_t)prop;
    assert(zt_mp_pool_refresh(world_ram,life));return slot;
}
static void native_reference(const uint8_t*player,unsigned floor){
    memcpy(ref,player,65536);memcpy(ref+0x11e8,world_ram+0x11e8,0x24ee - 0x11e8);memcpy(ref+0x7bc6,world_ram+0x7bc6,0x110+16*1024);memcpy(ref+6,world_ram+6,4);memcpy(ref+0x6340,world_ram+0x6340,8);
    put(ref,0x1028,floor);lng(ref,0x1024,0xff7cd6+1024*floor);put(ref,0x2912,0);
    ZTCpu c={0};c.ram=ref;c.rom=rom;c.rom_len=sizeof rom;c.a[6]=0xff8000;c.a[7]=0xfff000;c.irq_at=INT64_MAX;c.step_limit=500000;c.io_read=io_read;c.io_write=io_write;c.raster_hook=hook;
    called=explosion=sound_count=0;memset(sound_hold,0,sizeof sound_hold);module_dispatch(&c,0x131e8,0);assert(!c.fault&&c.a[7]==0xfff004);
}
static unsigned journal_calls;
static int journal(void*u,const ZtMpActorAttackEvent*e){(void)u;assert(e->kind==ZT_MP_ATTACK_NATIVE_EFFECT&&e->magnitude==288);journal_calls++;return 1;}
int main(int argc,char**argv){
    assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom&&fgetc(f)==EOF);fclose(f);assert(zt_test_is_exact_retail_rom(rom,sizeof rom));
    unsigned tests=0,activations=0,removed=0;
    for(unsigned fl=0;fl<16;fl++)for(unsigned k=0;k<6;k++){
        unsigned pf=(fl+5)%16;init_world(world_ram,16);init_member(private_ram,16,pf,0,3200,3200);
        ZtMpActorLife life={0};assert(zt_mp_pool_refresh(world_ram,&life));
        unsigned slot=fixture(&life,k==0?40:39,k==1?1:0,fl),a=0x11e8+76*slot;
        if(k==2){put(world_ram,a+32,3200);put(world_ram,a+42,16);world_ram[a+52]=2;}
        if(k==3||k==4){lng(world_ram,a+18,0x15ac4);world_ram[a+52]=(uint8_t)(k==3?2:0);}
        if(k==5){lng(world_ram,a+18,0x1423a);world_ram[a+30]=15;}
        assert(zt_mp_pool_refresh(world_ram,&life));native_reference(private_ram,pf);
        unsigned expect=called;assert(expect==(k<2));memcpy(expected[0],ref+0x1074,14);
        ZtMpCombatMember m[36]={{0}};m[0]=(ZtMpCombatMember){private_ram,NULL,1};ZtMpActorClock clock={0};ZtMpCombatResult result={0};
        assert(zt_mp_combat_tick(world_ram,&life,&clock,1,1,m,rom,sizeof rom,zt_mp_combat_native_hit,NULL,&result)==1);
        assert(!memcmp(world_ram+0x11e8,ref+0x11e8,0x24ee - 0x11e8));assert(!memcmp(private_ram+0x1074,expected[0],14));
        assert(result.behavior.attack_count==expect);assert(result.behavior.peer[slot]==0);activations+=expect;removed+=!life.snapshot.count;tests++;
    }
    assert(activations==32&&removed==64);printf("PASS %u off-floor native scheduler comparisons, %u effect activations, %u removals\n",tests,activations,removed);
    init_world(world_ram,16);ZtMpActorLife life={0};assert(zt_mp_pool_refresh(world_ram,&life));fixture(&life,40,0,5);
    ZtMpActorPeer peers[36]={{0}};ZtMpActorAttackPeer profile[36]={{0}};peers[7]=(ZtMpActorPeer){1,1,16,2,3200,3200};ZtMpActorClock clock={0};ZtMpActorBehaviorEffects effect={0};
    assert(zt_mp_actor_behavior_pass_live(world_ram,&life,&clock,1,rom,sizeof rom,peers,NULL,profile,journal,NULL,&effect)==1);assert(journal_calls==1&&!life.snapshot.count);
    puts("PASS live off-floor activation with participant slot 7");
    unsigned cases=0,mutations=0,commands=0;
    for(unsigned fl=0;fl<16;fl++)for(unsigned k=0;k<5;k++){
        unsigned pf=(fl+5)%16;init_world(world_ram,16);init_member(private_ram,16,pf,0,3200,3200);
        memset(&life,0,sizeof life);assert(zt_mp_pool_refresh(world_ram,&life));
        unsigned slot=fixture(&life,0,0,fl),a=0x11e8+76*slot;
        put(world_ram,a+32,3200);put(world_ram,a+42,16);world_ram[a+52]=1;
        unsigned cell=12*32+12,local=0x7cd6+1024*pf+cell,remote=0x7cd6+1024*fl+cell;
        world_ram[local]=100;world_ram[remote]=101;
        world_ram[0x7bc6+100]=(uint8_t)(k?119+2*k:0);
        world_ram[0x7bc6+101]=0;
        for(unsigned j=0;j<4;j++)world_ram[0x6340+2*j]=(uint8_t)(200+j);
        assert(zt_mp_pool_refresh(world_ram,&life));native_reference(private_ram,pf);
        assert(explosion==1&&sound_count==(k?2u:1u));assert(sound_id[sound_count-1]==24&&sound_hold[sound_count-1]==50);
        if(k){assert(sound_id[0]==59&&sound_hold[0]==20);assert(ref[local]==199+k);}
        ZtMpCombatMember m[36]={{0}};m[0]=(ZtMpCombatMember){private_ram,NULL,1};
        clock=(ZtMpActorClock){0};ZtMpCombatResult result={0};
        assert(zt_mp_combat_tick(world_ram,&life,&clock,1,1,m,rom,sizeof rom,zt_mp_combat_native_hit,NULL,&result)==1);
        assert(!memcmp(world_ram+0x11e8,ref+0x11e8,0x24ee - 0x11e8));
        assert(!memcmp(world_ram+0x7cd6,ref+0x7cd6,16*1024));assert(world_ram[remote]==101);
        assert(result.behavior.attack_count==sound_count);
        for(unsigned i=0;i<sound_count;i++){
            const ZtMpActorAttackEvent *e=&result.behavior.attack[i];
            assert(e->kind==ZT_MP_ATTACK_NATIVE_SOUND&&e->sound==sound_id[i]&&e->floor==pf&&e->sound_preempt==1&&e->sound_hold==sound_hold[i]);
            assert(result.listeners[i]==1);commands++;
        }
        mutations+=k!=0;cases++;
    }
    printf("PASS %u off-floor explosion comparisons, %u local-map mutations, %u priority sound commands\n",cases,mutations,commands);return 0;
}
