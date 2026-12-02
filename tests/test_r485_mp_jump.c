#ifdef R484_REFERENCE
#include "../verification/r485/zt_mp_mode_r484_reference.h"
#else
#include "../src/multiplayer/zt_mp_mode.c"
#endif
#include "../src/multiplayer/zt_mp_turn_input.h"
#include "native_controls_r159.h"
#include <assert.h>
static ZtMpCommand sample(int jump,int crouch,int axis,unsigned *own,int commit){
 ZTR159Controls c;zt_r159_controls_defaults(&c);c.scheme=ZT_R159_MODERN;
 ZTHostGamepadR151 pad;zt_host_pad_init(&pad);pad.enabled=1;pad.fd=0;pad.axis_count=4;pad.axes[3]=axis;
 unsigned char keys[ZT_R159_ACTIONS]={0};keys[ZT_R159_JUMP]=jump;keys[ZT_R159_CROUCH]=crouch;
 ZTR160Motion m;uint8_t b;zt_r160_modern_sample(&c,keys,&pad,&m,&b);
 ZtMpCommand cmd={.pad=0x80|(b&0x30),.turn=m.turn,.flags=zt_mp_turn_input(own,&m,commit)};
 if(m.jump)cmd.pad|=0x41;else if(m.crouch)cmd.pad|=0x42;
 return cmd;
}
static void vb(ZtMpMode*m,ZtMpCommand a,ZtMpCommand b){ZtMpCommand c[36]={0};c[0]=a;c[1]=b;assert(zt_mp_mode_vblank(m,c)==1);}
static int airborne(const ZtMpCombatMember*a){return (int16_t)word(a->ram,0xe1a)>0 || (int16_t)word(a->ram,0xe20)>0;}
int main(int argc,char**argv){assert(argc==2);uint8_t*rom=malloc(2097152);FILE*f=fopen(argv[1],"rb");assert(rom&&f&&fread(rom,1,2097152,f)==2097152);fclose(f);unsigned cases=0;
 for(unsigned dm=0;dm<2;dm++){
  ZtMpSetup s;zt_mp_defaults(&s);s.enabled=1;s.humans=2;s.bots=0;s.deathmatch=dm;s.character[0]=s.character[1]=0;s.score_limit=s.time_limit=0;
  ZtMpMode*m=zt_mp_mode_start(rom,2097152,&s,0,0,100,1);assert(m);
  for(unsigned i=0;i<2;i++)assert(zt_mp_mode_cheat_toggle(m,i,ZT_MP_CHEAT_INVINCIBLE));
  ZtMpCombatMember*a=m->session.actors[0],*b=m->session.actors[1];unsigned own[2]={0};
  for(unsigned phase=0;phase<4;phase++){
   for(unsigned k=0;k<180;k++)vb(m,(ZtMpCommand){.pad=0x80},(ZtMpCommand){.pad=0x80});
   assert(!airborne(a)&&!airborne(b)&&!word(a->ram,0xe1a));
   for(unsigned j=0;j<4;j++)vb(m,sample(0,0,32767,&own[0],j==3),sample(0,0,-32767,&own[1],j==3));
   unsigned ha=word(a->ram,0xe04),hb=word(b->ram,0xe04);
   for(unsigned j=0;j<4;j++)vb(m,sample(j==phase,0,0,&own[0],j==3),sample(0,0,0,&own[1],j==3));
   if(!airborne(a)||airborne(b)||word(a->ram,0xe7e)||word(b->ram,0xe7e)||word(a->ram,0xe04)!=ha||word(b->ram,0xe04)!=hb){fprintf(stderr,"FAIL mode=%u phase=%u jump=%u,%u yaw=%d,%d\n",dm,phase,airborne(a),airborne(b),(int16_t)word(a->ram,0xe7e),(int16_t)word(b->ram,0xe7e));return 2;}
   cases++;
  }
  for(unsigned kind=0;kind<3;kind++){
   for(unsigned k=0;k<180;k++)vb(m,(ZtMpCommand){.pad=0x80},(ZtMpCommand){.pad=0x80});
   assert(!airborne(a)&&!word(a->ram,0xe1a));
   vb(m,sample(1,0,0,&own[0],0),(ZtMpCommand){.pad=0x80});
   if(kind==2)zt_mp_mode_pause(m);
   for(unsigned j=1;j<4;j++)vb(m,kind==0?sample(0,1,0,&own[0],j==3):kind==1?(ZtMpCommand){0}:sample(0,0,0,&own[0],j==3),(ZtMpCommand){.pad=0x80});
   assert(!airborne(a));cases++;
  }
  for(unsigned k=0;k<180;k++)vb(m,(ZtMpCommand){0},(ZtMpCommand){0});
  assert(!airborne(a));vb(m,(ZtMpCommand){.pad=0x41},(ZtMpCommand){0});
  for(unsigned j=1;j<4;j++){vb(m,(ZtMpCommand){0},(ZtMpCommand){0});}assert(!airborne(a));cases++;
  zt_mp_mode_stop(m);
 }
 printf("PASS %u cases: Modern jump tap phase, simultaneous analog release, independent player, crouch/Original/pause cancellation, Original input unchanged\n",cases);free(rom);return 0;
}
