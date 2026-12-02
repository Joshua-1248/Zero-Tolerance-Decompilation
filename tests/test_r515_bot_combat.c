#include "../new/multiplayer/zt_mp_weapon.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static uint8_t world[65536],rom[2097152],ram[3][65536];
static ZtMpActorLife life;
static ZtMpCombatMember roster[36];
static ZtMpBotNav nav;
static unsigned visible;
int zt_mp_actor_sight(const uint8_t*w,const uint8_t*r,size_t n,unsigned f,unsigned tx,unsigned ty,unsigned x,unsigned y){(void)w;(void)r;(void)n;(void)f;(void)tx;(void)ty;(void)x;(void)y;return visible;}
int zt_mp_native_effects_available(void){return 1;}
static void put(uint8_t*r,unsigned a,unsigned v){r[a]=v>>8;r[a+1]=v;}
static unsigned cell(unsigned x,unsigned y){return y*32+x;}
static unsigned pos(unsigned x){return x*256+128;}
static void place(unsigned i,unsigned x,unsigned y){put(ram[i],0xdec,x);put(ram[i],0xdee,y);}
static ZtMpCommand command(unsigned mask){ZtMpCommand c={0};assert(zt_mp_bot_command_nav(world,&life,roster,1,mask,1,1,rom,sizeof rom,&nav,&c));return c;}
int main(void){
    world[0x7bc7]=1;rom[0xe23f]=1;
    for(unsigned i=0;i<15;i++)rom[0x11c1c+i]=(i==2||i==4||i==7||i==8||i==10||i==11||i==12||i==13||i==14)?i:0;
    put(rom,0x8124+4*128,256);put(rom,0x8124+4*384,(unsigned)-256);
    put(rom,0x8126+4*256,256);put(rom,0x8126,(unsigned)-256);
    for(unsigned i=0;i<3;i++){roster[i].ram=ram[i];roster[i].alive=1;put(ram[i],0xe04,128);}
    place(1,pos(10),pos(10));place(0,pos(10)+300,pos(10));visible=1;
    assert(command(3).pad==1);
    place(0,pos(10)+90,pos(10));assert(command(3).pad==16);
    ram[1][0x32]=16;assert(command(3).pad==0);ram[1][0x32]=0;
    put(ram[1],0x105a,1);assert(command(3).pad==0);put(ram[1],0x105a,0);
    visible=0;assert(!(command(3).pad&16));visible=1;
    put(ram[1],0x1036,1);place(0,pos(10)+300,pos(10));assert(command(3).pad==1);
    put(ram[1],0x1036,7);put(ram[1],0x1038,1);assert(command(3).pad==16);
    put(ram[1],0x1036,8);put(ram[1],0xe04,120);ZtMpCommand c=command(3);assert(c.pad==128&&(c.flags&ZT_MP_CMD_DIRECT_YAW)&&c.turn>0);
    put(ram[1],0xe04,128);assert(command(3).pad==16);
    memset(&nav,0,sizeof nav);memset(world+0x7cd6,1,1024);visible=0;
    for(unsigned y=10;y<=13;y++)world[0x7cd6+cell(10,y)]=0;
    world[0x7cd6+cell(11,11)]=world[0x7cd6+cell(12,11)]=world[0x7cd6+cell(12,10)]=0;
    place(0,pos(12),pos(10));place(2,pos(10),pos(13));put(ram[1],0xe04,256);
    c=command(7);assert(c.pad==1&&nav.goal==cell(10,13)+1&&nav.waypoint==cell(10,11)+1);
    puts("PASS melee approach, attack range, fire cooldown, visibility, passive slot, grenade, analog aim, graph target cost");
}
