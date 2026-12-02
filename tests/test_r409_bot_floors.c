/* Synthetic 16-floor maps with native movement, tile event and floor step.
 * Only the direction table and layout are fabricated; no forced movement. */
#include "../new/multiplayer/zt_mp_weapon.h"
#include "../new/multiplayer/zt_mp_gameplay.h"
#include <assert.h>
#include <math.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
static uint8_t world[65536],rom[2097152],ram[2][65536];
static ZtMpActorLife life;
static ZtMpCombatMember roster[36];
static ZtMpBotNav nav;
#ifdef ZT_NATIVE_NAV_TEST
/* Keep this navigation fixture's no-sight contract when linking the full engine. */
#define zt_mp_actor_sight __wrap_zt_mp_actor_sight
#endif
int zt_mp_actor_sight(const uint8_t*w,const uint8_t*r,size_t n,unsigned f,unsigned tx,unsigned ty,unsigned x,unsigned y){(void)w;(void)r;(void)n;(void)f;(void)tx;(void)ty;(void)x;(void)y;return 0;}

#ifndef ZT_NATIVE_NAV_TEST
int zt_mp_native_effects_available(void){return 0;}
#else
#undef zt_mp_actor_sight
#endif
static void put(uint8_t*r,unsigned a,unsigned v){r[a]=v>>8;r[a+1]=v;}
static unsigned get(const uint8_t*r,unsigned a){return 256u*r[a]+r[a+1];}
static void lng(uint8_t*r,unsigned a,unsigned v){put(r,a,v>>16);put(r,a+2,v);}
static unsigned grid(unsigned f){return 0x7cd6+1024*f;}
static unsigned cell(unsigned x,unsigned y){return y*32+x;}
static unsigned pos(unsigned c){return c*256+128;}
static void tile(unsigned f,unsigned x,unsigned y,unsigned cls){world[grid(f)+cell(x,y)]=cls;world[0x7bc6+cls]=cls;}
static unsigned at(void){return cell(get(ram[1],0xdec)>>8,get(ram[1],0xdee)>>8);}
static void place(unsigned i,unsigned f,unsigned x,unsigned y,unsigned a){uint8_t*r=ram[i];put(r,0x1028,f);put(r,0xdec,pos(x));put(r,0xdee,pos(y));put(r,0xe04,a);put(r,0xe00,get(rom,0x8124+4*a));put(r,0xe02,get(rom,0x8126+4*a));lng(r,0x1024,0xff0000+grid(f));lng(r,0xe16,0xff0000+grid(f)+cell(x,y));}
static void reset(void){memset(world,0,sizeof world);memset(rom,0,sizeof rom);memset(ram,0,sizeof ram);memset(&nav,0,sizeof nav);memset(world+grid(0),1,16*1024);world[0x7bc7]=1;rom[0xe23f]=1;lng(world,0xec2,ZT_EVENT_QUEUE_START_R14);for(unsigned a=0;a<512;a++){double rad=6.283185307179586*a/512.;put(rom,0x8124+4*a,(unsigned)(int)lround(256*sin(rad)));put(rom,0x8126+4*a,(unsigned)(int)lround(-256*cos(rad)));}for(unsigned i=0;i<2;i++){roster[i].ram=ram[i];roster[i].alive=1;}}
#ifdef ZT_NATIVE_NAV_TEST
#define zt_mp_floor_step(w,r,s) zt_mp_floor_step_rom(w,r,rom,sizeof rom,s)
#endif
static unsigned sounds,changes;
static void tick(unsigned dm){ZtMpCommand c={0};ZtMpTileResult result;unsigned snd=0,f=ram[1][0x1029];assert(zt_mp_bot_command_nav(world,&life,roster,1,3,dm,1,rom,sizeof rom,&nav,&c));assert(c.pad==0||c.pad==1||c.pad==4||c.pad==8||c.pad==16);if(abs((int16_t)get(ram[1],0x1170))==1)assert(c.pad==0);assert(zt_mp_gameplay_command(world,ram[1],rom,sizeof rom,1,&c,&result));assert(zt_mp_floor_step(world,ram[1],&snd));memcpy(ram[1]+0xe16,ram[1]+0xe12,4);sounds+=snd==111;changes+=f!=ram[1][0x1029];}
static void lift(void){reset();for(unsigned f=0;f<2;f++){for(unsigned x=9;x<=14;x++)tile(f,x,10,0);tile(f,11,10,f?85:86);}place(1,0,9,10,128);place(0,1,14,10,384);sounds=changes=0;for(unsigned i=0;i<300&&(!changes||abs((int16_t)get(ram[1],0x1170))==1);i++)tick(0);assert(changes==1&&sounds==1&&ram[1][0x1029]==1&&at()==cell(11,10));/* Immediately reverse the desired floor while still inside the lift. */place(0,0,9,10,128);unsigned left=0;for(unsigned i=0;i<400&&changes<2;i++){tick(0);if(at()!=cell(11,10))left=1;}assert(left&&changes==2&&sounds==2&&ram[1][0x1029]==0);puts("PASS native movement into elevator, idle ride, exit, re-entry and reverse trip");}
static void stair(unsigned p,unsigned q,unsigned axis,unsigned high,unsigned down){reset();unsigned f=down?1:0,g=1-f;unsigned sx=11,sy=11,ax=sx,ay=sy;/* approach along trigger axis from its non-trigger half. */if(axis)ay+=high?-1:1;else ax+=high?-1:1;unsigned bx=ax,by=ay;if(axis)bx--;else by--;tile(f,bx,by,0);tile(f,ax,ay,down?21:22);tile(f,sx,sy,p);tile(g,sx,sy,q);tile(g,sx+1,sy,0);tile(g,sx+2,sy,0);place(1,f,bx,by,axis?128:256);place(0,g,sx+2,sy,0);sounds=changes=0;for(unsigned i=0;i<400&&!changes;i++)tick(0);if(changes!=1)fprintf(stderr,"stair %u failed at (%u,%u), h=%d goal=%u waypoint=%u\n",p,get(ram[1],0xdec),get(ram[1],0xdee),(int16_t)get(ram[1],0x116e),nav.goal,nav.waypoint);assert(changes==1&&sounds==0&&ram[1][0x1029]==g);}
int main(void){lift();stair(23,63,0,0,0);stair(63,23,0,1,0);stair(71,79,1,0,0);stair(79,71,1,1,0);stair(23,63,0,1,1);stair(63,23,0,0,1);stair(71,79,1,1,1);stair(79,71,1,0,1);puts("PASS four staircase trigger orientations in both floor directions via a landing and real movement");return 0;}
