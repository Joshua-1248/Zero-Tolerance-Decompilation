/* Controlled starting positions facing actual, unmodified enemy tiles.
 * This is a directed current-session test, not a full campaign playthrough. */
#define main previous_shared_tick_test
#include "test_r420_shared_tick.c"
#undef main
static unsigned cls_index(unsigned p){return p>=0x29&&p<=0x2b?p-0x29:p>=0x65&&p<=0x6b?p-0x65+3:10;}
static unsigned cb(unsigned k,const uint8_t*r){unsigned a=k<3?0xab0c+38*k:0xab7eu+38*(k-3);return word(r,a)*65536u+word(r,a+2);}
static ZtMpMode* start(const uint8_t*rom,unsigned env){ZtMpSetup s;zt_mp_defaults(&s);s.enabled=1;s.humans=2;s.bots=0;s.level=env*16;s.deathmatch=0;s.score_limit=s.time_limit=0;memset(s.character,0,sizeof s.character);return zt_mp_mode_start(rom,2097152,&s,0,0,100,1);}
int main(int argc,char**argv){assert(argc==2);uint8_t*rom=malloc(2097152);FILE*f=fopen(argv[1],"rb");assert(rom&&f&&fread(rom,1,2097152,f)==2097152);fclose(f);unsigned coverage=0,all_ticks=0,total_attacks=0,total_hits=0,total_injury=0;
for(unsigned env=0;env<3;env++){
 struct Site{unsigned f,c,p,h;} sites[10]={{0}};unsigned present=0;ZtMpMode*m=start(rom,env);assert(m);ZtMpCombatWorld*w=m->session.worlds[env*16].context;
 static const int delta[4]={32,-1,-32,1};
 for(unsigned fl=0;fl<16;fl++)for(unsigned c=33;c<991;c++){unsigned base=GRID+1024*fl,k=cls_index(w->ram[0x7bc6+w->ram[base+c]]);if(k>=10)continue;present|=1u<<k;if(sites[k].c)continue;for(unsigned h=0;h<4;h++){unsigned p=(unsigned)((int)c+delta[h]);if(p>=1024||(h&1&&p/32!=c/32)||w->ram[base+p])continue;sites[k]=(struct Site){fl,c,p,h*128};break;}}
 zt_mp_mode_stop(m);unsigned activated=0,attack=0,hit=0,injury=0;
 for(unsigned k=0;k<10;k++)if(sites[k].c){
  struct Site q=sites[k];m=start(rom,env);assert(m);w=m->session.worlds[env*16].context;ZtMpCombatMember*a=m->session.actors[0];position(a,rom,q.f,q.p);put(a->ram,0xe04,q.h);put(a->ram,0xe00,word(rom,0x8124+4*q.h));put(a->ram,0xe02,word(rom,0x8126+4*q.h));ZtMpCommand cmd[36]={0};unsigned slot=64;uint64_t generation=0;unsigned at=0,hi=0,inj=0,ticks=0,moved=0;unsigned ox=0,oy=0;
  for(unsigned t=0;t<90;t++){
   if(zt_mp_mode_tick(m,cmd)!=1){fprintf(stderr,"FAIL enemy tick region=%u classidx=%u t=%u\n",env,k,t);return 2;}ticks++;all_ticks++;
   for(unsigned i=0;i<w->result.spawn_count;i++){const ZtMpSpawnEvent*e=&w->result.spawn[i];if(e->floor==q.f&&e->x==(q.c%32)*256+128&&e->y==(q.c/32)*256+128){slot=e->slot;generation=e->generation;const uint8_t*r=w->life.snapshot.record[slot];assert(word(r,18)*65536u+word(r,20)==cb(k,rom));ox=word(r,32);oy=word(r,34);}}
   if(slot<64&&zt_mp_life_matches(&w->life,env*16,slot,generation)){const uint8_t*r=w->life.snapshot.record[slot];moved|=word(r,32)!=ox||word(r,34)!=oy;}
   for(unsigned i=0;i<w->result.behavior.attack_count;i++){const ZtMpActorAttackEvent*e=&w->result.behavior.attack[i];if(e->slot==slot&&e->generation==generation){at++;hi+=e->hit;}}inj+=!!(w->result.injured&1);
   if(!a->alive)break;
  }
  if(slot<64){activated|=1u<<k;coverage|=1u<<k;}attack+=at;hit+=hi;injury+=inj;printf("region=%u class=%02x floor=%u tile=%u activated=%d moved=%u events=%u hits=%u player0_injured_ticks=%u ticks=%u\n",env,k<3?k+0x29:k-3+0x65,q.f,q.c,slot<64,moved,at,hi,inj,ticks);fflush(stdout);zt_mp_mode_stop(m);
 }
 printf("region=%u present_mask=%03x activated_mask=%03x target_events=%u target_hits=%u player0_injured_ticks=%u\n",env,present,activated,attack,hit,injury);fflush(stdout);total_attacks+=attack;total_hits+=hit;total_injury+=injury;assert(activated);
}
printf("PASS %u directed retail co-op ticks, class coverage mask=%03x, %u selected-actor events, %u selected-actor hits, %u player0 injury ticks\n",all_ticks,coverage,total_attacks,total_hits,total_injury);assert(total_attacks&&total_hits&&total_injury);free(rom);return 0;}
