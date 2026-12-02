#define main old_shared_main
#include "test_r420_shared_tick.c"
#undef main
#include "retail_rom_check.h"
extern void module_dispatch(ZTCpu *,uint32_t,uint32_t);
static unsigned ids[8],count;static uint16_t tiles[36];static unsigned writes;
static void voice_ref_hook(ZTCpu*c){if(c->last_pc==0xd796){assert(count<8);ids[count++]=c->d[0]&65535;}}
static uint32_t voice_ref_read(ZTCpu*c,uint32_t a,unsigned n){(void)c;(void)a;(void)n;return 0;}
static void voice_ref_write(ZTCpu*c,uint32_t a,uint32_t v,unsigned n){(void)c;(void)n;if(a==0xc00000||a==0xc00002){assert(writes<36);tiles[writes++]=v;}}
static void queue_voice(uint8_t*r,unsigned addr,unsigned flags){memset(r+0x88c,0,0x912 - 0x88c);put(r,0x2716,0);put(r,0x2718,0);r[0x15]=flags;put(r,0x90e,1);lng(r,0x8ce,addr);}
static void field(uint8_t*r){put(r,0x8cc,word(r,0x8cc)-1);if(word(r,0x2718))put(r,0x2718,word(r,0x2718)-1);}
static int voice_sink(void*u,const ZtMpCombatSound*s,size_t n){unsigned *id=u;if(n)*id=s[0].sound;return 1;}
int main(int argc,char**argv){assert(argc==2);uint8_t*rom=malloc(2097152),*r=calloc(1,65536),*ref=calloc(1,65536);FILE*f=fopen(argv[1],"rb");assert(rom&&r&&ref&&f&&fread(rom,1,2097152,f)==2097152);fclose(f);assert(zt_test_is_exact_retail_rom(rom,2097152));
 unsigned cases=0,requests=0;unsigned messages[]={0x1e5c2,0x1e64c,0x1e7ea,0x1e7b8};
 for(unsigned msg=0;msg<(0x1ef14 - 0x1ee28)/4;msg++)for(unsigned flags=0;flags<4;flags++){
  unsigned address=word(rom,0x1ee28+4*msg)*65536u+word(rom,0x1ee2a+4*msg);
  memset(r,0,65536);queue_voice(r,address,flags);memcpy(ref,r,65536);uint16_t panel[36]={0};unsigned valid=0;
  for(unsigned t=0;t<80;t++){
   for(unsigned v=0;v<4;v++){field(r);field(ref);}count=writes=0;
   ZTCpu c={0};c.ram=ref;c.rom=rom;c.rom_len=2097152;c.a[6]=0xff8000;c.a[7]=0xffef00;c.irq_at=INT64_MAX;c.step_limit=100000;c.io_read=voice_ref_read;c.io_write=voice_ref_write;c.raster_hook=voice_ref_hook;module_dispatch(&c,0x1e0fa,0);assert(!c.fault&&c.a[7]==0xffef04);
   ZtMpRadioVoice journal={0};if(!zt_mp_radio_tick_voice(r,rom,2097152,panel,&valid,&journal)){fprintf(stderr,"rejected msg=%x flags=%u tick=%u count=%u\n",address,flags,t,count);return 2;}
   assert(journal.valid&&journal.count==count&&journal.active==(word(ref,0x2716)!=0));for(unsigned i=0;i<count;i++)assert(journal.sound[i]==ids[i]);assert(!memcmp(r+0x88c,ref+0x88c,0x912 - 0x88c));if(writes)assert(writes==36&&valid&&!memcmp(panel,tiles,sizeof tiles));requests+=count;cases++;
  }
 }
 assert(requests>0);printf("PASS %u native radio ticks, %u matching sound requests, all 59 retail message-table entries, all option pairs\n",cases,requests);fflush(stdout);
 queue_voice(r,messages[0],3);unsigned valid=0;uint16_t p[36];assert(zt_mp_radio_tick(r,rom,2097152,p,&valid)&&valid&&!word(r,0x2716));
 for(unsigned dm=0;dm<2;dm++){
  ZtMpSetup s;zt_mp_defaults(&s);s.enabled=1;s.humans=2;s.bots=0;s.level=0;s.deathmatch=dm;s.score_limit=s.time_limit=0;s.character[0]=s.character[1]=0;
  ZtMpMode*m=zt_mp_mode_start(rom,2097152,&s,0,0,100,1);assert(m&&m->audio_on);ZtMpCombatWorld*w=m->session.worlds[0].context;ZtMpCombatMember*a=m->session.actors[0],*b=m->session.actors[1];queue_voice(a->ram,messages[0],3);queue_voice(b->ram,messages[3],3);assert(zt_mp_mode_cheat_toggle(m,0,ZT_MP_CHEAT_INVINCIBLE)&&zt_mp_mode_cheat_toggle(m,1,ZT_MP_CHEAT_INVINCIBLE));
  ZtMpCommand cmd[36]={0};unsigned heard[2]={0};ZtMpCombatAudioCursor cursor[2]={0};unsigned long before=m->audio.commands;for(unsigned v=0;v<4;v++)assert(zt_mp_mode_vblank(m,cmd)==1&&m->audio_on);
  assert(w->radio_voice[0].count==1&&w->radio_voice[0].sound[0]==63&&w->radio_voice[1].count==1&&w->radio_voice[1].sound[0]==161);for(unsigned i=0;i<2;i++){assert(zt_mp_combat_audio(w,i,&cursor[i],voice_sink,&heard[i])==1);assert(zt_mp_combat_audio(w,i,&cursor[i],voice_sink,&heard[i])==0);}assert(heard[0]==63&&heard[1]==161&&m->audio.commands>before);
  m->session.spy[0]=1;unsigned found=0;for(unsigned v=0;v<100;v++){assert(zt_mp_mode_vblank(m,cmd)==1&&m->audio_on);if(w->radio_voice[1].count&&w->radio_voice[1].sound[0]==156)found=1;}assert(found&&!m->audio.game->z80.fault);printf("PASS live dm=%u independent radio journals, audio synthesis and Spycam subject switch\n",dm);fflush(stdout);
  unsigned kind=11;assert(zt_mp_mode_cheat_grant(m,0,kind)||word(a->ram,0x1036+4*a->ram[0x104a])==kind);
  for(unsigned t=0;t<300&&word(a->ram,0x1036+4*a->ram[0x104a])!=kind;t++){cmd[0].pad=t%16==0?32:0;assert(zt_mp_mode_tick(m,cmd)==1);}assert(word(a->ram,0x1036+4*a->ram[0x104a])==kind);cmd[0].pad=0;for(unsigned t=0;t<20;t++)assert(zt_mp_mode_tick(m,cmd)==1);
  queue_voice(a->ram,messages[0],3);queue_voice(b->ram,messages[3],3);assert(zt_mp_mode_tick(m,cmd)==1);assert(word(a->ram,0x2716)&&word(b->ram,0x2716));
  unsigned interrupted=0;for(unsigned t=0;t<40&&!interrupted;t++){cmd[0].pad=t%20<12?16:0;assert(zt_mp_mode_tick(m,cmd)==1);const ZtMpWeaponEvent*e=&w->result.weapons[0];for(unsigned k=0;k<e->sound_count;k++)if(e->sound_preempt[k]&&(w->result.weapon_listeners[0]&2)){assert(!word(b->ram,0x2716));interrupted=1;}}
  assert(interrupted);printf("PASS live dm=%u shared rocket shot interrupts listener's private voice\n",dm);fflush(stdout);zt_mp_mode_stop(m);
 }
 free(ref);free(r);free(rom);return 0;
}
