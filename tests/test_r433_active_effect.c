/* Direct original $2404 active-effect, activation and injury comparisons. */
#define main r388_main_unused
#include "test_r388_gameplay.c"
#undef main
extern void module_dispatch(ZTCpu *,uint32_t);
static unsigned prefix_end,weapon_end,inventory_end,sound_count,sounds[16];
#include "../src/multiplayer/zt_mp_hud.h"
#include "../src/multiplayer/zt_mp_weapon.h"
static void tail_reference(ZTCpu*c){
    if(c->last_pc==0xd740||c->last_pc==0xd760){assert(sound_count<16);sounds[sound_count++]=c->d[0]&65535u;}
    if(c->last_pc==0xecea)inventory_end=c->a[2];
    if(c->last_pc==0xed36)prefix_end=RD32(c,0xff003e);
    if(c->last_pc==0xed3a)weapon_end=RD32(c,0xff003e);
}
int main(int argc,char**argv){
    assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom&&fgetc(f)==EOF);fclose(f);assert(zt_test_is_exact_retail_rom(rom,sizeof rom));
    unsigned cases=0,records=0,injuries=0,events=0,activations=0,secondary=0;
    ZTNativeMenuVDP *v=calloc(1,sizeof *v);assert(v);
    for(unsigned prop=39;prop<=40;prop++)for(unsigned posture=0;posture<2;posture++)for(unsigned yaw=0;yaw<512;yaw+=64)for(unsigned effect=0;effect<2;effect++){
        unsigned floor=0,grid=0x7cd6,x=3200,y=3200,cell=grid+12*32+12;
        init_world(world_ram,16);init_member(private_ram,16,floor,0,x,y);
        put(private_ram,0xe04,yaw);put(private_ram,0xe00,w(rom,0x8124+4*yaw));put(private_ram,0xe02,w(rom,0x8126+4*yaw));
        put(private_ram,0xe1a,posture?0xfff0:0);private_ram[0x1051]=255;private_ram[0x1077]=3;
        world_ram[cell]=100;world_ram[0x7bc6+100]=(uint8_t)prop;
        ZtMpActorLife life={0};assert(zt_mp_pool_refresh(world_ram,&life));ZtMpCombatMember roster[36]={{0}};roster[0]=(ZtMpCombatMember){private_ram,NULL,1};
        memcpy(ref,private_ram,65536);memcpy(ref+6,world_ram+6,4);ref[cell]=100;ref[0x7bc6+100]=(uint8_t)prop;
        ZTCpu c={0};c.ram=ref;c.rom=rom;c.rom_len=sizeof rom;c.a[6]=0xff8000;c.a[7]=0xfff000;c.a[0]=0xff0000+cell;c.irq_at=INT64_MAX;c.step_limit=500000;c.io_read=io_read;c.io_write=io_write;
        module_dispatch(&c,0xe3f8);assert(!c.fault&&c.a[7]==0xfff004);
        unsigned a=0,ss=0;assert(zt_mp_ground_contact(world_ram,&roster[0],0,rom,sizeof rom,&a,&ss)==0&&!a&&!ss);assert(!memcmp(private_ram+0x1074,ref+0x1074,14)&&!memcmp(world_ram+6,ref+6,4)&&private_ram[0x1074]);activations++;
        /* Secondary effect: seed state with original 28B4; actor delivery
         * itself is not tested or claimed. */
        if(effect){c.a[7]=0xfff000;c.d[0]=288;module_dispatch(&c,0x28b4);assert(!c.fault&&c.a[7]==0xfff004);memcpy(private_ram+0x1074,ref+0x1074,14);assert(private_ram[0x107d]);}
        for(unsigned tick=0;tick<40;tick++){
            memcpy(ref,private_ram,65536);memcpy(ref+6,world_ram+6,4);memcpy(ref+0xff6,world_ram+0xff6,2);memcpy(ref+0x11e8,world_ram+0x11e8,0x24ee - 0x11e8);memcpy(ref+0x272c,world_ram+0x272c,6);memcpy(ref+0x7bc6,world_ram+0x7bc6,0x110+16*1024);memcpy(ref+0x6340,world_ram+0x6340,8);
            put(ref,2,0);put(ref,0xeb6,w(world_ram,0xeb6));lng(ref,0x1024,0xff0000+grid);lng(ref,0xe12,0xff0000+cell);put(ref,0x1028,floor);lng(ref,0x3e,0xffe000);put(ref,0x42,1);put(ref,0x2912,0);
            c=(ZTCpu){0};c.ram=ref;c.rom=rom;c.rom_len=sizeof rom;c.a[6]=0xff8000;c.a[7]=0xfff000;c.irq_at=INT64_MAX;c.step_limit=500000;c.io_read=io_read;c.io_write=io_write;c.raster_hook=tail_reference;
            sound_count=prefix_end=weapon_end=inventory_end=0;module_dispatch(&c,0xece2);assert(!c.fault&&c.a[7]==0xfff004&&weapon_end>=prefix_end);
            unsigned end=RD32(&c,0xff003e);assert(end>=weapon_end&&(end-weapon_end)%8==0);
            unsigned hp=w(private_ram,0xde4);ZtMpWeaponEvent e={0};assert(zt_mp_weapon_step(world_ram,&life,&roster[0],0,1,roster,0,0,0,rom,sizeof rom,&e)==1);
            assert(e.tail_count==(end-weapon_end)/8&&!memcmp(e.tail_sat,ref+weapon_end-0xff0000,8*e.tail_count));assert(!memcmp(private_ram+0x1074,ref+0x1074,14));assert(!memcmp(world_ram+6,ref+6,4));
            assert(e.sound_count==sound_count);for(unsigned j=0;j<sound_count;j++)assert(e.sounds[j]==sounds[j]);
            static const unsigned fields[]={0xde4,0xde6,0xdf0,0xdf2,0xe1c,0xe20,0xe24,0x1072};for(unsigned j=0;j<sizeof fields/sizeof *fields;j++)assert(w(private_ram,fields[j])==w(ref,fields[j]));
            memset(v,0,sizeof *v);v->reg[5]=0x70;assert(zt_mp_hud_weapon_apply(v,rom,sizeof rom,&e));for(unsigned j=0;j<e.tail_count;j++)if((w(e.tail_sat[j],4)&0x7ff)>=0x545)assert(!memcmp(v->vram+0xa8a0,rom+0x16e058,1472));
            injuries+=hp!=w(private_ram,0xde4);records+=e.tail_count;events+=e.sound_count;cases++;secondary+=effect&&private_ram[0x107d]!=0;
        }
    }
    assert(injuries&&records&&events&&secondary);printf("PASS %u native activations, %u native active-effect comparisons, %u health changes, %u tail sprites, %u sound commands, %u secondary-effect frames\n",activations,cases,injuries,records,events,secondary);
    for(unsigned flag=0;flag<3;flag++){
        unsigned cell=0x7cd6+12*32+12;init_world(world_ram,16);init_member(private_ram,16,0,0,3200,3200);private_ram[0x1051]=255;private_ram[0x1074]=255;private_ram[0x1077]=3;private_ram[0x1078]=9;world_ram[cell]=100;world_ram[0x7bc6+100]=40;
        ZtMpActorLife life={0};assert(zt_mp_pool_refresh(world_ram,&life));ZtMpCombatMember roster[36]={{0}};roster[0]=(ZtMpCombatMember){private_ram,NULL,1};ZtMpWeaponEvent e;
        unsigned f=flag==0?0:flag==1?ZT_MP_CHEAT_INVINCIBLE:ZT_MP_CHEAT_HEALTH;zt_mp_weapon_cheat_scope(f);assert(zt_mp_weapon_step(world_ram,&life,&roster[0],0,1,roster,0,0,0,rom,sizeof rom,&e)==1);zt_mp_weapon_cheat_scope(0);
        assert(w(private_ram,0xde4)==(flag?100:85));assert(private_ram[0x1078]==10&&private_ram[0x1079]==1);if(flag==1)assert(!w(private_ram,0xdf0)&&!w(private_ram,0x1072));
    }
    puts("PASS invincibility and infinite-health injury handling");
    for(unsigned q=1;q<=2;q++)for(unsigned cheat=0;cheat<2;cheat++){
        unsigned cell=0x7cd6+12*32+12;init_world(world_ram,16);init_member(private_ram,16,0,0,3200,3200);private_ram[0x1051]=255;private_ram[0x1074]=255;private_ram[0x1077]=3;private_ram[0x1078]=9;world_ram[cell]=100;world_ram[0x7bc6+100]=40;
        put(private_ram,0x1036,3);put(private_ram,0x1038,256*q);private_ram[0x104f]=1;put(private_ram,0x1064,0);
        struct zt_native_bank bank;assert(!zt_native_import(&bank,private_ram,65536,rom,sizeof rom));assert(!zt_scroll_init(&bank.bank.cursor,7,9));assert(!zt_native_publish(&bank,private_ram,65536,rom,sizeof rom));assert(w(private_ram,0x1064)==5);private_ram[0x1050]=0;private_ram[0x1051]=255;
        ZtMpActorLife life={0};assert(zt_mp_pool_refresh(world_ram,&life));ZtMpCombatMember roster[36]={{0}};roster[0]=(ZtMpCombatMember){private_ram,&bank,1};ZtMpWeaponEvent e;
        zt_mp_weapon_cheat_scope(cheat?ZT_MP_CHEAT_INVINCIBLE:0);assert(zt_mp_weapon_step(world_ram,&life,&roster[0],0,1,roster,0,0,0,rom,sizeof rom,&e)==1);zt_mp_weapon_cheat_scope(0);
        unsigned amount=0;for(unsigned j=0;j<15;j++)if(bank.bank.items[j].kind==3)amount=bank.bank.items[j].amount;
        assert(amount==256*(q-(cheat?0:1))&&w(private_ram,0xde4)==100&&w(private_ram,0x1064)==((q==2||cheat)?5:65535));
    }
    puts("PASS four hidden-vest debit, depletion and invincibility cases");free(v);return 0;
}
