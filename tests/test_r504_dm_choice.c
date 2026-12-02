#include "../new/multiplayer/zt_mp_mode.c"
#include "retail_rom_check.h"
#include <assert.h>
static void dead(ZtMpCombatMember*a){a->alive=0;put(a->ram,0xde4,0);put(a->ram,0xde6,0);put(a->ram,0xde2,1);}
static void vb(ZtMpMode*m,unsigned a,unsigned b){ZtMpCommand c[36]={0};c[0].pad=a;c[1].pad=b;assert(zt_mp_mode_vblank(m,c)==1);}
static void pool(ZtMpCombatMember*a){for(unsigned j=0;j<5;j++)assert(a->ram[0x28ec+j]==1);}
int main(int argc,char**argv){assert(argc==3);uint8_t*rom=malloc(2097152);FILE*f=fopen(argv[1],"rb");assert(f&&rom&&fread(rom,1,2097152,f)==2097152);fclose(f);assert(zt_test_is_exact_retail_rom(rom,2097152));
 ZtMpSetup cfg,t;zt_mp_defaults(&cfg);cfg.deathmatch=1;assert(zt_mp_rows(&cfg,11)==13&&!cfg.deathmatch_character_select);zt_mp_adjust(&cfg,11,8,1);assert(cfg.deathmatch_character_select);char name[128];zt_mp_label(&cfg,11,8,name,sizeof name);assert(strstr(name,"On"));assert(zt_mp_save(&cfg,argv[2]));assert(zt_mp_load(&t,argv[2])&&t.deathmatch_character_select);remove(argv[2]);
 for(unsigned ex=0;ex<2;ex++){
  ZtMpSetup s;zt_mp_defaults(&s);s.enabled=1;s.humans=2;s.bots=0;s.deathmatch=1;s.deathmatch_character_select=1;s.level=0;s.character[0]=4;s.character[1]=1;s.score_limit=0;s.time_limit=0;
  ZtMpMode*m=zt_mp_mode_start(rom,2097152,&s,ex,0,100,1);assert(m);ZtMpCombatMember*a=m->session.actors[0],*b=m->session.actors[1];assert(zt_mp_mode_cheat_toggle(m,1,ZT_MP_CHEAT_INVINCIBLE));ZtMpCommand cmd[36]={0};uint32_t frozen[320*224];const uint32_t *pixels;unsigned w,h;
  for(unsigned cycle=0;cycle<6;cycle++){
    unsigned current=word(a->ram,0x1030);dead(a);assert(zt_mp_mode_tick(m,cmd)==1);
    for(unsigned j=0;j<200&&!m->dm_choice[0].ready;j++)vb(m,16,0);
    assert(m->dm_choice[0].ready&&m->dm_choice[0].selected==current&&!m->ending&&!m->retired_characters[0]);pool(a);pool(b);
    assert(zt_mp_mode_frame(m,&pixels,&w,&h)&&w==640&&h==224&&!zt_mp_mode_view(m,0)&&zt_mp_mode_view(m,1));memcpy(frozen,m->dm_choice[0].frame,sizeof frozen);
    uint64_t ticks=m->session.ticks;for(unsigned j=0;j<12;j++)vb(m,16,16);assert(!a->alive&&!m->dm_choice[0].accepted&&m->session.ticks>ticks);assert(zt_mp_mode_frame(m,&pixels,&w,&h)&&!memcmp(frozen,m->dm_choice[0].frame,sizeof frozen));
    vb(m,0,0);unsigned next=current;
    if(cycle!=0){vb(m,8,0);next=(current+1)%5;assert(m->dm_choice[0].selected==next);vb(m,8,0);assert(m->dm_choice[0].selected==next);vb(m,0,0);}
    vb(m,16,0);for(unsigned j=0;j<20&&!a->alive;j++)vb(m,0,0);assert(a->alive&&b->alive&&!m->dm_choice[0].ready&&!m->ending&&word(a->ram,0x1030)==next&&word(b->ram,0x1030)==1);pool(a);pool(b);assert(!m->retired_characters[0]);assert(zt_mp_mode_frame(m,&pixels,&w,&h)&&zt_mp_mode_view(m,0));
  }
  printf("PASS expanded=%u six repeated deaths, default accept, all characters remain available, private frozen view and independent survivor\n",ex);zt_mp_mode_stop(m);
 }
 free(rom);return 0;}
