#define main previous_shared_tick_test
#include "test_r420_shared_tick.c"
#undef main
#include "retail_rom_check.h"
int main(int argc,char **argv){
 assert(argc==2);setvbuf(stdout,NULL,_IONBF,0);uint8_t *rom=malloc(2097152);FILE*f=fopen(argv[1],"rb");assert(rom&&f&&fread(rom,1,2097152,f)==2097152&&fgetc(f)==EOF);fclose(f);assert(zt_test_is_exact_retail_rom(rom,2097152));
 for(unsigned expanded=0;expanded<2;expanded++){
  ZtMpSetup s;zt_mp_defaults(&s);s.enabled=1;s.humans=2;s.bots=0;s.level=0;s.deathmatch=0;s.score_limit=s.time_limit=0;s.character[0]=0;s.character[1]=1;
  ZtMpMode*m=zt_mp_mode_start(rom,2097152,&s,expanded,0,100,1);assert(m);ZtMpCombatWorld*w=m->session.worlds[0].context;ZtMpCombatMember*a=m->session.actors[0],*b=m->session.actors[1];
  const unsigned fl=3,cell=137,base=GRID+1024*fl;assert(w->ram[0x7bc6+w->ram[base+cell]]==0x65);
  static const int delta[]={32,-1,-32,1};unsigned found=0;for(unsigned h=0;h<4;h++){unsigned p=(unsigned)((int)cell+delta[h]);if(p>=1024||(h&1&&p/32!=cell/32)||w->ram[base+p])continue;position(a,rom,fl,p);put(a->ram,0xe04,h*128);put(a->ram,0xe00,word(rom,0x8124+4*h*128));put(a->ram,0xe02,word(rom,0x8126+4*h*128));found=1;break;}
  assert(found);put(a->ram,0xde4,1);put(a->ram,0xde6,1);ZtMpCommand cmd[36]={0};unsigned tick;
  for(tick=0;tick<150&&!m->successors[0].sequence;tick++)assert(zt_mp_mode_tick(m,cmd)==1);
  assert(m->successors[0].sequence&&!m->ending&&!a->alive&&b->alive&&(w->result.defeated&1));
  uint64_t ticks=m->session.ticks;unsigned menu=0;
  for(unsigned t=0;t<1600&&m->successors[0].sequence;t++){memset(cmd,0,sizeof cmd);if(zt_mp_boot_successor_roster(m->successors[0].sequence)&&menu++%60>=30&&menu%60<38){if(word(m->successors[0].game->ram,0x1030)==2)cmd[0].pad=16;else cmd[0].pad=1;}assert(zt_mp_mode_vblank(m,cmd)==1);assert(m->session.ticks>=ticks&&m->session.worlds[0].context==w);}
  assert(!m->successors[0].sequence&&!m->ending&&a->alive&&a->ram[0x1029]==fl&&word(a->ram,0x1030)==2&&word(a->ram,0xde4)==100&&b->alive);
  memset(cmd,0,sizeof cmd);assert(zt_mp_mode_cheat_toggle(m,0,ZT_MP_CHEAT_INVINCIBLE));for(unsigned t=0;t<25;t++){assert(zt_mp_mode_tick(m,cmd)==1);const uint32_t*p;unsigned x,y;assert(zt_mp_mode_frame(m,&p,&x,&y));}
  printf("PASS retail lethal enemy hit expanded=%u tick=%u floor=%u successor=2 shared world retained and 25 later gameplay frames\n",expanded,tick,fl);zt_mp_mode_stop(m);
 }free(rom);return 0;
}
