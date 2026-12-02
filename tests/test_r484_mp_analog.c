#include "../src/multiplayer/zt_mp_mode.c"
#include "../src/multiplayer/zt_mp_turn_input.h"
#include "native_controls_r159.h"
#include <assert.h>
static unsigned own[4];
static ZtMpCommand sample(int raw,int digital,unsigned i,int commit){
 ZTR159Controls c;zt_r159_controls_defaults(&c);c.scheme=ZT_R159_MODERN;
 ZTHostGamepadR151 p;zt_host_pad_init(&p);p.enabled=1;p.fd=0;p.axis_count=4;p.axes[3]=raw;
 unsigned char keys[ZT_R159_ACTIONS]={0};keys[ZT_R159_TURN_RIGHT]=digital>0;keys[ZT_R159_TURN_LEFT]=digital<0;
 ZTR160Motion motion;uint8_t bits;zt_r160_modern_sample(&c,keys,&p,&motion,&bits);
 ZtMpCommand out={.pad=0x80,.turn=motion.turn};
#ifdef R483_REFERENCE
 if(motion.turn_source==ZT_TURN_ANALOG)own[i]=1;
 else if(motion.turn_source==ZT_TURN_DIGITAL)own[i]=0;
 out.flags=own[i]?ZT_MP_CMD_DIRECT_YAW:0;
 (void)commit;
#else
 out.flags=zt_mp_turn_input(&own[i],&motion,commit);
#endif
 return out;
}
static void vb(ZtMpMode*m,int raw0,int raw1,int d0,int d1){ZtMpCommand c[36]={0};c[0]=sample(raw0,d0,0,zt_mp_mode_next_is_tick(m));c[1]=sample(raw1,d1,1,zt_mp_mode_next_is_tick(m));assert(zt_mp_mode_vblank(m,c)==1);}
int main(int argc,char**argv){assert(argc==2);uint8_t *rom=malloc(2097152);FILE*f=fopen(argv[1],"rb");assert(rom&&f&&fread(rom,1,2097152,f)==2097152);fclose(f);unsigned cases=0;
 for(unsigned dm=0;dm<2;dm++){
  ZtMpSetup z;zt_mp_defaults(&z);z.enabled=1;z.humans=2;z.bots=0;z.deathmatch=dm;z.character[0]=z.character[1]=0;
  memset(own,0,sizeof own);ZtMpMode*m=zt_mp_mode_start(rom,2097152,&z,0,0,100,1);assert(m);
  for(unsigned i=0;i<2;i++)assert(zt_mp_mode_cheat_toggle(m,i,ZT_MP_CHEAT_INVINCIBLE));
  for(unsigned phase=0;phase<4;phase++)for(unsigned reverse=0;reverse<2;reverse++){
   int sign=reverse?-1:1;ZtMpCombatMember*a=m->session.actors[0],*b=m->session.actors[1];
   unsigned initial[2]={word(a->ram,0xe04),word(b->ram,0xe04)};
   for(unsigned j=0;j<4;j++)vb(m,sign*32767,-sign*32767,0,0);
   assert((int16_t)word(a->ram,0xe7e)==sign*16&&(int16_t)word(b->ram,0xe7e)==-sign*16);
   assert(word(a->ram,0xe04)==((initial[0]+sign*16)&511u));assert(word(b->ram,0xe04)==((initial[1]-sign*16)&511u));
   unsigned heading[2]={word(a->ram,0xe04),word(b->ram,0xe04)};
   for(unsigned j=0;j<phase;j++)vb(m,sign*32767,-sign*32767,0,0);
   for(unsigned j=phase;j<4;j++)vb(m,0,sign*1000,0,0);
   if(word(a->ram,0xe7e)||word(b->ram,0xe7e)||word(a->ram,0xe04)!=heading[0]||word(b->ram,0xe04)!=heading[1]){fprintf(stderr,"FAIL dm=%u phase=%u residual=%d,%d heading=%u,%u expected=%u,%u\n",dm,phase,(int16_t)word(a->ram,0xe7e),(int16_t)word(b->ram,0xe7e),word(a->ram,0xe04),word(b->ram,0xe04),heading[0],heading[1]);return 2;}
   for(unsigned j=0;j<8;j++)vb(m,0,0,0,0);
   assert(!word(a->ram,0xe7e)&&!word(b->ram,0xe7e));assert(word(a->ram,0xe04)==heading[0]&&word(b->ram,0xe04)==heading[1]);
   for(unsigned i=0;i<2;i++)for(unsigned j=0;j<=4;j++){ZTR158Pose p;ZtMpCombatMember*subject=m->session.actors[i];zt_mp_camera_visual_pose(subject->ram,&m->world.previous[i],j/4.0,&p);assert(p.angle==heading[i]);}
   cases++;
  }
  /* Transient digital tap must not cancel committed analog ownership. */
  for(unsigned phase=0;phase<3;phase++){
   ZtMpCombatMember*a=m->session.actors[0],*b=m->session.actors[1];
   for(unsigned j=0;j<4;j++)vb(m,32767,-32767,0,0);
   unsigned ha=word(a->ram,0xe04),hb=word(b->ram,0xe04);
   for(unsigned j=0;j<4;j++)vb(m,0,0,j==phase?-1:0,j==phase?1:0);
   if(word(a->ram,0xe7e)||word(b->ram,0xe7e)||word(a->ram,0xe04)!=ha||word(b->ram,0xe04)!=hb){fprintf(stderr,"FAIL transient digital phase=%u dm=%u yaw=%d,%d\n",phase,dm,(int16_t)word(a->ram,0xe7e),(int16_t)word(b->ram,0xe7e));return 3;}
   assert(own[0]&&own[1]);
  }
  /* Digital momentum must survive a transient analog tap. */
  for(unsigned phase=0;phase<3;phase++){
   ZtMpCombatMember*a=m->session.actors[0];
   for(unsigned j=0;j<32;j++)vb(m,0,0,1,0);
   unsigned held=word(a->ram,0xe7e);assert(held>0&&!own[0]);
   for(unsigned j=0;j<4;j++)vb(m,j==phase?-32767:0,0,0,0);
   assert(word(a->ram,0xe7e)>0&&word(a->ram,0xe7e)<held&&!own[0]);
  }
  ZtMpCombatMember*a=m->session.actors[0];for(unsigned j=0;j<4;j++)vb(m,0,0,1,0);int v=(int16_t)word(a->ram,0xe7e);assert(v>0&&v<16&&!own[0]&&own[1]);
  for(unsigned j=0;j<24;j++){vb(m,0,0,1,0);}
  unsigned held=word(a->ram,0xe7e);assert(held>0&&held<=16);
  for(unsigned j=0;j<4;j++){vb(m,0,0,0,0);}
  assert(word(a->ram,0xe7e)>0&&word(a->ram,0xe7e)<held);
  zt_mp_mode_stop(m);
 }
 for(unsigned dm=0;dm<2;dm++){
  ZtMpSetup z;zt_mp_defaults(&z);z.enabled=1;z.humans=1;z.bots=1;z.deathmatch=dm;z.score_limit=z.time_limit=0;z.character[0]=0;z.character[1]=4;
  memset(own,0,sizeof own);ZtMpMode*m=zt_mp_mode_start(rom,2097152,&z,0,0,100,1);assert(m);assert(zt_mp_mode_cheat_toggle(m,0,ZT_MP_CHEAT_INVINCIBLE));
  for(unsigned phase=0;phase<4;phase++){
   ZtMpCombatMember*a=m->session.actors[0];
   for(unsigned j=0;j<4;j++){vb(m,32767,0,0,0);}
   assert(word(a->ram,0xe7e)==16);unsigned heading=word(a->ram,0xe04);
   for(unsigned j=0;j<phase;j++){vb(m,32767,0,0,0);}
   for(unsigned j=phase;j<12;j++){vb(m,0,0,0,0);}
   assert(!word(a->ram,0xe7e)&&word(a->ram,0xe04)==heading);
  }
  zt_mp_mode_stop(m);
 }
 printf("PASS 12 mixed-input transient cases; %u phase/direction/mode cases, two independent humans, heading, deadzone, smooth pose, digital takeover and release; 8 single-human/bot cases\n",cases);free(rom);return 0;
}
