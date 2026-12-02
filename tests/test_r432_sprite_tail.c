/* Compare the ordinary $2404 tail in the continuous native ECE2 path.
 * Active effects are outside this test's scope. */
#define main r388_main_unused
#include "test_r388_gameplay.c"
#undef main
extern void module_dispatch(ZTCpu *,uint32_t);
static unsigned prefix_end,weapon_end,inventory_end;
#include "../new/multiplayer/zt_mp_hud.h"
#include "../new/multiplayer/zt_mp_weapon.h"
static void tail_reference(ZTCpu*c){
    if(c->last_pc==0xecea)inventory_end=c->a[2];
    if(c->last_pc==0xed36)prefix_end=RD32(c,0xff003e);
    if(c->last_pc==0xed3a)weapon_end=RD32(c,0xff003e);
}
int main(int argc,char**argv){
    assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom&&fgetc(f)==EOF);fclose(f);assert(zt_test_is_exact_retail_rom(rom,sizeof rom));
    unsigned cases=0,records=0,visible=0,empty=0,gated=0;
    ZTNativeMenuVDP *v=calloc(1,sizeof *v);assert(v);
    for(unsigned gate=0;gate<2;gate++)for(unsigned yaw=0;yaw<512;yaw++){
        unsigned floor=yaw%16,grid=0x7cd6+floor*1024,x=3200,y=256*(1+yaw%30)+128;
        init_world(world_ram,16);init_member(private_ram,16,floor,yaw%5,x,y);
        put(private_ram,0xe04,yaw);put(private_ram,0xe00,w(rom,0x8124+4*yaw));put(private_ram,0xe02,w(rom,0x8126+4*yaw));
        put(private_ram,0x116e,(yaw%3==0)?64:(yaw%3==1)?0:0xffc0);put(private_ram,0x271a,gate);put(private_ram,0x107a,0xa55a);private_ram[0x1051]=255;
        ZtMpActorLife life={0};assert(zt_mp_pool_refresh(world_ram,&life));ZtMpCombatMember roster[36]={{0}};roster[0]=(ZtMpCombatMember){private_ram,NULL,1};
        memcpy(ref,private_ram,65536);memcpy(ref+6,world_ram+6,4);memcpy(ref+0xff6,world_ram+0xff6,2);memcpy(ref+0x11e8,world_ram+0x11e8,0x24ee - 0x11e8);memcpy(ref+0x272c,world_ram+0x272c,6);memcpy(ref+0x7bc6,world_ram+0x7bc6,0x110+16*1024);memcpy(ref+0x6340,world_ram+0x6340,8);
        put(ref,2,0);put(ref,0xeb6,w(world_ram,0xeb6));lng(ref,0x1024,0xff0000+grid);lng(ref,0xe12,0xff0000+grid+(y>>8)*32+(x>>8));put(ref,0x1028,floor);lng(ref,0x3e,0xffe000);put(ref,0x42,1);
        ZTCpu c={0};c.ram=ref;c.rom=rom;c.rom_len=sizeof rom;c.a[6]=0xff8000;c.a[7]=0xfff000;c.irq_at=INT64_MAX;c.step_limit=500000;c.io_read=io_read;c.io_write=io_write;c.raster_hook=tail_reference;
        prefix_end=weapon_end=inventory_end=0;module_dispatch(&c,0xece2);assert(!c.fault&&c.a[7]==0xfff004&&weapon_end>=prefix_end);
        unsigned end=RD32(&c,0xff003e);assert(end>=weapon_end&&(end-weapon_end)%8==0);
        ZtMpWeaponEvent e={0};assert(zt_mp_weapon_step(world_ram,&life,&roster[0],0,1,roster,0,0,0,rom,sizeof rom,&e)==1);
        assert(e.tail_count==(end-weapon_end)/8);assert(!memcmp(e.tail_sat,ref+weapon_end-0xff0000,8*e.tail_count));assert(w(private_ram,0x107a)==w(ref,0x107a));assert(!memcmp(world_ram+6,ref+6,4));
        assert(e.sprite_count==(weapon_end-prefix_end)/8);assert(!memcmp(e.sprite_sat,ref+prefix_end-0xff0000,8*e.sprite_count));
        memset(v,0,sizeof *v);v->reg[5]=0x70;assert(zt_mp_hud_weapon_apply(v,rom,sizeof rom,&e));
        if(e.tail_count){assert(!memcmp(v->vram+0xa2a0,rom+0x16da58,1536));for(unsigned j=0;j<e.tail_count;j++){const uint8_t*q=v->vram+0xe000+8*(1+e.sprite_count+j);assert(!memcmp(q,e.tail_sat[j],3)&&!memcmp(q+4,e.tail_sat[j]+4,4));}visible++;}
        else empty++;
        if(gate){assert(!e.tail_count&&w(private_ram,0x107a)==0xa55a);gated++;}
        records+=e.tail_count;cases++;
    }
    assert(visible&&empty&&gated);printf("PASS %u direct ordinary ECE2 tail comparisons, %u captured tail sprites, %u nonempty, %u empty, %u original gate skips; relocated SAT and original ROM tiles\n",cases,records,visible,empty,gated);free(v);return 0;
}
