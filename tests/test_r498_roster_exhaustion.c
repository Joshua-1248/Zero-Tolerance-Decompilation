/* R504 replaces the historical R498 shared roster with private pools. */
#include "../new/multiplayer/zt_mp_mode.c"
#include "retail_rom_check.h"
#include <assert.h>
static void dead(ZtMpCombatMember *a){a->alive=0;put(a->ram,0xde4,0);put(a->ram,0xde6,0);put(a->ram,0xde2,1);}
static void choose(ZtMpMode*m,unsigned id,unsigned ch){
 PrivateSuccessor*p=&m->successors[id];assert(p->sequence&&(p->available&(1u<<ch)));uint64_t tick=m->session.ticks;ZtMpCommand cmd[36]={0};
 for(unsigned t=0;t<1800&&p->sequence;t++){memset(cmd,0,sizeof cmd);if(zt_mp_boot_successor_roster(p->sequence)&&p->roster_fields%60>=30&&p->roster_fields%60<38){if(word(p->game->ram,0x1030)==ch)cmd[id].pad=16;else cmd[id].pad=1;}assert(zt_mp_mode_vblank(m,cmd)==1);}
 ZtMpCombatMember*a=m->session.actors[id];assert(!p->sequence&&!m->ending&&a->alive&&word(a->ram,0x1030)==ch&&word(a->ram,0xde4)==100&&m->session.ticks>tick);
}
int main(int argc,char**argv){assert(argc==2);setvbuf(stdout,NULL,_IONBF,0);uint8_t *rom=malloc(2097152);FILE*f=fopen(argv[1],"rb");assert(rom&&f&&fread(rom,1,2097152,f)==2097152&&fgetc(f)==EOF);fclose(f);assert(zt_test_is_exact_retail_rom(rom,2097152));
 for(unsigned ex=0;ex<2;ex++){
  ZtMpSetup s;zt_mp_defaults(&s);s.enabled=1;s.deathmatch=0;s.level=0;s.humans=2;s.bots=0;s.character[0]=s.character[1]=0;
  ZtMpMode*m=zt_mp_mode_start(rom,2097152,&s,ex,0,100,1);assert(m);ZtMpCombatMember*a=m->session.actors[0],*b=m->session.actors[1];ZtMpCommand cmd[36]={0};assert(zt_mp_mode_cheat_toggle(m,1,ZT_MP_CHEAT_INVINCIBLE));
  dead(a);assert(zt_mp_mode_tick(m,cmd)==1&&m->successors[0].available==30);choose(m,0,1);
  assert(m->retired_characters[0]==1&&m->retired_characters[1]==0&&b->ram[0x28ec]);
  ZtMpCombatWorld*w=m->session.worlds[0].context;w->pending_transition.countdown=1;assert(zt_mp_mode_tick(m,cmd)==1&&m->region_sequence);for(unsigned v=0;v<1000&&m->region_sequence;v++){cmd[0].pad=v%60>=40&&v%60<48?16:0;assert(zt_mp_mode_vblank(m,cmd)==1);}cmd[0].pad=0;
  assert(!m->ending&&m->world.level==16&&m->retired_characters[0]==1&&!m->retired_characters[1]&&!a->ram[0x28ec]&&b->ram[0x28ec]);
  for(unsigned ch=2;ch<5;ch++){dead(a);assert(zt_mp_mode_tick(m,cmd)==1&&m->successors[0].sequence);choose(m,0,ch);assert(!m->retired_characters[1]);}
  dead(a);assert(zt_mp_mode_tick(m,cmd)==1&&!m->ending&&m->successors[0].sequence&&!m->successors[0].available&&m->retired_characters[0]==31&&b->alive);uint64_t tick=m->session.ticks;unsigned frames=0;
  for(unsigned v=0;v<1600&&m->successors[0].sequence;v++){memset(cmd,0,sizeof cmd);cmd[0].pad=v>300&&v%60<8?16:0;assert(zt_mp_mode_vblank(m,cmd)==1&&!m->ending);if(m->successors[0].sequence&&v%20==0){const uint32_t*p;unsigned x,y;assert(zt_mp_mode_frame(m,&p,&x,&y)&&x==640&&y==224&&zt_mp_mode_view(m,1)&&!zt_mp_mode_view(m,0));frames++;}}
  assert(!m->successors[0].sequence&&!a->alive&&b->alive&&m->session.ticks>tick&&m->retired_characters[1]==0);printf("PASS expanded=%u private full exhaustion, %u private terminal frames, region persistence, surviving player retained\n",ex,frames);
  dead(b);memset(cmd,0,sizeof cmd);assert(zt_mp_mode_tick(m,cmd)==1&&!m->ending&&m->successors[1].available==30);choose(m,1,1);assert(!a->alive&&b->alive&&m->retired_characters[1]==1);
  /* Directed final remaining character: no reserves for either player. */
  m->retired_characters[1]=29;dead(b);assert(zt_mp_mode_tick(m,cmd)==1&&m->ending&&m->defeat&&m->retired_characters[1]==31);int rc=1;for(unsigned v=0;v<2000&&rc==1;v++){cmd[1].pad=v>250&&v%60<8?16:0;rc=zt_mp_mode_vblank(m,cmd);assert(rc>=0);}assert(rc==0&&m->session.finished);zt_mp_mode_stop(m);printf("PASS private reserve prevents premature team defeat; exhausted team native game over expanded=%u\n",ex);
 }
 free(rom);return 0;}
