#ifdef R485_REFERENCE
#include "../verification/r486/zt_mp_mode_r485_reference.h"
#else
#include "../new/multiplayer/zt_mp_mode.c"
#endif
#include <assert.h>
static ZtMpCommand sample(unsigned k){return (ZtMpCommand){.pad=0x80u|(k==1?0x20u:0),.flags=k==2?ZT_MP_CMD_PREVIOUS:0};}
static void vb(ZtMpMode*m,unsigned a,unsigned b){ZtMpCommand c[36]={0};c[0]=sample(a);c[1]=sample(b);assert(zt_mp_mode_vblank(m,c)==1);}
static int check_pending(ZtMpMode*m,unsigned i,unsigned k){unsigned next=!!(m->pending[i].pad&0x20),prev=!!(m->pending[i].flags&ZT_MP_CMD_PREVIOUS);return next==(k==1)&&prev==(k==2);}
int main(int argc,char**argv){assert(argc==2);uint8_t*rom=malloc(2097152);FILE*f=fopen(argv[1],"rb");assert(rom&&f&&fread(rom,1,2097152,f)==2097152);fclose(f);unsigned cases=0;
 for(unsigned dm=0;dm<2;dm++){
  ZtMpSetup s;zt_mp_defaults(&s);s.enabled=1;s.humans=2;s.bots=0;s.deathmatch=dm;s.character[0]=s.character[1]=0;s.score_limit=s.time_limit=0;
  ZtMpMode*m=zt_mp_mode_start(rom,2097152,&s,0,0,100,1);assert(m);
  for(unsigned i=0;i<2;i++)assert(zt_mp_mode_cheat_toggle(m,i,ZT_MP_CHEAT_INVINCIBLE));
  for(unsigned order=0;order<2;order++)for(unsigned first=0;first<3;first++)for(unsigned second=first+1;second<4;second++){
   for(unsigned j=0;j<48;j++)vb(m,0,0);
   ZtMpCombatMember *a=m->session.actors[0],*b=m->session.actors[1];uint8_t old[2][5];memcpy(old[0],a->ram+0x104a,5);memcpy(old[1],b->ram+0x104a,5);
   assert(a->ram[0x1051]==255&&b->ram[0x1051]==255&&!word(a->ram,0x105a)&&!word(b->ram,0x105a));
   unsigned k=order+1,l=3-k;
   for(unsigned j=0;j<4;j++){vb(m,j==first?k:j==second?l:0,j==first?l:j==second?k:0);if(j<3){unsigned expected=j<first?0:j<second?k:l;unsigned other=j<first?0:3-expected;if(!check_pending(m,0,expected)||!check_pending(m,1,other)){fprintf(stderr,"FAIL mode=%u first=%u second=%u order=%u sample=%u pending=%02x/%04x %02x/%04x\n",dm,first,second,order,j,m->pending[0].pad,m->pending[0].flags,m->pending[1].pad,m->pending[1].flags);return 2;}}}
   for(unsigned i=0;i<5;i++){if(a->ram[0x104a+i]!=old[0][(i+(l==1?1:4))%5]||b->ram[0x104a+i]!=old[1][(i+(k==1?1:4))%5]){fprintf(stderr,"FAIL actual inventory rotation mode=%u first=%u second=%u order=%u slot=%u\n",dm,first,second,order,i);return 3;}}
   cases++;
  }
  zt_mp_mode_stop(m);
 }
 printf("PASS %u paired selection cases: latest direction wins in actual native inventory, independent players, all six ordered sample pairs, co-op and deathmatch\n",cases);free(rom);return 0;
}
