/* Live ground pickup after native last-round removal, without reentering cell. */
#define main previous_shared_tick_test
#include "test_r420_shared_tick.c"
#undef main
static unsigned quantity(ZtMpCombatMember*m,unsigned k){for(unsigned i=0;i<5;i++)if(word(m->ram,0x1036+4*i)==k)return word(m->ram,0x1038+4*i);return 0;}
int main(int argc,char**argv){assert(argc==2);uint8_t*rom=malloc(2097152);FILE*f=fopen(argv[1],"rb");assert(rom&&f&&fread(rom,1,2097152,f)==2097152);fclose(f);
 for(unsigned env=0;env<3;env++)for(unsigned dm=0;dm<2;dm++){
  ZtMpSetup s;zt_mp_defaults(&s);s.enabled=1;s.humans=2;s.bots=0;s.level=env*16;s.deathmatch=dm;s.score_limit=s.time_limit=0;memset(s.character,0,sizeof s.character);ZtMpMode*m=zt_mp_mode_start(rom,2097152,&s,0,0,100,1);assert(m);ZtMpCombatWorld*w=m->session.worlds[s.level].context;ZtMpCombatMember*a=m->session.actors[0];
  assert(zt_mp_mode_cheat_toggle(m,0,ZT_MP_CHEAT_INVINCIBLE));assert(zt_mp_mode_cheat_toggle(m,1,ZT_MP_CHEAT_INVINCIBLE));
  for(unsigned k=1;k<=14&&a->ram[0x104f]<5;k++)if(!quantity(a,k))assert(zt_mp_cheat_grant(a,0,k,rom,2097152));
  assert(a->ram[0x104f]==5);unsigned loc=0,k=0;for(unsigned fl=0;fl<16&&!loc;fl++)for(unsigned c=33;c<991;c++){
    unsigned prop=w->ram[0x7bc6+w->ram[GRID+1024*fl+c]],item=prop>=0x19&&prop<=0x24?prop-0x18:prop==0x82?13:prop==0x36?14:0;
    if(item&&!quantity(a,item)){loc=1024*fl+c;k=item;break;}}
  assert(loc&&k);position(a,rom,loc/1024,loc%1024);lng(a->ram,0xe16,0xff0000+GRID+loc-1);a->ram[0x15]=3;
  ZtMpCommand cmd[36]={0};assert(zt_mp_mode_tick(m,cmd)==1&&!quantity(a,k)&&w->ram[GRID+loc]);
  for(unsigned t=0;t<300&&word(a->ram,0x1036+4*a->ram[0x104a])!=8;t++){cmd[0].pad=t%16==0?32:0;assert(zt_mp_mode_tick(m,cmd)==1);}
  cmd[0].pad=0;for(unsigned t=0;t<20;t++)assert(zt_mp_mode_tick(m,cmd)==1);assert(a->ram[0x1050]==8);put(a->ram,0x1038+4*a->ram[0x104a],256);
  unsigned seen=0,ticks=0;for(;ticks<100;ticks++){cmd[0].pad=ticks%30<12?16:0;assert(zt_mp_mode_tick(m,cmd)==1);if(word(a->ram,0x2728))seen=1;if(quantity(a,k))break;}
  printf("env=%u dm=%u target=%u ammo=%u collected=%u retry=%u ticks=%u cell=%u\n",env,dm,k,quantity(a,8),quantity(a,k),seen,ticks,w->ram[GRID+loc]);fflush(stdout);assert(seen&&quantity(a,k)&&!w->ram[GRID+loc]);zt_mp_mode_stop(m);
 }
 puts("PASS 6 native depletion/ground retry cases");free(rom);return 0;
}
