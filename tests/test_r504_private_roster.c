#include "../new/multiplayer/zt_mp_mode.c"
#include "retail_rom_check.h"
#include <assert.h>
static void dead(ZtMpCombatMember*a){a->alive=0;put(a->ram,0xde4,0);put(a->ram,0xde6,0);put(a->ram,0xde2,1);}
static void menu_cmd(ZtMpMode*m,unsigned id,unsigned target,ZtMpCommand *cmd){PrivateSuccessor*p=&m->successors[id];if(p->sequence&&zt_mp_boot_successor_roster(p->sequence)&&p->roster_fields%60>=30&&p->roster_fields%60<38){if(word(p->game->ram,0x1030)==target)cmd->pad=16;else cmd->forward=256;}}
static void pixels(ZtMpMode*m,unsigned id){const uint32_t*p;unsigned w,h;uint32_t ref[320*224];ZtMpRect r;assert(zt_mp_mode_frame(m,&p,&w,&h)&&w==640&&h==224&&!zt_mp_mode_cutscene(m));assert(zt_mp_rect(2,id,w,h,&r));assert(!zt_native_menu_vdp_frame(&m->successors[id].game->vdp,ref,320,320,224));for(unsigned y=0;y<224;y++)assert(!memcmp(p+(y+r.y)*w+r.x,ref+y*320,320*sizeof *p));assert(!zt_mp_mode_view(m,id));}
int main(int argc,char**argv){assert(argc==2);setvbuf(stdout,NULL,_IONBF,0);uint8_t*rom=malloc(2097152);FILE*f=fopen(argv[1],"rb");assert(f&&rom&&fread(rom,1,2097152,f)==2097152);fclose(f);assert(zt_test_is_exact_retail_rom(rom,2097152));
for(unsigned ex=0;ex<2;ex++){
 ZtMpSetup s;zt_mp_defaults(&s);s.enabled=1;s.humans=2;s.bots=0;s.deathmatch=0;s.level=0;s.character[0]=0;s.character[1]=1;ZtMpMode*m=zt_mp_mode_start(rom,2097152,&s,ex,0,100,1);assert(m);ZtMpCombatMember*a=m->session.actors[0],*b=m->session.actors[1];ZtMpCommand cmd[36]={0};assert(zt_mp_mode_cheat_toggle(m,1,ZT_MP_CHEAT_INVINCIBLE));ZtMpCombatWorld*w=m->session.worlds[0].context;
 dead(a);assert(zt_mp_mode_tick(m,cmd)==1&&m->successors[0].sequence&&!m->ending&&m->successors[0].available==30);assert(m->retired_characters[0]==1&&!m->retired_characters[1]&&!a->ram[0x28ec]&&b->ram[0x28ec]);uint64_t tick=m->session.ticks;unsigned angle=word(b->ram,0xe04),frames=0;unsigned menu=0;
 for(unsigned v=0;v<1600&&m->successors[0].sequence;v++){
  memset(cmd,0,sizeof cmd);cmd[1].pad=0x80;cmd[1].turn=256;cmd[1].flags=ZT_MP_CMD_DIRECT_YAW;
  if(zt_mp_boot_successor_roster(m->successors[0].sequence)){menu++;if(menu<80)cmd[1].pad|=16;else menu_cmd(m,0,1,&cmd[0]);}
  assert(zt_mp_mode_vblank(m,cmd)==1);if(m->successors[0].sequence&&v%20==0){pixels(m,0);assert(zt_mp_mode_view(m,1)&&zt_mp_mode_view(m,1)->subject==1);frames++;}
 }
 assert(a->alive&&b->alive&&!m->ending&&!m->successors[0].sequence&&word(a->ram,0x1030)==1&&word(b->ram,0x1030)==1&&m->session.ticks>tick&&m->session.worlds[0].context==w);assert(word(b->ram,0xe04)!=angle||m->moved);assert(b->ram[0x28ec]&&a->ram[0x28ec+1]);printf("PASS private viewport %u frames, concurrent simulation %llu ticks, same character as survivor, independent retirement expanded=%u\n",frames,(unsigned long long)(m->session.ticks-tick),ex);
 // Both select at once, player B can select character 0 despite A having retired it.
 dead(a);dead(b);memset(cmd,0,sizeof cmd);assert(zt_mp_mode_tick(m,cmd)==1&&!m->ending&&m->successors[0].sequence&&m->successors[1].sequence);assert(m->successors[0].available==28&&m->successors[1].available==29);frames=0;
 for(unsigned v=0;v<1800&&campaign_succession_active(m);v++){memset(cmd,0,sizeof cmd);menu_cmd(m,0,2,&cmd[0]);menu_cmd(m,1,0,&cmd[1]);assert(zt_mp_mode_vblank(m,cmd)==1);if(v%20==0){for(unsigned i=0;i<2;i++)if(m->successors[i].sequence){pixels(m,i);frames++;}}}
 assert(a->alive&&b->alive&&!campaign_succession_active(m)&&!m->ending&&word(a->ram,0x1030)==2&&word(b->ram,0x1030)==0&&m->retired_characters[0]==3&&m->retired_characters[1]==2);printf("PASS simultaneous private sequences %u exact viewport comparisons expanded=%u\n",frames,ex);
 zt_mp_mode_stop(m);
}
free(rom);return 0;}
