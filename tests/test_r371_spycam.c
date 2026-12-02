#define main r370_main
#include "test_r370_multiplayer.c"
#undef main
typedef struct { unsigned key,owner; int token; unsigned state; } Input;
static int key_read(void *u,unsigned key){return ((Input*)u)->key==key;}
static unsigned pad_read(void *u,unsigned viewer,int token){Input*i=u;return i->owner==viewer&&i->token==token?i->state:0;}
int main(void){
 ZtMpSetup s,t;zt_mp_defaults(&s);s.enabled=1;s.humans=4;s.bots=32;
 for(unsigned v=0;v<4;v++)for(unsigned a=0;a<2;a++){
  assert(s.spy_key[v][a]==0&&zt_mp_spy_pad(&s,v,a)==-1);
  assert(zt_mp_spy_bind_key(&s,v,a,0xffc7u+v*2+a));
  assert(zt_mp_spy_bind_pad(&s,v,a,a?-33:63));
 }
 assert(!zt_mp_spy_bind_key(&s,3,0,s.spy_key[0][0]));assert(!zt_mp_spy_bind_pad(&s,0,1,63));assert(!zt_mp_spy_bind_pad(&s,0,0,-34));
 char path[]="/tmp/zt_r371_XXXXXX";int fd=mkstemp(path);assert(fd>=0);close(fd);assert(zt_mp_save(&s,path)&&zt_mp_load(&t,path)&&!memcmp(&s,&t,sizeof s));
 FILE *file=fopen(path,"w");assert(file);fputs("enabled=1\nspy_key0_0=105\nspy_key0_1=105\nspy_key1_0=105\nspy_pad0_0=97\nspy_pad0_1=97\nspy_pad1_0=33\nspy_pad4_0=97\n",file);fclose(file);assert(zt_mp_load(&t,path));assert(t.spy_key[0][0]==105&&!t.spy_key[0][1]&&!t.spy_key[1][0]&&zt_mp_spy_pad(&t,0,0)==63&&zt_mp_spy_pad(&t,0,1)==-1&&zt_mp_spy_pad(&t,1,0)==-1);
 file=fopen(path,"w");assert(file);fputs("enabled=1\nhumans=4\n",file);fclose(file);assert(zt_mp_load(&t,path));for(unsigned v=0;v<4;v++)for(unsigned a=0;a<2;a++)assert(!t.spy_key[v][a]&&zt_mp_spy_pad(&t,v,a)==-1);unlink(path);
 ZtMpSession m={0};Fixture f={0};ZtMpSpyLatch l[4]={{0}};assert(zt_mp_start(&m,&s,&ops,&f));for(unsigned i=0;i<36;i++)assert(zt_mp_move(&m,i,i));
 for(unsigned v=0;v<4;v++){
  unsigned orig=m.spy[v];for(unsigned i=1;i<=36;i++){
   assert(zt_mp_spy_input(&m,v,&l[v],1,0,0,1));assert(m.spy[v]==(orig+i)%36);assert(!zt_mp_spy_input(&m,v,&l[v],1,0,0,1));assert(!zt_mp_spy_input(&m,v,&l[v],0,0,0,1));assert(m.level[v]==v);
  }
  for(unsigned i=1;i<=36;i++){assert(zt_mp_spy_input(&m,v,&l[v],0,0,2,1));assert(m.spy[v]==(orig+36-i)%36);}
 }
 assert(zt_mp_spy_input(&m,0,&l[0],2,0,0,1)&&m.spy[0]==35);
 assert(zt_mp_spy_input(&m,0,&l[0],2,1,0,1)&&m.spy[0]==0);
 assert(!zt_mp_spy_input(&m,1,&l[1],3,0,0,1)&&m.spy[1]==1);assert(!zt_mp_spy_input(&m,2,&l[2],1,0,0,0));assert(!zt_mp_spy_input(&m,2,&l[2],1,0,0,1));
 assert(zt_mp_spy(&m,0,35));assert(zt_mp_spy(&m,1,35));uint32_t out[16];assert(zt_mp_render(&m,out,4,4,4)&&out[0]==3536&&out[2]==3536);assert(zt_mp_move(&m,35,47));assert(zt_mp_render(&m,out,4,4,4)&&out[0]==4736&&out[2]==4736);assert(m.level[0]==0&&m.level[1]==1);
 /* Actual configured keys and device-owned pad tokens feed the coordinator. */
 memset(l,0,sizeof l);Input in={s.spy_key[3][0],2,-33,2};
 unsigned prior[4];memcpy(prior,m.spy,sizeof prior);
 for(unsigned v=0;v<4;v++)assert(zt_mp_spy_poll(&m,v,&l[v],key_read,pad_read,&in,1)==(v>=2));
 assert(m.spy[0]==prior[0]&&m.spy[1]==prior[1]&&m.spy[2]==(prior[2]+35)%36&&m.spy[3]==(prior[3]+1)%36);
 in.state=0;assert(!zt_mp_spy_poll(&m,3,&l[3],key_read,pad_read,&in,1));
 m.setup.spycam=0;assert(!zt_mp_spy_cycle(&m,0,1));zt_mp_stop(&m);assert(!f.actors&&!f.worlds);
 puts("PASS four independent profiles, persistence/migration, conflicts, 288 directional cycles, held input, pad taps, pause gating, cross-level spycam following target transitions");return 0;
}
