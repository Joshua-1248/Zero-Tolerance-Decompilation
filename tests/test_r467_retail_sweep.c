/* Retail cartridge required; actual mode, no replacement map data. */
#define main previous_shared_tick_test
#include "test_r420_shared_tick.c"
#undef main
int main(int argc,char**argv){
 assert(argc==2);uint8_t*rom=malloc(2097152);FILE*f=fopen(argv[1],"rb");assert(rom&&f&&fread(rom,1,2097152,f)==2097152);fclose(f);
 unsigned total=0,pickups=0,spawn_total=0,attack_total=0,hit_total=0,injury_total=0,frames=0;
 for(unsigned env=0;env<3;env++){
  ZtMpSetup s;zt_mp_defaults(&s);s.enabled=1;s.humans=2;s.bots=0;s.level=env*16;s.deathmatch=0;s.score_limit=s.time_limit=0;memset(s.character,0,sizeof s.character);
  ZtMpMode*m=zt_mp_mode_start(rom,2097152,&s,0,0,100,1);assert(m);ZtMpCombatWorld*w=m->session.worlds[s.level].context;ZtMpCommand cmd[36]={0};
  unsigned spawns=0,attacks=0,hits=0,injured=0;
  for(unsigned t=0;t<360;t++){
   cmd[0].pad=(t%100<65?1:8)|16;cmd[1].pad=(t%137<85?1:4)|16;
   if(zt_mp_mode_tick(m,cmd)!=1){fprintf(stderr,"co-op rejection env=%u tick=%u\n",env,t);return 2;}
   spawns+=w->result.spawn_count;attacks+=w->result.behavior.attack_count;for(unsigned i=0;i<w->result.behavior.attack_count;i++)hits+=w->result.behavior.attack[i].hit;injured+=!!w->result.injured;total++;
   if(t%30==0){for(unsigned a=0;a<=4;a++){const uint32_t*p;unsigned x,y;zt_mp_mode_interpolate(m,1,a/4.0);assert(zt_mp_mode_frame(m,&p,&x,&y)&&p&&x==640&&y==224);for(unsigned j=0;j<2;j++)assert(zt_mp_mode_view(m,j));frames++;}}
  }
  printf("PASS retail co-op region %u 360 ticks, spawns=%u attacks=%u hits=%u injured_ticks=%u\n",env,spawns,attacks,hits,injured);fflush(stdout);spawn_total+=spawns;attack_total+=attacks;hit_total+=hits;injury_total+=injured;zt_mp_mode_stop(m);
  for(unsigned flags=0;flags<4;flags++){
   m=zt_mp_mode_start(rom,2097152,&s,0,0,100,1);assert(m);w=m->session.worlds[s.level].context;ZtMpCombatMember*a=m->session.actors[0],*b=m->session.actors[1];
   unsigned floor=0,cell=1024;for(unsigned fl=0;fl<16&&cell==1024;fl++)for(unsigned c=33;c<991;c++)if(w->ram[0x7bc6+w->ram[GRID+1024*fl+c]]==0x25){floor=fl;cell=c;break;}assert(cell<1024);
   /* Controlled starting contact on an unmodified retail health tile. */
   position(a,rom,floor,cell);put(a->ram,0xde4,50);put(a->ram,0xde6,50);a->ram[0x15]=(uint8_t)flags;lng(a->ram,0xe16,0xff0000+GRID+1024*floor+cell-1);
   unsigned bhp=word(b->ram,0xde4);memset(cmd,0,sizeof cmd);assert(zt_mp_mode_tick(m,cmd)==1);assert(word(a->ram,0xde4)==70&&word(b->ram,0xde4)==bhp);assert(w->result.pickup_sound[0]==106&&w->result.pickup_address[0]==0xff0000+GRID+1024*floor+cell);assert(!w->ram[GRID+1024*floor+cell]);
   for(unsigned t=0;t<3;t++){const uint32_t*p;unsigned x,y;assert(zt_mp_mode_tick(m,cmd)==1);assert(!w->result.pickup_sound[0]);assert(zt_mp_mode_frame(m,&p,&x,&y));}pickups++;printf("PASS retail pickup region=%u floor=%u cell=%u flags=%u\n",env,floor,cell,flags);zt_mp_mode_stop(m);
  }
 }
 assert(spawn_total&&attack_total&&hit_total&&injury_total&&pickups==12);printf("PASS %u retail co-op ticks, %u interpolated composite frames, %u spawns, %u attacks, %u hits, %u injured ticks, %u pickup cases\n",total,frames,spawn_total,attack_total,hit_total,injury_total,pickups);free(rom);return 0;
}
