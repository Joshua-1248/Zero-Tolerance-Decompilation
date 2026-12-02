#define _POSIX_C_SOURCE 200809L
#include "../src/multiplayer/zt_mp_mode.c"
#include <assert.h>
static void spawn_policy(void){
 uint8_t pass[1024]={0},used[1024]={0};unsigned seed=330,best=0;
 for(unsigned x=10;x<=20;x++)pass[320+x]=1;
 pass[seed-2]=1;used[seed]=1;
 assert(zt_mp_spawn_cell(pass,used,seed,0,&best)&&best==331);
 assert(zt_mp_spawn_cell(pass,used,seed,1,&best)&&best==340);
 memset(used,1,sizeof used);assert(!zt_mp_spawn_cell(pass,used,seed,1,&best));
 puts("PASS shared spawn policy: reachable cells, occupancy, separation and blocked retry");
}
static void initial_spawn(const uint8_t*rom){
 unsigned distance[2]={0};
 for(unsigned dm=0;dm<2;dm++){
  ZtMpSetup setup;zt_mp_defaults(&setup);setup.enabled=1;setup.humans=2;setup.bots=0;setup.deathmatch=dm;setup.level=0;
  ZtMpMode*m=zt_mp_mode_start(rom,2097152,&setup,0,0,100,1);assert(m);
  ZtMpCombatWorld*w=m->session.worlds[0].context;ZtMpCombatMember*a=m->session.actors[0],*b=m->session.actors[1];
  unsigned x=word(a->ram,0xdec)>>8,y=word(a->ram,0xdee)>>8,xx=word(b->ram,0xdec)>>8,yy=word(b->ram,0xdee)>>8;
  unsigned from=32*y+x,to=32*yy+xx,grid=GRID+1024*a->ram[0x1029],next;uint8_t pass[1024];
  for(unsigned i=0;i<1024;i++)pass[i]=!w->ram[0x7bc6+w->ram[grid+i]];
  assert(from!=to&&zt_mp_bot_route(pass,from,to,1024,&next));
  distance[dm]=(unsigned)(abs((int)x-(int)xx)+abs((int)y-(int)yy));
  zt_mp_mode_stop(m);
 }
 printf("Initial spawn: Co-Op separation=%u cells, Deathmatch=%u cells\n",distance[0],distance[1]);assert(distance[1]>distance[0]);
}
int main(int argc,char **argv){
 assert(argc==2);uint8_t*rom=malloc(2097152);FILE*f=fopen(argv[1],"rb");assert(rom&&f&&fread(rom,1,2097152,f)==2097152);fclose(f);spawn_policy();initial_spawn(rom);
 ZtMpSetup setup;zt_mp_defaults(&setup);setup.enabled=1;setup.humans=1;setup.bots=1;setup.deathmatch=0;setup.level=0;
 ZtMpMode*m=zt_mp_mode_start(rom,2097152,&setup,0,0,100,1);assert(m);
 ZtMpCombatWorld*w=m->session.worlds[0].context;ZtMpCombatMember*a=m->session.actors[0],*b=m->session.actors[1];unsigned g=GRID+1024*a->ram[0x1029],start=0;
 for(unsigned y=2;y<30&&!start;y++)for(unsigned x=2;x<27;x++){unsigned c=y*32+x;int ok=1;for(unsigned k=0;k<4;k++)if(w->ram[0x7bc6+w->ram[g+c+k]])ok=0;if(ok){start=c;break;}}
 assert(start);assert(!w->life.snapshot.count);
 put(a->ram,0xdec,(start%32+3)*256+128);put(a->ram,0xdee,start/32*256+128);
 put(b->ram,0xdec,start%32*256+128);put(b->ram,0xdee,start/32*256+128);
 unsigned initial=word(b->ram,0xdec);put(b->ram,0xe04,128);put(b->ram,0xe00,word(rom,0x8124+4*128));put(b->ram,0xe02,word(rom,0x8126+4*128));
 ZtMpCombatMember roster[36]={0};roster[0]=*a;roster[1]=*b;ZtMpCommand cmd[36]={0},bot;
 assert(zt_mp_bot_command(w->ram,&w->life,roster,1,3,0,rom,2097152,&bot)&&bot.pad&&!(bot.pad&16));
 for(unsigned n=0;n<120;n++)assert(zt_mp_mode_vblank(m,cmd)==1);
 printf("Co-op bot x=%u -> %u; moved mask=%llx; ticks=%llu\n",initial,word(b->ram,0xdec),(unsigned long long)m->moved,(unsigned long long)m->session.ticks);
 assert(m->moved&2);assert(word(b->ram,0xdec)>initial);assert(!(m->fired&2));
 zt_mp_mode_stop(m);free(rom);puts("PASS actual mode co-op bot follows human without firing");return 0;
}
