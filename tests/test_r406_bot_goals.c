/* ROM-free command-level fixture: native geometry/sight is mocked, not retail gameplay. */
#include "../src/multiplayer/zt_mp_weapon.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static uint8_t world[65536],rom[2097152],ram[3][65536];
static ZtMpActorLife life;
static ZtMpCombatMember roster[36];
static unsigned visible_x;
int zt_mp_actor_sight(const uint8_t *w,const uint8_t *r,size_t len,unsigned floor,unsigned tx,unsigned ty,unsigned x,unsigned y){(void)w;(void)r;(void)len;(void)floor;(void)ty;(void)x;(void)y;return tx==visible_x;}
int zt_mp_native_effects_available(void){return 0;}
static void put(uint8_t*r,unsigned a,unsigned v){r[a]=v>>8;r[a+1]=v;}
static unsigned pos(unsigned c){return c*256+128;}
static void actor(unsigned i,unsigned x,unsigned y){roster[i].ram=ram[i];roster[i].alive=1;put(ram[i],0xdec,pos(x));put(ram[i],0xdee,pos(y));put(ram[i],0xe04,128);}
static void enemy(unsigned i,unsigned x,unsigned y){uint8_t *a=life.snapshot.record[i];life.snapshot.order[i]=i;put(a,4,0x40);put(a,32,pos(x));put(a,34,pos(y));put(a,54,100);}
static unsigned command(unsigned bot,unsigned dm,uint64_t members){ZtMpCommand c={0};assert(zt_mp_bot_command(world,&life,roster,bot,members,dm,rom,sizeof rom,&c));return c.pad;}
int main(void){
    memset(world+0x7cd6,1,1024);world[0x7bc7]=1;rom[0xe23f]=1;
    rom[0x11c1c+8]=8; /* Synthetic ROM: mark kind 8 as a firearm in native attributes. */
    for(unsigned x=10;x<=15;x++)world[0x7cd6+320+x]=0;
    world[0x7cd6+320+8]=0; /* isolated west enemy */
    put(rom,0x8124+4*128,256);put(rom,0x8124+4*384,(unsigned)-256);
    actor(0,15,10);actor(1,10,10);actor(2,8,10);
    put(ram[1],0x1036,8);put(ram[1],0x1038,10);
    enemy(0,8,10);enemy(1,14,10);life.snapshot.count=2;
    assert(command(1,0,3)==1); /* nearer blocked hostile cannot mask reachable hostile */
    life.snapshot.count=1;assert(command(1,0,3)==1); /* follow human instead */
    visible_x=pos(8);put(ram[1],0xe04,384);assert(command(1,0,3)==16); /* visible gun target across barrier */
    put(ram[1],0x1038,0);put(ram[1],0xe04,128);assert(command(1,0,3)==1); /* empty gun: follow instead */
    visible_x=0;life.snapshot.count=0;put(ram[1],0x1038,10);assert(command(1,1,7)==1); /* choose reachable DM peer */
    assert(command(1,1,6)==0); /* only inaccessible peer */
    roster[0].alive=0;assert(command(1,0,3)==0); /* no live teammate */
    roster[0].alive=1;ram[0][0x1029]=1;assert(command(1,0,3)==0); /* different floor */
    puts("PASS reachable hostile, teammate fallback, visible blocked target, no ammo, DM fallback, dead and other-floor exclusions");
    return 0;
}
