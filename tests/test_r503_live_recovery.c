/* Retail final boss first defeat away from its floor, then return and complete campaign.
 * Directed player positions and invincibility, not a natural playthrough.
 * No actor record or transition word is assigned by the test. */
#define main previous_shared_tick_test
#include "test_r420_shared_tick.c"
#undef main
#include <assert.h>
#include "retail_rom_check.h"
int main(int argc,char **argv){assert(argc==4);unsigned env=atoi(argv[2]),leave=atoi(argv[3]);assert(env==2&&leave==0);uint8_t *rom=malloc(2097152);FILE*f=fopen(argv[1],"rb");assert(rom&&f&&fread(rom,1,2097152,f)==2097152);fclose(f);assert(zt_test_is_exact_retail_rom(rom,2097152));
 ZtMpSetup s;zt_mp_defaults(&s);s.enabled=1;s.humans=2;s.level=16*env;s.score_limit=s.time_limit=0;ZtMpMode*m=zt_mp_mode_start(rom,2097152,&s,0,0,100,1);assert(m);ZtMpCombatWorld*w=m->session.worlds[s.level].context;assert(!w->pending_transition.countdown&&!w->pending_transition.request);
 /* Spawn each retail boss through the normal actor discovery path. */
 unsigned prop=(unsigned[]){0x67,0x6b,0x6a}[env],cb=(unsigned[]){0x19060,0x18bc4,0x1a324}[env];unsigned fl=16,cell=0,base=0;for(unsigned j=0;j<16&&fl==16;j++)for(unsigned c=0;c<1024;c++)if(w->ram[0x7bc6+w->ram[GRID+1024*j+c]]==prop){fl=j;cell=c;base=GRID+1024*j;break;}assert(fl<16);
 static const int delta[4]={32,-1,-32,1};unsigned heading=4,adj=0;for(unsigned h=0;h<4;h++){unsigned q=(unsigned)((int)cell+delta[h]);if(q<1024&&(!(h&1)||q/32==cell/32)&&!w->ram[base+q]){adj=q;heading=h;break;}}assert(heading<4);
 ZtMpCombatMember*p=m->session.actors[0];unsigned startfloor=p->ram[0x1029],startcell=(word(p->ram,0xdee)>>8)*32+(word(p->ram,0xdec)>>8);assert(startfloor!=fl);position(p,rom,fl,adj);put(p->ram,0xe04,heading*128);put(p->ram,0xe00,word(rom,0x8124+4*heading*128));put(p->ram,0xe02,word(rom,0x8126+4*heading*128));
 assert(zt_mp_mode_cheat_toggle(m,0,ZT_MP_CHEAT_INVINCIBLE));assert(zt_mp_mode_cheat_toggle(m,1,ZT_MP_CHEAT_INVINCIBLE));
 ZtMpCommand cmd[36]={0};unsigned slot=64;for(unsigned t=0;t<12&&slot==64;t++){assert(zt_mp_mode_tick(m,cmd)==1);for(unsigned j=0;j<w->result.spawn_count;j++){ZtMpSpawnEvent*e=&w->result.spawn[j];if(e->floor==fl&&e->x==(cell%32)*256+128&&e->y==(cell/32)*256+128)slot=e->slot;}}assert(slot<64);
 uint8_t*a=w->ram+0x11e8+76*slot;assert(word(a,18)*65536u+word(a,20)==cb);
 /* Use the native hit callback to deliver repeated weapon damage. This
  * bypasses aiming and ballistics, not hit/death processing. */
 unsigned initial=word(a,54),hits=0,left=0,recovering=0,recovered=0,offticks=0;assert(initial);for(unsigned t=0;t<220&&!w->pending_transition.countdown;t++){
 if(a[52]==0&&a[53]>=2){ZtMpHitPacket hit={ZT_MP_HIT_ORDINARY,a[62],0,0,128};ZtMpHitTarget target={s.level,slot,w->life.generation[slot],word(a,10)*65536u+word(a,12)};ZtMpHitEffects e;unsigned before=word(a,54);int rc=zt_mp_native_npc_hit(w->ram,&w->life,&hit,&target,rom,2097152,&e);fprintf(stderr,"native hit env=%u slot=%u cb=%x rc=%d HP=%x -> %x phase=%u\n",env,slot,target.callback,rc,before,word(a,54),a[52]);assert(rc==1);hits++;if(!recovered&&!recovering&&(word(a,54)&0x8000u)&&!a[65]){position(p,rom,startfloor,startcell);recovering=1;fprintf(stderr,"left first defeat floor %u for %u\n",fl,startfloor);}if(leave&&(word(a,54)&0x8000u)&&(env!=2||a[65])){position(p,rom,startfloor,startcell);left=1;fprintf(stderr,"left boss floor %u for %u after lethal hit\n",fl,startfloor);}}
 assert(zt_mp_mode_tick(m,cmd)==1);
 if(recovering){offticks++;assert(!w->pending_transition.countdown);if(a[65]){assert(word(a,54)==1000&&offticks==26);position(p,rom,fl,adj);recovering=0;recovered=1;fprintf(stderr,"native off-floor recovery complete after %u ticks\n",offticks);}}
 }
 assert(hits&&recovered&&left==leave&&w->pending_transition.countdown==14);
  uint64_t before=m->session.ticks-1;fprintf(stderr,"native producer writes=%u timer=%u pending=%u request=%u\n",w->result.behavior.transition_timer_writes,w->result.behavior.transition_timer,w->pending_transition.countdown,w->pending_transition.request);assert(w->result.behavior.transition_timer_writes&&w->pending_transition.countdown==14&&!w->pending_transition.request);
 for(unsigned i=14;i;i--){assert(zt_mp_mode_tick(m,cmd)==1);assert(w->pending_transition.countdown==i-1);assert(zt_mp_mode_cutscene(m)==(i==1));}
 assert(m->session.ticks==before+15&&w->pending_transition.request);unsigned fields=0,frames=0,completed=0;uint32_t ref[320*224];
 for(unsigned t=0;t<1000&&m->ending;t++){cmd[0].pad=t%90>60?16:0;int rc=zt_mp_mode_vblank(m,cmd);if(env==2&&rc==0){completed=1;break;}assert(rc==1);if(m->ending){const uint32_t *px;unsigned pw,ph;assert(zt_mp_mode_frame(m,&px,&pw,&ph)&&pw==320&&ph==224&&!zt_native_menu_vdp_frame(&m->ending->vdp,ref,320,320,224)&&!memcmp(px,ref,sizeof ref));fields++;}}
 if(env<2){assert(!m->ending&&m->world.level==16*(env+1)&&m->session.actors[0]==p);cmd[0].pad=0;for(unsigned t=0;t<10;t++){const uint32_t *px;unsigned pw,ph;assert(zt_mp_mode_tick(m,cmd)==1&&zt_mp_mode_frame(m,&px,&pw,&ph));frames++;}}else assert(completed&&m->session.finished);
 printf("PASS region=%u left=%u native hits=%u countdown=15, %u exact cutscene frames, %u post-load gameplay frames, complete native handoff\n",env,leave,hits,fields,frames);zt_mp_mode_stop(m);free(rom);return 0;}
