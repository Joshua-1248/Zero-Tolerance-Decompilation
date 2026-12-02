/* A directed native actor-death fixture inside a retail final-region
 * multiplayer session. Do not write the pending countdown or request.
 * This covers producer -> commit journal -> timer -> live ending consumer,
 * not a naturally cleared campaign or a claim about all objective actors. */
#define main previous_shared_tick_test
#include "test_r420_shared_tick.c"
#undef main
#include <assert.h>
int main(int argc,char **argv){assert(argc==2);uint8_t *rom=malloc(2097152);FILE*f=fopen(argv[1],"rb");assert(rom&&f&&fread(rom,1,2097152,f)==2097152);fclose(f);
 ZtMpSetup s;zt_mp_defaults(&s);s.enabled=1;s.humans=2;s.level=32;s.score_limit=s.time_limit=0;ZtMpMode*m=zt_mp_mode_start(rom,2097152,&s,0,0,100,1);assert(m);ZtMpCombatWorld*w=m->session.worlds[32].context;assert(!w->pending_transition.countdown&&!w->pending_transition.request);
 /* Locate actual native class $6A on the retail final region. Spawn
  * it through the real visibility/actor discovery path first. */
 unsigned fl=11,cell=495,base=GRID+fl*1024;assert(w->ram[0x7bc6+w->ram[base+cell]]==0x6a);
 static const int delta[4]={32,-1,-32,1};unsigned heading=4,adj=0;for(unsigned h=0;h<4;h++){unsigned q=(unsigned)((int)cell+delta[h]);if(q<1024&&(!(h&1)||q/32==cell/32)&&!w->ram[base+q]){adj=q;heading=h;break;}}assert(heading<4);
 ZtMpCombatMember*p=m->session.actors[0];position(p,rom,fl,adj);put(p->ram,0xe04,heading*128);put(p->ram,0xe00,word(rom,0x8124+4*heading*128));put(p->ram,0xe02,word(rom,0x8126+4*heading*128));
 assert(zt_mp_mode_cheat_toggle(m,0,ZT_MP_CHEAT_INVINCIBLE));assert(zt_mp_mode_cheat_toggle(m,1,ZT_MP_CHEAT_INVINCIBLE));
 ZtMpCommand cmd[36]={0};unsigned slot=64;for(unsigned t=0;t<12&&slot==64;t++){assert(zt_mp_mode_tick(m,cmd)==1);for(unsigned j=0;j<w->result.spawn_count;j++){ZtMpSpawnEvent*e=&w->result.spawn[j];if(e->floor==fl&&e->x==(cell%32)*256+128&&e->y==(cell/32)*256+128)slot=e->slot;}}assert(slot<64);
 uint8_t*a=w->ram+0x11e8+76*slot;assert(word(a,18)*65536u+word(a,20)==0x1a324);
 /* Direct only the terminal death phase; retain all native sprite,
  * pointer and allocation state produced by real actor discovery. */
 put(a,54,0xffff);put(a,42,0);put(a,44,0);a[52]=4;a[65]=1;assert(zt_mp_pool_refresh(w->ram,&w->life));uint64_t before=m->session.ticks;assert(zt_mp_mode_tick(m,cmd)==1);fprintf(stderr,"native producer writes=%u timer=%u pending=%u request=%u\n",w->result.behavior.transition_timer_writes,w->result.behavior.transition_timer,w->pending_transition.countdown,w->pending_transition.request);assert(w->result.behavior.transition_timer_writes&&w->pending_transition.countdown==14&&!w->pending_transition.request);
 for(unsigned i=14;i;i--){assert(zt_mp_mode_tick(m,cmd)==1);assert(w->pending_transition.countdown==i-1);assert(zt_mp_mode_cutscene(m)==(i==1));}
 assert(m->session.ticks==before+15&&w->pending_transition.request);printf("PASS original actor-death producer -> committed 15-tick countdown -> native final completion, no direct request injection\n");zt_mp_mode_stop(m);free(rom);return 0;}
