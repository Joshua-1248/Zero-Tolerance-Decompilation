/* Independent native context prerequisite, not a shared multiplayer backend. */
#include "native_game_r158.h"
#include "retail_rom_check.h"
#include "../new/multiplayer/zt_mp_native_observe.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static uint8_t rom[2097152];
static void step(ZTR158Game*g,unsigned pad){assert(zt_r158_game_vblank(g,(uint8_t)pad,0)==ZT_R158_AT_VBLANK&&!g->cpu.fault);}
static ZTR158Game*boot(unsigned slot){ZTR158Game*g=calloc(1,sizeof *g);assert(g);assert(!zt_r164_game_init_boot(g,rom,sizeof rom));g->skip_intro_parts=1;assert(zt_r158_game_start(g)==ZT_R158_AT_VBLANK);for(unsigned i=0;i<1800&&zt_r165_game_intro_stage(g)!=5;i++)step(g,0);assert(zt_r165_game_intro_stage(g)==5);unsigned selected=0;for(unsigned i=0;i<2600&&!zt_r164_in_gameplay(g);i++){unsigned sp=g->cpu.a[7]&65535u;for(unsigned j=sp;j<65532u&&j<sp+160u;j+=2)if(RD32(&g->cpu,0xff0000u+j)==0xe10){g->ram[0x28fc]=(uint8_t)slot;selected=1;break;}step(g,i%68<8?128:0);}assert(selected&&zt_r164_in_gameplay(g)&&g->ram[0x28fc]==slot&&!g->cheats.no_clip);return g;}
static unsigned cell(const ZtMpNativeObservation*o){return (o->player.y>>8)*32+(o->player.x>>8);}
int main(int argc,char**argv){assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom&&fgetc(f)==EOF);fclose(f);assert(zt_test_is_exact_retail_rom(rom,sizeof rom));
 unsigned slots[]={0,1,2,3,0x10,0x11,0x15,0x16,0x20,0x21,0x22,0x23};unsigned reached=0,eligible=0,groups=0;
 for(unsigned i=0;i<sizeof slots/sizeof slots[0];i++){ZTR158Game*g=boot(slots[i]);ZtMpNativeObservation o;for(unsigned t=0;t<120;t++)step(g,0);assert(zt_mp_native_observe(g,&o));unsigned start=cell(&o);assert(o.world.level==slots[i]);assert(o.player.x==g->head_pose[1][0]&&o.player.y==g->head_pose[1][1]&&o.player.heading==g->head_pose[1][2]);
  uint8_t passable[1024];memcpy(passable,o.world.passable,1024);if(o.world.shape[start]>=6)passable[start]=1;unsigned goal=1024,next;for(unsigned k=0;k<1024;k++){int dx=(int)(k%32)-(int)(start%32),dy=(int)(k/32)-(int)(start/32);if(dx*dx+dy*dy!=1)continue;if(zt_mp_bot_route(passable,start,k,1024,&next)){goal=k;break;}}if(goal>=1024){printf("slot=%02x start=%u shape=%u no eligible adjacent goal\n",slots[i],start,o.world.shape[start]);zt_r158_game_stop(g);free(g);continue;}eligible++;
  ZtMpNativePilot pilot={0};unsigned result=0,t;uint64_t last=UINT64_MAX;ZtMpCommand cmd={0};for(t=0;t<1500;t++){assert(zt_mp_native_observe(g,&o));if(o.tick!=last){last=o.tick;result=zt_mp_native_walk(&pilot,&o,rom,sizeof rom,goal,&cmd);if(result!=1)break;}step(g,cmd.pad);}
  printf("slot=%02x start=%u goal=%u final=%u result=%u frames=%u pose=%u,%u heading=%u health=%u\n",slots[i],start,goal,cell(&o),result,t,o.player.x,o.player.y,o.player.heading,o.player.health);fflush(stdout);if(result==2){assert(cell(&o)==goal);reached++;groups|=1u<<(slots[i]>>4);}assert(!g->cheats.no_clip&&!g->cpu.fault);zt_r158_game_stop(g);free(g);
 }printf("reached=%u/%u eligible, environments=%u\n",reached,eligible,groups);return reached==eligible&&eligible>0?0:1;}
