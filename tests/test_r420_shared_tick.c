#include "../src/multiplayer/zt_mp_mode.c"
#include <assert.h>
static void position(ZtMpCombatMember*m,const uint8_t*rom,unsigned floor,unsigned cell){
    uint8_t*r=m->ram;put(r,0x1028,floor);put(r,0xdec,256*(cell%32)+128);put(r,0xdee,256*(cell/32)+128);put(r,0xe04,0);put(r,0xe00,word(rom,0x8124));put(r,0xe02,word(rom,0x8126));lng(r,0x1024,0xff0000+GRID+1024*floor);lng(r,0xe12,0xff0000+GRID+1024*floor+cell);lng(r,0xe16,0xff0000+GRID+1024*floor+cell);
    static const unsigned reset[]={0xdf0,0xdf2,0xe1a,0xe1c,0xe20,0xe24,0xe7e,0xe80,0xe82,0xe84,0xe86,0xe88,0x116e,0x1170};for(unsigned i=0;i<sizeof reset/sizeof *reset;i++)put(r,reset[i],0);r[0x2e]=r[0x32]=0;
}
static int sounds(void*ctx,const ZtMpCombatSound*s,size_t n){unsigned *bits=ctx;for(size_t i=0;i<n;i++){if(s[i].sound==103)*bits|=1;if(s[i].sound==106)*bits|=2;}return 1;}
int main(int argc,char**argv){assert(argc==2);uint8_t*rom=malloc(2097152);FILE*f=fopen(argv[1],"rb");assert(rom&&f&&fread(rom,1,2097152,f)==2097152);fclose(f);
 unsigned total=0;
 for(unsigned env=0;env<3;env++)for(unsigned dm=0;dm<2;dm++){
  ZtMpSetup s;zt_mp_defaults(&s);s.enabled=1;s.humans=2;s.bots=2;s.level=env*16;s.deathmatch=dm;s.score_limit=s.time_limit=0;memset(s.character,0,sizeof s.character);
  ZtMpMode*m=zt_mp_mode_start(rom,2097152,&s,0,0,100,1);assert(m);ZtMpCombatWorld*w=m->session.worlds[s.level].context;ZtMpCommand cmd[36]={0};
  for(unsigned i=0;i<4;i++)assert(zt_mp_mode_cheat_toggle(m,i,ZT_MP_CHEAT_INVINCIBLE));
  unsigned renders=0,moved=0;
  for(unsigned t=0;t<120;t++){
   for(unsigned i=0;i<4;i++)put(((ZtMpCombatMember*)m->session.actors[i])->ram,0xeb6,0x1234+i);
   cmd[0].pad=(t%40<24?1:8)|(t%8<4?16:0);cmd[1].pad=(t%50<30?1:4)|(t%10<5?16:0);
   if(zt_mp_mode_tick(m,cmd)!=1){fprintf(stderr,"FAIL env=%u dm=%u t=%u\n",env,dm,t);return 2;}
   for(unsigned i=0;i<4;i++){ZtMpCombatMember*a=m->session.actors[i];assert(a->alive&&word(a->ram,0xeb6)==word(w->ram,0xeb6));}
   moved|=(unsigned)w->result.moved;total++;
   if(t%30==0){const uint32_t*p;unsigned x,y;assert(zt_mp_mode_frame(m,&p,&x,&y));renders++;}
  }
  printf("PASS env=%u dm=%u 120 committed ticks, %u rendered frames, movement mask=%x, phase synchronized\n",env,dm,renders,moved);fflush(stdout);zt_mp_mode_stop(m);
 }
 /* Deliberately altered replacement table: one contact can open a wall and
  * then collect its replacement health tile. Not a claimed retail layout. */
 ZtMpSetup s;zt_mp_defaults(&s);s.enabled=1;s.humans=2;s.bots=0;s.level=0;s.character[0]=s.character[1]=0;
 ZtMpMode*m=zt_mp_mode_start(rom,2097152,&s,0,0,100,1);assert(m);ZtMpCombatWorld*w=m->session.worlds[0].context;ZtMpCombatMember*a=m->session.actors[0],*b=m->session.actors[1];
 unsigned door=1024,raw=0;for(unsigned c=33;c<991;c++){unsigned p=w->ram[0x7bc6+w->ram[GRID+c]];if(p==6||p==7){door=c;raw=p;break;}}assert(door<1024);
 unsigned health=0;while(health<256&&w->ram[0x7bc6+health]!=0x25)health++;assert(health<256);
 w->ram[raw==6?0x62f3:0x62f4]=(uint8_t)health;position(a,rom,0,door);position(b,rom,0,door);put(a->ram,0xde4,50);lng(a->ram,0xe16,0xff0000+GRID+door-1);
 ZtMpCommand cmd[36]={0};assert(zt_mp_mode_cheat_toggle(m,0,ZT_MP_CHEAT_INVINCIBLE));assert(zt_mp_mode_cheat_toggle(m,1,ZT_MP_CHEAT_INVINCIBLE));assert(zt_mp_mode_tick(m,cmd)==1);
 assert(word(a->ram,0xde4)==70&&w->result.tile_sound[0]==103&&w->result.pickup_sound[0]==106&&w->result.tile_address[0]==w->result.pickup_address[0]);
 ZtMpCombatAudioCursor ca={0},cb={0};unsigned hearda=0,heardb=0;assert(zt_mp_combat_audio(w,0,&ca,sounds,&hearda)==1&&hearda==3);assert(zt_mp_combat_audio(w,1,&cb,sounds,&heardb)==1&&heardb==1);assert(zt_mp_combat_audio(w,0,&ca,sounds,&hearda)==0);
 printf("PASS synthetic simultaneous door+health contact, private pickup sound, shared door sound, once-only delivery\n");
 /* Original five-slot rotation must include passive items and empty fists.
  * Seed a valid original inventory, compare against the recovered helper,
  * and let the native weapon animation settle between button edges. */
 ZtMpCombatMember roster[36]={0};roster[0]=*a;ZtMpWeaponEvent e;
 ZTItemInventoryR24 expected={0};unsigned kinds[5]={8,1,0,10,3};
 for(unsigned i=0;i<5;i++){expected.slots[i].kind=(uint16_t)kinds[i];expected.selected_slots[i]=(uint8_t)i;put(a->ram,0x1036+4*i,kinds[i]);put(a->ram,0x1038+4*i,kinds[i]?1024:0);a->ram[0x104a+i]=(uint8_t)i;}
 a->ram[0x1050]=8;a->ram[0x1051]=255;put(a->ram,0x1058,0);put(a->ram,0x105a,0);
 for(unsigned step=0;step<6;step++){
  unsigned prev=step==5;for(unsigned i=0;i<(prev?4u:1u);i++)assert(zt_item_cycle_r24(&expected,rom,2097152,NULL)==0);
  assert(zt_mp_weapon_step(w->ram,&w->life,a,0,1,roster,0,(uint8_t)(32+(prev?128:0)),0,rom,2097152,&e)==1);
  assert(!memcmp(a->ram+0x104a,expected.selected_slots,5)&&e.kind==expected.slots[expected.selected_slots[0]].kind&&e.sound_count&&e.sounds[0]==0x6b);
  for(unsigned i=0;i<10;i++)assert(zt_mp_weapon_step(w->ram,&w->life,a,0,1,roster,0,0,0,rom,2097152,&e)==1);
  assert(a->ram[0x1050]==expected.active_attribute&&a->ram[0x1051]==255);
 }
 puts("PASS native legacy inventory rotation including passive items, fists and Previous");
zt_mp_mode_stop(m);free(rom);printf("PASS %u committed native multiplayer ticks\n",total);return 0;
}
