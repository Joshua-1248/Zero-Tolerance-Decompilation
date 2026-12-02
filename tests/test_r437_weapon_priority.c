/* Compare the relocated ECE2 prefix and committed timer/weapon state with
 * a direct execution that returns normally, skipping only the subsequent
 * $2404 stage via its original branch. No synthetic actor or hit adapters. */
#define main r388_main_unused
#include "test_r388_gameplay.c"
#undef main
#include "../new/multiplayer/zt_mp_weapon.h"
extern void module_dispatch(ZTCpu *,uint32_t);
static unsigned prefix_end,weapon_end,inventory_end;
static unsigned ncmd, pending, ids[8], preempt[8], holds[8], matched;
static int sink(void *u,const ZtMpCombatSound *s,size_t n){
    (void)u;assert(n==ncmd);for(unsigned i=0;i<n;i++)assert(s[i].sound==ids[i]&&s[i].preempt==preempt[i]&&s[i].hold==holds[i]);return 1;
}
static void reference_hook(ZTCpu*c){
    unsigned pc=c->last_pc;
    if(pending&&pc==pending){holds[ncmd-1]=w(c->ram,0x2718);pending=0;}
    if(pc==0xd740||pc==0xd760){
        assert(ncmd<8);ids[ncmd]=c->d[0]&65535;preempt[ncmd]=holds[ncmd]=0;
        unsigned caller=RD32(c,c->a[7]);
        /* The ROM instruction at this return boundary writes a word
         * immediate to A6-22760; verify the real clear/reset state. */
        if(pc==0xd760&&caller+6<sizeof rom&&w(rom,caller)==0x3d7c&&w(rom,caller+4)==0xa718){
            assert(!w(c->ram,0x2716)&&!w(c->ram,0x2718));preempt[ncmd]=1;pending=caller+6;
        }
        ncmd++;
    }
    if(c->last_pc==0xecea)inventory_end=c->a[2];
    if(c->last_pc==0xed36)prefix_end=RD32(c,0xff003e);
    if(c->last_pc==0xed3a)weapon_end=RD32(c,0xff003e);
    /* Test-only: original branch skips 2404. Do not change pre-weapon RAM. */
    if(c->last_pc==0xed3e)put(c->ram,0x271a,1);
}
int main(int argc,char**argv){
    assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom&&fgetc(f)==EOF);fclose(f);assert(zt_test_is_exact_retail_rom(rom,sizeof rom));
    static const unsigned weapons[]={0,2,4,7,8,10,11,12,13,14};
    unsigned cases=0,weapon_sprites=0,shots=0;
    for(unsigned k=0;k<sizeof weapons/sizeof *weapons;k++)for(unsigned phase=0;phase<8;phase++){
        unsigned weapon=weapons[k];init_world(world_ram,16);init_member(private_ram,16,0,0,3200,3200);
        put(private_ram,0x1036,weapon);put(private_ram,0x1038,weapon?1024:0);private_ram[0x104f]=!!weapon;private_ram[0x1050]=weapon;private_ram[0x1051]=255;put(private_ram,0x61a6,0xffff);
        for(unsigned j=0;j<5;j++)private_ram[0x1052+j]=(uint8_t)((phase+j)%8);
        ZtMpActorLife life={0};assert(zt_mp_pool_refresh(world_ram,&life));ZtMpCombatMember roster[36]={{0}};roster[0]=(ZtMpCombatMember){private_ram,NULL,1};
        for(unsigned tick=0;tick<16;tick++){
            uint8_t pad=tick>=1&&tick<=8?16:0,prev=private_ram[0x32];
            memcpy(ref,private_ram,65536);memcpy(ref+6,world_ram+6,4);memcpy(ref+0xff6,world_ram+0xff6,2);memcpy(ref+0x11e8,world_ram+0x11e8,0x24ee - 0x11e8);memcpy(ref+0x272c,world_ram+0x272c,6);memcpy(ref+0x7bc6,world_ram+0x7bc6,0x110+16*1024);memcpy(ref+0x6340,world_ram+0x6340,8);ref[0xccd6]=world_ram[0xccd6];
            put(ref,2,0);put(ref,0xeb6,w(world_ram,0xeb6));lng(ref,0x1024,0xff7cd6);lng(ref,0xe12,0xff7cd6+12*32+12);put(ref,0x1028,0);ref[0x1074]=0;lng(ref,0x3e,0xffe000);put(ref,0x42,1);put(ref,0x2912,0);ref[0x2e]=pad;ref[0x32]=prev;
            ZTCpu c={0};c.ram=ref;c.rom=rom;c.rom_len=sizeof rom;c.a[6]=0xff8000;c.a[7]=0xfff000;c.irq_at=INT64_MAX;c.step_limit=500000;c.io_read=io_read;c.io_write=io_write;c.raster_hook=reference_hook;
            prefix_end=weapon_end=inventory_end=ncmd=pending=0;module_dispatch(&c,0xece2);assert(!c.fault&&c.a[7]==0xfff004&&inventory_end>=0xffe000&&prefix_end==inventory_end+32&&weapon_end>=prefix_end);
            ZtMpWeaponEvent e={0};unsigned before=w(private_ram,0x1038);assert(zt_mp_weapon_step(world_ram,&life,&roster[0],0,1,roster,0,pad,prev,rom,sizeof rom,&e)==1);
            assert(!pending&&e.sound_count==ncmd);for(unsigned i=0;i<ncmd;i++){assert(e.sounds[i]==ids[i]&&e.sound_preempt[i]==preempt[i]&&e.sound_hold[i]==holds[i]);matched+=preempt[i];}
            if(ncmd){ZtMpCombatWorld v={0};v.clock=(ZtMpActorClock){1,16,1};v.result.weapons[0]=e;v.result.weapon_listeners[0]=1;ZtMpCombatAudioCursor cursor={0};assert(zt_mp_combat_audio(&v,0,&cursor,sink,NULL)==1);assert(zt_mp_combat_audio(&v,0,&cursor,sink,NULL)==0);}
            assert(e.inventory_valid&&e.boundary_valid&&e.inventory_count==(inventory_end-0xffe000)/8&&e.sprite_count==(weapon_end-prefix_end)/8);
            assert(!memcmp(e.inventory_sat,ref+0xe000,8*e.inventory_count));assert(!memcmp(e.boundary_sat,ref+inventory_end-0xff0000,32));assert(!memcmp(e.sprite_sat,ref+prefix_end-0xff0000,8*e.sprite_count));
            assert(!memcmp(private_ram+0x1036,ref+0x1036,0x1068 - 0x1036));assert(!memcmp(world_ram+0x11e8,ref+0x11e8,0x24ee - 0x11e8));assert(!memcmp(world_ram+6,ref+6,4));
            shots+=w(private_ram,0x1038)<before;weapon_sprites+=e.sprite_count;cases++;
        }
    }
    assert(shots&&weapon_sprites&&matched);printf("PASS %u native priority weapon commands with exact audio journal metadata\n",matched);printf("PASS %u direct ECE2 prefix comparisons, %u weapon SAT records, %u ammo debits; inventory, four boundary records, weapon descriptors, RNG and actor pool\n",cases,weapon_sprites,shots);return 0;
}
