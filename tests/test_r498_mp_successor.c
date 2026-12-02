#include "../new/multiplayer/zt_mp_mode.c"
#include "retail_rom_check.h"
#include <assert.h>
static void dead(ZtMpCombatMember *a){a->alive=0;put(a->ram,0xde4,0);put(a->ram,0xde6,0);put(a->ram,0xde2,1);}
static unsigned quantity(const ZtMpCombatMember *a,unsigned k){if(a->bank){for(unsigned j=0;j<15;j++)if(a->bank->bank.items[j].kind==k)return a->bank->bank.items[j].amount;}else for(unsigned j=0;j<5;j++)if(word(a->ram,0x1036+4*j)==k)return word(a->ram,0x1038+4*j);return 0;}
int main(int argc,char **argv){assert(argc==2);setvbuf(stdout,NULL,_IONBF,0);uint8_t*rom=malloc(2097152);FILE*f=fopen(argv[1],"rb");assert(rom&&f&&fread(rom,1,2097152,f)==2097152&&fgetc(f)==EOF);fclose(f);assert(zt_test_is_exact_retail_rom(rom,2097152));unsigned cases=0,frames=0;
for(unsigned expanded=0;expanded<2;expanded++){
 for(unsigned region=0;region<3;region++){
 ZtMpSetup setup;zt_mp_defaults(&setup);setup.enabled=1;setup.deathmatch=0;setup.level=region*16;setup.humans=region==1?1:2;setup.bots=region==1?1:0;setup.score_limit=setup.time_limit=0;setup.character[0]=0;setup.character[1]=1;setup.character[4]=1;
 ZtMpMode*m=zt_mp_mode_start(rom,2097152,&setup,expanded,0,100,1);assert(m);ZtMpCombatWorld*w=m->session.worlds[setup.level].context;ZtMpCombatMember*a=m->session.actors[1],*b=m->session.actors[0];assert(a&&b);unsigned old=word(a->ram,0x1030);assert(old==1);uint8_t*ram=a->ram;struct zt_native_bank*bank=a->bank;
 for(unsigned k=1;k<=14;k++)if(expanded||k==7||k==8)zt_mp_mode_cheat_grant(m,1,k);
 if(expanded){for(unsigned j=0;j<15;j++)if(bank->bank.items[j].amount>256)bank->bank.items[j].amount-=j+1;assert(!zt_native_publish(bank,ram,RAM,rom,2097152));}
 unsigned before[15]={0};for(unsigned k=1;k<=14;k++)before[k]=quantity(a,k);
 dead(a);ZtMpCommand cmd[36]={0};assert(zt_mp_mode_tick(m,cmd)==1&&m->successors[1].sequence&&!m->ending&&m->successors[1].available==0x1d&&!m->defeat);
 uint64_t tick=m->session.ticks;unsigned roster_fields=0,target=3,owner_seen=0;
 for(unsigned t=0;t<2000&&m->successors[1].sequence;t++){
  memset(cmd,0,sizeof cmd);
  if(setup.humans==2&&zt_mp_boot_successor_roster(m->successors[1].sequence)){
   unsigned phase=roster_fields++%60;owner_seen|=zt_mp_mode_successor_viewer(m)==1;
   if(roster_fields<80){cmd[0].pad=16;assert(word(m->successors[1].game->ram,0x1030)==old);}else if(phase>=30&&phase<38){if(word(m->successors[1].game->ram,0x1030)==target)cmd[1].pad=16;else cmd[1].forward=256;}
  }
  assert(zt_mp_mode_vblank(m,cmd)==1);assert(m->session.ticks>=tick&&m->session.worlds[setup.level].context==w);
  if(setup.humans==2&&m->successors[1].sequence&&t%15==0){const uint32_t*p;unsigned x,y;uint32_t ref[320*224];assert(zt_mp_mode_frame(m,&p,&x,&y)&&x==640&&y==224);assert(!zt_native_menu_vdp_frame(&m->successors[1].game->vdp,ref,320,320,224) );for(unsigned row=0;row<224;row++)assert(!memcmp(p+row*640+320,ref+row*320,320*sizeof *p));frames++;}
 }
 assert(!m->successors[1].sequence&&!m->ending&&a->alive&&a->ram==ram&&a->bank==bank&&m->session.actors[1]==a&&m->session.worlds[setup.level].context==w);unsigned next=word(ram,0x1030);if(setup.humans==2)assert(next==target&&owner_seen);else assert(next!=old&&next<=4);assert(word(ram,0xde4)==100&&m->retired_characters[1]==(1u<<old)&&!m->retired_characters[0]);assert(!ram[0x28ec+old]&&b->ram[0x28ec+old]);
 for(unsigned k=1;k<=14;k++)if(before[k]){unsigned expected=expanded?before[k]:before[k]&0xff00u;for(unsigned j=0;j<2;j++)if(word(rom,0xf98+8*next+4*j)==k){expected+=word(rom,0xf9a+8*next+4*j);unsigned cap=word(rom,0x11240+2*k);if(expected>cap)expected=cap;}if(quantity(a,k)!=expected)fprintf(stderr,"k=%u actual=%u expected=%u\n",k,quantity(a,k),expected);assert(quantity(a,k)==expected);}
 memset(cmd,0,sizeof cmd);const uint32_t*p;unsigned x,y;assert(zt_mp_mode_frame(m,&p,&x,&y));assert(zt_mp_mode_cheat_toggle(m,0,ZT_MP_CHEAT_INVINCIBLE));assert(zt_mp_mode_cheat_toggle(m,1,ZT_MP_CHEAT_INVINCIBLE));for(unsigned t=0;t<16;t++){for(unsigned v=0;v<4;v++)assert(zt_mp_mode_vblank(m,cmd)==1);assert(zt_mp_mode_frame(m,&p,&x,&y)&&a->alive&&b->alive&&m->audio_on);}
 printf("PASS region=%u expanded=%u human=%u successor=%u shared world retained, inherited inventory, 16 post-succession frames\n",region,expanded,setup.humans==2,next);cases++;zt_mp_mode_stop(m);
 }
}
free(rom);printf("PASS %u live succession cases, %u exact native roster/death frames\n",cases,frames);return 0;}
