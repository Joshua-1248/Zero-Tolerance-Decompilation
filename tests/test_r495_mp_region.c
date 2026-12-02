/* Production mode: directed transition producer countdown, not a cleared
 * campaign. The original region loader, private inventories and live ticks
 * all execute using the retail ROM. */
#include "../new/multiplayer/zt_mp_mode.c"
#include <assert.h>
static unsigned quantity(const ZtMpCombatMember *m,unsigned k){if(m->bank){for(unsigned i=0;i<15;i++)if(m->bank->bank.items[i].kind==k)return m->bank->bank.items[i].amount;}else for(unsigned i=0;i<5;i++)if(word(m->ram,0x1036+4*i)==k)return word(m->ram,0x1038+4*i);return 0;}
int main(int argc,char **argv){assert(argc==2);uint8_t *rom=malloc(2097152);FILE*f=fopen(argv[1],"rb");assert(rom&&f&&fread(rom,1,2097152,f)==2097152);fclose(f);
unsigned total=0,frames=0,rollback=0;
for(unsigned expanded=0;expanded<2;expanded++)for(unsigned layout=0;layout<3;layout++){
 ZtMpSetup setup;zt_mp_defaults(&setup);setup.enabled=1;setup.deathmatch=0;setup.level=0;setup.humans=layout==2?4:layout==1?1:2;setup.bots=layout==1?2:0;setup.spycam=1;setup.score_limit=setup.time_limit=0;for(unsigned i=0;i<36;i++)setup.character[i]=i%5;
 ZtMpMode *m=zt_mp_mode_start(rom,2097152,&setup,expanded,0,100,1);assert(m);unsigned n=setup.humans+setup.bots;ZtMpCombatMember *member[36]={0};uint8_t *ram[36]={0};struct zt_native_bank *bank[36]={0};
 for(unsigned i=0;i<n;i++){member[i]=m->session.actors[i];ram[i]=member[i]->ram;bank[i]=member[i]->bank;for(unsigned k=1;k<=14;k++){if(!expanded&&k!=8&&k!=7)continue;zt_mp_mode_cheat_grant(m,i,k);}put(ram[i],0xde4,65+i);put(ram[i],0xde6,65+i);assert(zt_mp_mode_cheat_toggle(m,i,ZT_MP_CHEAT_INVINCIBLE));assert(zt_mp_mode_cheat_toggle(m,i,ZT_MP_CHEAT_AMMO));assert(zt_mp_mode_cheat_toggle(m,i,ZT_MP_CHEAT_ITEMS));}
 if(expanded){for(unsigned i=0;i<n;i++){for(unsigned j=0;j<15;j++){if(bank[i]->bank.items[j].kind==11&&bank[i]->bank.items[j].amount>17){bank[i]->bank.items[j].amount-=17;break;}}assert(!zt_native_publish(bank[i],ram[i],RAM,rom,2097152));}}
 if(!expanded&&!layout){ZtMpCombatWorld *old=m->session.worlds[0].context;old->pending_transition=(ZtMpTransitionPreview){0,1,ZT_MP_TRANSITION_CAMPAIGN};uint8_t snapshot[RAM];memcpy(snapshot,ram[0],RAM);unsigned hp0=word(ram[1],0xde4);put(ram[1],0xde4,101);assert(!campaign_advance(m));assert(m->session.worlds[0].context==old&&!m->session.worlds[16].context&&m->world.level==0&&m->session.actors[0]==member[0]&&!memcmp(snapshot,ram[0],RAM));put(ram[1],0xde4,hp0);old->pending_transition=(ZtMpTransitionPreview){0};rollback++;puts("PASS rejected second participant: first staged participant and old world not committed");}
 assert(zt_mp_spy(&m->session,0,n-1));assert(m->audio_on);ZTR158Game *audio=m->audio.game;ZtMpCommand cmd[36]={0};
 for(unsigned region=0;region<2;region++){
  for(unsigned t=0;t<6;t++)assert(zt_mp_mode_tick(m,cmd)==1);
  unsigned before[36][15]={0},hp[36]={0};for(unsigned i=0;i<n;i++){for(unsigned k=1;k<=14;k++)before[i][k]=quantity(member[i],k);hp[i]=word(ram[i],0xde4);}
  ZtMpCombatWorld*w=m->session.worlds[region*16].context;assert(w);w->pending_transition.countdown=1;uint64_t tick=m->session.ticks;unsigned score[36];memcpy(score,m->session.score,sizeof score);
  assert(zt_mp_mode_tick(m,cmd)==1&&m->region_sequence&&m->ending);uint8_t frozen[RAM];memcpy(frozen,w->ram,RAM);uint32_t ref[320*224];unsigned shown=0;uint64_t af=m->ending->audio.frames_out;
  for(unsigned f=0;f<1000&&m->region_sequence;f++){cmd[0].pad=f<300?16:f<360?0:f%60<8?16:0;assert(zt_mp_mode_vblank(m,cmd)==1);assert(m->session.ticks==tick+1);if(f<360)assert(m->region_sequence);if(m->region_sequence){const uint32_t *px;unsigned pw,ph;assert(!memcmp(frozen,w->ram,RAM)&&zt_mp_mode_frame(m,&px,&pw,&ph)&&pw==320&&ph==224&&!zt_mp_mode_view(m,0)&&!zt_native_menu_vdp_frame(&m->ending->vdp,ref,320,320,224)&&!memcmp(px,ref,sizeof ref));assert(m->ending->audio.frames_out>=af);shown++;}}
  cmd[0].pad=0;assert(!m->region_sequence&&!m->ending&&shown>=360);printf("PASS %u visible checkpoint frames, held input and idle wait, frozen world and native VDP\n",shown);assert(m->session.ticks==tick+1&&m->world.level==16*(region+1)&&!m->session.worlds[region*16].context&&m->session.spy[0]==n-1);
  assert(!memcmp(score,m->session.score,sizeof score));assert(m->session.worlds[16*(region+1)].members==((UINT64_C(1)<<n)-1));
  for(unsigned i=0;i<n;i++){assert(m->session.actors[i]==member[i]&&member[i]->ram==ram[i]&&member[i]->bank==bank[i]&&m->session.level[i]==16*(region+1));assert(word(ram[i],0xde4)==hp[i]&&member[i]->alive);for(unsigned k=1;k<=14;k++)if(before[i][k]){unsigned expected=expanded?before[i][k]:before[i][k]&0xff00u;unsigned c=word(ram[i],0x1030),cap=word(rom,0x11240+2*k);for(unsigned j=0;j<2;j++)if(word(rom,0xf98+8*c+4*j)==k){expected+=word(rom,0xf9a+8*c+4*j);if(expected>cap)expected=cap;}if(quantity(member[i],k)!=expected)fprintf(stderr,"quantity mismatch i=%u k=%u before=%u expected=%u got=%u\n",i,k,before[i][k],expected,quantity(member[i],k));assert(quantity(member[i],k)==expected);}}
  for(unsigned i=0;i<n;i++){fprintf(stderr,"post transition i=%u sel=%u kind=%u attr=%u pending=%u delay=%u anim=%u\n",i,ram[i][0x104a],word(ram[i],0x1036+4*ram[i][0x104a]),ram[i][0x1050],ram[i][0x1051],word(ram[i],0x1058),word(ram[i],0x105a));}const uint32_t*p;unsigned x,y;assert(zt_mp_mode_frame(m,&p,&x,&y));frames++;
  for(unsigned t=0;t<20;t++){for(unsigned v=0;v<4;v++){assert(zt_mp_mode_vblank(m,cmd)==1);assert(m->audio_on&&m->audio.game==audio);}assert(zt_mp_mode_frame(m,&p,&x,&y));frames++;}
  printf("PASS expanded=%u humans=%u bots=%u region=%u -> %u retained actor/RAM/bank pointers, health, inventory, Spycam, session tick; 21 rendered frames\n",expanded,setup.humans,setup.bots,region,region+1);fflush(stdout);total++;
 }
 zt_mp_mode_stop(m);
}
free(rom);printf("PASS %u live region handoffs, %u frames, %u rejected handoff rollback\n",total,frames,rollback);return 0;}
