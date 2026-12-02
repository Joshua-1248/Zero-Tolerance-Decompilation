/* Synthetic map, actual bot command + routing. No retail simulation. */
#include "../src/multiplayer/zt_mp_weapon.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static uint8_t world[65536],rom[2097152],ram[2][65536];
static ZtMpActorLife life;
static ZtMpCombatMember roster[36];
static ZtMpBotNav nav;
static unsigned visible;
int zt_mp_actor_sight(const uint8_t*w,const uint8_t*r,size_t n,unsigned f,unsigned tx,unsigned ty,unsigned x,unsigned y){(void)w;(void)r;(void)n;(void)f;(void)tx;(void)ty;(void)x;(void)y;return visible;}
int zt_mp_native_effects_available(void){return 0;}
static void put(uint8_t*r,unsigned a,unsigned v){r[a]=v>>8;r[a+1]=v;}
static unsigned cell(unsigned x,unsigned y){return y*32+x;}
static unsigned pos(unsigned x){return x*256+128;}
static void place(unsigned i,unsigned x,unsigned y){put(ram[i],0xdec,pos(x));put(ram[i],0xdee,pos(y));}
static unsigned cmd(unsigned dm){ZtMpCommand c={0};assert(zt_mp_bot_command_nav(world,&life,roster,1,3,dm,1,rom,sizeof rom,&nav,&c));return c.pad;}
int main(void){
    memset(world+0x7cd6,1,1024);world[0x7bc7]=1;rom[0xe23f]=1;
    for(unsigned x=10;x<=13;x++)for(unsigned y=10;y<=11;y++)world[0x7cd6+cell(x,y)]=0;
    put(rom,0x8124+4*128,256);put(rom,0x8124+4*384,(unsigned)-256);
    put(rom,0x8126+4*256,256);put(rom,0x8126,(unsigned)-256);
    for(unsigned i=0;i<2;i++){roster[i].ram=ram[i];roster[i].alive=1;put(ram[i],0xe04,128);}
    place(0,13,10);place(1,10,10);
    assert(cmd(0)==1&&nav.waypoint==cell(11,10)+1);
    for(unsigned i=0;i<11;i++)assert(cmd(0)==1);
    assert(cmd(0)==8&&nav.avoid==cell(11,10)+1&&nav.waypoint==cell(10,11)+1&&nav.cooldown==45);
    /* Avoidance expires; stationary turning does not extend it. */
    for(unsigned i=0;i<45;i++)cmd(0);
    assert(!nav.avoid&&!nav.cooldown&&nav.waypoint==cell(11,10)+1);
    memset(&nav,0,sizeof nav);assert(cmd(0)==1);
    for(unsigned i=0;i<30;i++){put(ram[1],0xdec,pos(10)+2*(i+1));assert(cmd(0)==1);assert(!nav.avoid);}
    /* Preserve first waypoint after crossing its boundary until near center. */
    put(ram[1],0xdec,11*256+4);assert(cmd(0)==1&&nav.waypoint==cell(11,10)+1);
    place(1,11,10);assert(cmd(0)==1&&nav.waypoint==cell(12,10)+1);
    /* Floor, death, scripted phase reset the navigation state. */
    nav.avoid=cell(12,10)+1;nav.cooldown=30;ram[1][0x1029]=1;
    assert(cmd(0)==0&&!nav.avoid&&nav.floor==1);
    ram[1][0x1029]=0;cmd(0);roster[1].alive=0;assert(cmd(0)==0&&!nav.active);
    roster[1].alive=1;cmd(0);put(ram[1],0xde2,1);assert(cmd(0)==0&&!nav.active);put(ram[1],0xde2,0);
    /* A visible target outside melee range must still use the route. */
    place(0,13,10);place(1,10,11);world[0x7cd6+cell(11,11)]=1;visible=1;
    memset(&nav,0,sizeof nav);assert(cmd(1)==4&&nav.waypoint==cell(10,10)+1);
    /* Invalid command cannot publish any partial nav changes. */
    ZtMpBotNav before=nav;ZtMpCommand c={0};life.snapshot.count=65;
    assert(!zt_mp_bot_command_nav(world,&life,roster,1,3,1,1,rom,sizeof rom,&nav,&c));assert(!memcmp(&nav,&before,sizeof nav));
    puts("PASS stalled forward reroute, expiry, progress, waypoint centering, phase/death/floor reset, melee routing, invalid rollback");
    return 0;
}
