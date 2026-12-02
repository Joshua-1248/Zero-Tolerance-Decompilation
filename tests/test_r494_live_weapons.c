/* Production mode and native renderer, directed retail firing sweep. */
#define main prior_main
#include "test_r420_shared_tick.c"
#undef main
static unsigned selected(ZtMpCombatMember*a){return word(a->ram,0x1036+4*a->ram[0x104a]);}
int main(int argc,char**argv){assert(argc==2);uint8_t*rom=malloc(2097152);FILE*f=fopen(argv[1],"rb");assert(rom&&f&&fread(rom,1,2097152,f)==2097152);fclose(f);unsigned cases=0,frames=0,fail=0;
for(unsigned env=0;env<3;env++)for(unsigned dm=0;dm<2;dm++)for(unsigned n=0;n<5;n++){
 unsigned k=(unsigned[]){11,7,2,13,4}[n];ZtMpSetup s;zt_mp_defaults(&s);s.enabled=1;s.humans=2;s.bots=0;s.level=env*16;s.deathmatch=dm;s.score_limit=s.time_limit=0;memset(s.character,0,sizeof s.character);
 ZtMpMode*m=zt_mp_mode_start(rom,2097152,&s,1,0,100,1);assert(m);ZtMpCombatWorld*w=m->session.worlds[s.level].context;ZtMpCombatMember*a=m->session.actors[0];assert(zt_mp_mode_cheat_grant(m,0,k)||selected(a)==k);assert(zt_mp_mode_cheat_toggle(m,0,ZT_MP_CHEAT_INVINCIBLE));assert(zt_mp_mode_cheat_toggle(m,1,ZT_MP_CHEAT_INVINCIBLE));ZtMpCommand c[36]={0};
 for(unsigned t=0;t<300&&selected(a)!=k;t++){c[0].pad=t%16==0?32:0;assert(zt_mp_mode_tick(m,c)==1);}assert(selected(a)==k);c[0].pad=0;for(unsigned t=0;t<20;t++)assert(zt_mp_mode_tick(m,c)==1);assert(a->ram[0x1050]==k);
 unsigned ok=1,events=0;for(unsigned t=0;t<100;t++){c[0].pad=t%40<12?16:0;if(zt_mp_mode_tick(m,c)!=1){fprintf(stderr,"TICK FAIL env=%u dm=%u k=%u t=%u\n",env,dm,k,t);ok=0;break;}events+=w->result.behavior.attack_count;const uint32_t*p;unsigned x,y;if(!zt_mp_mode_frame(m,&p,&x,&y)){fprintf(stderr,"FRAME FAIL env=%u dm=%u k=%u t=%u sprites=%u tail=%u\n",env,dm,k,t,w->result.weapons[0].sprite_count,w->result.weapons[0].tail_count);ok=0;break;}frames++;}
 printf("%s env=%u dm=%u k=%u events=%u\n",ok?"PASS":"FAIL",env,dm,k,events);fflush(stdout);cases+=ok;fail+=!ok;zt_mp_mode_stop(m);
}
 printf("%u passed %u failed %u frames\n",cases,fail,frames);return fail?1:0;}
