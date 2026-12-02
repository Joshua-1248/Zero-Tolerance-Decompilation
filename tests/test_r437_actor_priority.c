/* Original actor sound-priority handoff across the native scheduler. */
#define main r388_main_unused
#include "test_r388_gameplay.c"
#undef main
extern void module_dispatch(ZTCpu *,uint32_t,uint32_t);
static uint8_t second[65536];
static unsigned calls,hold,sound;
static void hook(ZTCpu*c){
    unsigned pc=c->last_pc;
    if(pc==0xd740){unsigned caller=RD32(c,c->a[7]);if(caller==0x13de0||caller==0x13e56||caller==0x13ed4){assert(!w(c->ram,0x2716)&&!w(c->ram,0x2718));calls++;sound=c->d[0]&65535;}}
    if(pc==0x13de8||pc==0x13e5e||pc==0x13edc)hold=w(c->ram,0x2718);
}
int main(int argc,char**argv){
    assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom&&fgetc(f)==EOF);fclose(f);assert(zt_test_is_exact_retail_rom(rom,sizeof rom));
    unsigned cases=0,injuries=0;
    for(unsigned fl=0;fl<16;fl++)for(unsigned k=0;k<3;k++)for(unsigned two=0;two<2;two++){
        init_world(world_ram,16);init_member(private_ram,16,fl,0,3200,3200);init_member(second,16,two?fl:(fl+1)%16,1,3248,3200);
        ZtMpActorLife life={0};assert(zt_mp_pool_refresh(world_ram,&life));unsigned slot;uint64_t gen;assert(zt_mp_pool_allocate(world_ram,&life,&slot,&gen)==1);
        unsigned a=0x11e8+76*slot;put(world_ram,a+32,3200);put(world_ram,a+34,3200);world_ram[a+50]=(uint8_t)fl;world_ram[a+52]=1;
        const unsigned cb[]={0x13adc,0x13e42,0x13ec0};lng(world_ram,a+18,cb[k]);assert(zt_mp_pool_refresh(world_ram,&life));
        memcpy(ref,private_ram,65536);memcpy(ref+0x11e8,world_ram+0x11e8,0x24ee - 0x11e8);memcpy(ref+0x7bc6,world_ram+0x7bc6,0x110+16*1024);memcpy(ref+6,world_ram+6,4);put(ref,0x2716,1);put(ref,0x2718,99);lng(ref,0x1024,0xff7cd6+1024*fl);
        ZTCpu c={0};c.ram=ref;c.rom=rom;c.rom_len=sizeof rom;c.a[6]=0xff8000;c.a[7]=0xfff000;c.irq_at=INT64_MAX;c.step_limit=500000;c.io_read=io_read;c.io_write=io_write;c.raster_hook=hook;
        calls=hold=sound=0;module_dispatch(&c,0x131e8,0);assert(!c.fault&&c.a[7]==0xfff004);assert(calls==1&&hold==30&&sound==(k==2?109u:138u));
        ZtMpCombatMember m[36]={{0}};m[0]=(ZtMpCombatMember){private_ram,NULL,1};m[1]=(ZtMpCombatMember){second,NULL,1};ZtMpActorClock clock={0};ZtMpCombatResult out={0};
        assert(zt_mp_combat_tick(world_ram,&life,&clock,1,3,m,rom,sizeof rom,zt_mp_combat_native_hit,NULL,&out)==1);
        assert(!memcmp(world_ram+0x11e8,ref+0x11e8,0x24ee - 0x11e8));
        unsigned found=0;for(unsigned i=0;i<out.behavior.attack_count;i++){const ZtMpActorAttackEvent *e=&out.behavior.attack[i];if(e->sound==sound){assert(e->sound_preempt==1&&e->sound_hold==hold);assert(out.listeners[i]==(two?3u:1u));found++;}}
        assert(found==1);if(k){assert(out.injured==(two?3u:1u));injuries+=two?2:1;}else assert(!out.injured);cases++;
    }
    printf("PASS %u original actor-priority comparisons, %u participant injuries, single sound per explosion, independent floor listeners\n",cases,injuries);return 0;
}
