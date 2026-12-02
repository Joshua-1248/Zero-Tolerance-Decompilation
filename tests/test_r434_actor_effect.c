/* Original $131E8 -> $14076 -> $28B4 callback and private effect delivery. */
#define main r388_main_unused
#include "test_r388_gameplay.c"
#undef main
extern void module_dispatch(ZTCpu *,uint32_t,uint32_t);
static uint8_t second[65536],third[65536],expected[3][14];
static unsigned called;
static void hook(ZTCpu*c){if(c->last_pc==0x28b4){assert((c->d[0]&65535)==288);called++;}}
static unsigned fixture(ZtMpActorLife*life,unsigned prop,unsigned height,unsigned floor){
    unsigned slot;uint64_t gen;assert(zt_mp_pool_allocate(world_ram,life,&slot,&gen)==1);
    unsigned a=0x11e8+76*slot;put(world_ram,a+32,7808);put(world_ram,a+34,3200);put(world_ram,a+36,height);put(world_ram,a+42,128);world_ram[a+50]=(uint8_t)floor;world_ram[a+52]=1;lng(world_ram,a+18,0x14076);
    world_ram[0x7cd6+1024*floor+12*32+30]=100;world_ram[0x7bc6+100]=(uint8_t)prop;
    assert(zt_mp_pool_refresh(world_ram,life));return slot;
}
static void native_reference(const uint8_t*player,unsigned floor){
    memcpy(ref,player,65536);memcpy(ref+0x11e8,world_ram+0x11e8,0x24ee - 0x11e8);memcpy(ref+0x7bc6,world_ram+0x7bc6,0x110+16*1024);memcpy(ref+6,world_ram+6,4);
    put(ref,0x1028,floor);lng(ref,0x1024,0xff7cd6+1024*floor);put(ref,0x2912,0);
    ZTCpu c={0};c.ram=ref;c.rom=rom;c.rom_len=sizeof rom;c.a[6]=0xff8000;c.a[7]=0xfff000;c.irq_at=INT64_MAX;c.step_limit=500000;c.io_read=io_read;c.io_write=io_write;c.raster_hook=hook;
    called=0;module_dispatch(&c,0x131e8,0);assert(!c.fault&&c.a[7]==0xfff004);
}
int main(int argc,char**argv){
    assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom&&fgetc(f)==EOF);fclose(f);assert(zt_test_is_exact_retail_rom(rom,sizeof rom));
    unsigned cases=0,activations=0,close=0,far=0,inactive=0;uint8_t *players[3]={private_ram,second,third};
    for(unsigned prop=39;prop<=40;prop++)for(unsigned h=0;h<3;h++)for(unsigned fl=0;fl<16;fl+=5){
        init_world(world_ram,16);ZtMpActorLife life={0};assert(zt_mp_pool_refresh(world_ram,&life));unsigned height=h==0?0:h==1?1:65535;unsigned slot=fixture(&life,prop,height,fl);
        ZtMpCombatMember m[36]={{0}};
        for(unsigned i=0;i<3;i++){
            init_member(players[i],16,(fl+i)%16,i,7680,3200);players[i][0x1074]=(uint8_t)(i!=2);put(players[i],0x107a,i==0?288:352);players[i][0x1078]=2;players[i][0x107c]=3;players[i][0x107d]=4;
            m[i]=(ZtMpCombatMember){players[i],NULL,1};
            native_reference(players[i],(fl+i)%16);assert(called==(prop==40||h==1));memcpy(expected[i],ref+0x1074,14);
        }
        ZtMpActorClock clock={0};ZtMpCombatResult result={0};int rc=zt_mp_combat_tick(world_ram,&life,&clock,1,7,m,rom,sizeof rom,zt_mp_combat_native_hit,NULL,&result);
        if(rc!=1){fprintf(stderr,"prop=%u h=%u floor=%u rc=%d\n",prop,h,fl,rc);return 1;}
        for(unsigned i=0;i<3;i++)assert(!memcmp(players[i]+0x1074,expected[i],14));
        if(called){assert(result.behavior.attack_count==1&&result.behavior.attack[0].kind==ZT_MP_ATTACK_NATIVE_EFFECT&&result.behavior.attack[0].magnitude==288&&result.behavior.attack[0].slot==slot);assert(!life.snapshot.count);activations++;close+=players[0][0x107d]==16;far+=players[1][0x107d]==8;inactive+=players[2][0x107d]==8;}
        assert(!memcmp(world_ram+0x11e8,ref+0x11e8,0x24ee - 0x11e8));cases++;
    }
    assert(activations==16&&close==16&&far==16&&inactive==16);
    printf("PASS %u native scheduler comparisons, %u actor activation calls, %u distinct private effect states across floors\n",cases,activations,3*activations);
    /* Native call succeeds, later scheduled callback fails: nothing commits. */
    init_world(world_ram,16);init_member(private_ram,16,0,0,7680,3200);ZtMpActorLife life={0};assert(zt_mp_pool_refresh(world_ram,&life));fixture(&life,40,0,0);unsigned slot;uint64_t gen;assert(zt_mp_pool_allocate(world_ram,&life,&slot,&gen)==1);unsigned a=0x11e8+76*slot;put(world_ram,a+32,3200);put(world_ram,a+34,3200);lng(world_ram,a+18,0xdead);assert(zt_mp_pool_refresh(world_ram,&life));
    memcpy(old_world,world_ram,65536);memcpy(old_member,private_ram,65536);ZtMpActorLife old=life;ZtMpActorClock clock={0};ZtMpCombatResult result={0};ZtMpCombatMember m[36]={{0}};m[0]=(ZtMpCombatMember){private_ram,NULL,1};assert(zt_mp_combat_tick(world_ram,&life,&clock,1,1,m,rom,sizeof rom,zt_mp_combat_native_hit,NULL,&result)==0);assert(!memcmp(old_world,world_ram,65536)&&!memcmp(old_member,private_ram,65536)&&!memcmp(&old,&life,sizeof life)&&!clock.initialized&&!result.behavior.attack_count);puts("PASS rollback after actor effect activation");return 0;
}
