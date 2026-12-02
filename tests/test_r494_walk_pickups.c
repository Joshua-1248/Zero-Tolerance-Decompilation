/* Start beside actual retail pickups and walk into them with native input. */
#define main previous_shared_tick_test
#include "test_r420_shared_tick.c"
#undef main
static unsigned kind(unsigned p){return p>=0x19&&p<=0x24?p-0x18:p==0x82?13:p==0x36?14:0;}
static unsigned qty(ZtMpCombatMember*m,unsigned k){if(m->bank){for(unsigned i=0;i<15;i++)if(m->bank->bank.items[i].kind==k)return m->bank->bank.items[i].amount;}else{for(unsigned i=0;i<5;i++)if(word(m->ram,0x1036+4*i)==k)return word(m->ram,0x1038+4*i);}return 0;}
int main(int argc,char**argv){assert(argc==2);uint8_t*rom=malloc(2097152);FILE*f=fopen(argv[1],"rb");assert(rom&&f&&fread(rom,1,2097152,f)==2097152);fclose(f);unsigned cases=0,frames=0;
 for(unsigned env=0;env<3;env++)for(unsigned dm=0;dm<2;dm++)for(unsigned expanded=0;expanded<2;expanded++){
  ZtMpSetup s;zt_mp_defaults(&s);s.enabled=1;s.humans=2;s.bots=0;s.level=env*16;s.deathmatch=dm;s.score_limit=s.time_limit=0;memset(s.character,0,sizeof s.character);ZtMpMode*m=zt_mp_mode_start(rom,2097152,&s,expanded,0,100,1);assert(m);ZtMpCombatWorld*w=m->session.worlds[s.level].context;ZtMpCombatMember*a=m->session.actors[0],*b=m->session.actors[1];unsigned floor=0,cell=0,prev=0,h=0,k=0;
  static const int delta[4]={32,-1,-32,1};
  for(unsigned fl=0;fl<16&&!cell;fl++)for(unsigned c=33;c<991&&!cell;c++){unsigned base=GRID+1024*fl,it=kind(w->ram[0x7bc6+w->ram[base+c]]);if(!it||qty(a,it))continue;for(unsigned d=0;d<4;d++){unsigned p=(unsigned)((int)c+delta[d]);if(p>=1024||(d&1&&p/32!=c/32)||w->ram[base+p])continue;floor=fl;cell=c;prev=p;h=d*128;k=it;break;}}
  assert(cell&&prev&&k);position(a,rom,floor,prev);put(a->ram,0xe04,h);put(a->ram,0xe00,word(rom,0x8124+4*h));put(a->ram,0xe02,word(rom,0x8126+4*h));unsigned other=qty(b,k);ZtMpCommand c[36]={0};c[0].pad=1;unsigned t=0;
  for(;t<40&&!qty(a,k);t++){assert(zt_mp_mode_tick(m,c)==1);const uint32_t*p;unsigned x,y;assert(zt_mp_mode_frame(m,&p,&x,&y));frames++;}
  printf("env=%u dm=%u expanded=%u floor=%u tile=%u kind=%u quantity=%u ticks=%u\n",env,dm,expanded,floor,cell,k,qty(a,k),t);fflush(stdout);assert(qty(a,k)==word(rom,0x11222+2*k)&&qty(b,k)==other&&!w->ram[GRID+1024*floor+cell]);cases++;zt_mp_mode_stop(m);
 }
 printf("PASS %u walking pickups %u rendered frames\n",cases,frames);free(rom);return 0;
}
