#include "../src/multiplayer/zt_mp_weapon.h"
#include "../src/multiplayer/zt_mp_gameplay.h"
#include "retail_rom_check.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static uint8_t world[65536],rom[2097152],ram[2][65536];
static ZtMpActorLife life;
static ZtMpCombatMember roster[36];
static ZtMpBotNav nav;
static unsigned visible=1;
int zt_mp_actor_sight(const uint8_t*w,const uint8_t*r,size_t n,unsigned f,unsigned tx,unsigned ty,unsigned x,unsigned y){(void)w;(void)r;(void)n;(void)f;(void)tx;(void)ty;(void)x;(void)y;return visible;}
int zt_mp_native_effects_available(void){return 1;}
static void put(uint8_t*r,unsigned a,unsigned v){r[a]=v>>8;r[a+1]=v;}
static unsigned word(const uint8_t*r,unsigned a){return (unsigned)r[a]*256u+r[a+1];}
static unsigned cell(unsigned x,unsigned y){return y*32+x;}
static unsigned pos(unsigned x){return x*256+128;}
static void place(unsigned i,unsigned x,unsigned y){put(ram[i],0xdec,x);put(ram[i],0xdee,y);}
static ZtMpCommand command(void){ZtMpCommand c={0};memset(&nav,0,sizeof nav);assert(zt_mp_bot_command_nav(world,&life,roster,1,3,1,1,rom,sizeof rom,&nav,&c));return c;}
int main(int argc,char**argv){assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom);fclose(f);assert(zt_test_is_exact_retail_rom(rom,sizeof rom));
    for(unsigned i=0;i<2;i++){roster[i].ram=ram[i];roster[i].alive=1;put(ram[i],0xe04,128);ram[i][0x1051]=255;}
    place(1,pos(10),pos(10));unsigned checks=0;
    for(unsigned ch=0;ch<5;ch++)for(unsigned d=1;d<=256;d++){
        put(ram[1],0x1030,ch);place(0,pos(10)+d,pos(10));ZtMpCommand c=command();
        /* Independent cardinal native projection ($120B0,$120C2). */
        unsigned reciprocal=65536/(4*d);int expected=reciprocal>(ch==3?100u:160u)&&reciprocal<=32767u;
        assert(!!(c.pad&16)==expected);if(!expected)assert(c.pad==1);checks++;
    }
    put(ram[1],0x1030,0);place(0,pos(10)+80,pos(10));put(ram[1],0xe04,112);assert(!(command().pad&16));put(ram[1],0xe04,128);
    visible=0;assert(!(command().pad&16));visible=1;
    /* A ground shotgun pickup at a reachable graph goal. */
    world[0x7bc6+2]=0x20;world[0x7cd6+cell(10,12)]=2;
    assert(!(command().pad&16)&&nav.goal==cell(10,12)+1);
    put(ram[1],0x1030,3);assert(command().pad==16); /* Tony ignores stockpile */
    put(ram[1],0x1030,0);put(ram[1],0x1036,8);put(ram[1],0x1038,0x6300);assert(command().pad==16);
    put(ram[1],0x1038,0x0200);assert(!(command().pad&16)&&nav.goal==cell(10,12)+1);
    world[0x7cd6+cell(10,12)]=0;put(ram[1],0x1036,0);put(ram[1],0x1038,0);put(ram[1],0x103a,8);put(ram[1],0x103c,0x200);assert(command().pad==32);
    ram[1][0x32]=32;assert(command().pad==0);ram[1][0x32]=0;
    struct zt_native_bank bank={0};bank.bank.reserved=14;bank.bank.items[9].kind=10;bank.bank.items[9].amount=0x200;roster[1].bank=&bank;assert(command().pad==32);roster[1].bank=NULL;
    memset(ram[1],0,sizeof ram[1]);place(1,pos(10),pos(10));put(ram[1],0xe04,128);put(ram[1],0xe2a,6);zt_mp_death_camera_tick(ram[1],rom,1);assert(word(ram[1],0xde2)==1&&word(ram[1],0xe2a)==0);
    for(unsigned i=1;i<=35;i++){zt_mp_death_camera_tick(ram[1],rom,0);ZTR158Pose p;zt_mp_camera_visual_pose(ram[1],NULL,1.0,&p);assert(p.vertical==-(int)(4*(i>7?7:i)));assert(word(ram[1],0xe1c)==(uint16_t)-28);assert(word(ram[1],0xe24)==99);assert(word(ram[1],0xde2)==(i>=29?30:i+1));}
    /* Native airborne acceleration is allowed to finish before lowering. */
    memset(ram[1],0,sizeof ram[1]);place(1,pos(10),pos(10));put(ram[1],0xe04,128);put(ram[1],0xe1a,12);put(ram[1],0xe20,2);zt_mp_death_camera_tick(ram[1],rom,1);for(unsigned i=0;i<30;i++)zt_mp_death_camera_tick(ram[1],rom,0);assert(word(ram[1],0xe1a)==(uint16_t)-28);
    puts("PASS stockpile priority, Tony exception, stock level, native weapon cycle, expanded bank, death camera trajectory and airborne landing");printf("PASS %u native cardinal fist range cases\n",checks);return 0;
}
