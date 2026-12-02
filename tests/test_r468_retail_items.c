/* Controlled starting contact on unmodified retail map tiles, live mode. */
#define main previous_shared_tick_test
#include "test_r420_shared_tick.c"
#undef main
static unsigned kind(unsigned p){return p>=0x19&&p<=0x24?p-0x18:p==0x82?13:p==0x36?14:0;}
static unsigned quantity(ZtMpCombatMember*m,unsigned k){if(m->bank){for(unsigned i=0;i<15;i++)if(m->bank->bank.items[i].kind==k)return m->bank->bank.items[i].amount;}else{for(unsigned i=0;i<5;i++)if(word(m->ram,0x1036+4*i)==k)return word(m->ram,0x1038+4*i);}return 0;}
static ZtMpMode* start(const uint8_t*rom,unsigned env,int expanded){ZtMpSetup s;zt_mp_defaults(&s);s.enabled=1;s.humans=2;s.bots=0;s.level=env*16;s.deathmatch=0;s.score_limit=s.time_limit=0;memset(s.character,0,sizeof s.character);return zt_mp_mode_start(rom,2097152,&s,expanded,0,100,1);}
int main(int argc,char**argv){assert(argc==2);uint8_t*rom=malloc(2097152);FILE*f=fopen(argv[1],"rb");assert(rom&&f&&fread(rom,1,2097152,f)==2097152);fclose(f);unsigned collected=0,refused=0,frames=0,mask=0;
for(unsigned env=0;env<3;env++){
 unsigned loc[15]={0};ZtMpMode*m=start(rom,env,0);assert(m);ZtMpCombatWorld*w=m->session.worlds[env*16].context;
 for(unsigned fl=0;fl<16;fl++){for(unsigned c=33;c<991;c++){unsigned k=kind(w->ram[0x7bc6+w->ram[GRID+1024*fl+c]]);if(k&&!loc[k])loc[k]=1024*fl+c;}}zt_mp_mode_stop(m);
 for(int expanded=0;expanded<2;expanded++)for(unsigned k=1;k<=14;k++)if(loc[k]){
  m=start(rom,env,expanded);assert(m);w=m->session.worlds[env*16].context;ZtMpCombatMember*a=m->session.actors[0],*b=m->session.actors[1];unsigned floor=loc[k]/1024,cell=loc[k]%1024;
  position(a,rom,floor,cell);lng(a->ram,0xe16,0xff0000+GRID+loc[k]-1);a->ram[0x15]=3;unsigned before=quantity(a,k),other=quantity(b,k);unsigned cap=word(rom,0x11240+2*k),amount=word(rom,0x11222+2*k);unsigned expected=before+amount>cap?cap:before+amount;
  unsigned oldtile=w->ram[GRID+loc[k]];ZtMpCommand cmd[36]={0};if(zt_mp_mode_tick(m,cmd)!=1){fprintf(stderr,"FAIL pickup tick env=%u expanded=%d kind=%u floor=%u cell=%u\n",env,expanded,k,floor,cell);return 2;}
  unsigned after=quantity(a,k);assert(quantity(b,k)==other);if(w->result.pickup_sound[0]){assert(w->result.pickup_sound[0]==105&&w->result.pickup_address[0]==0xff0000+GRID+loc[k]&&!w->ram[GRID+loc[k]]);if(after!=expected){fprintf(stderr,"FAIL amount env=%u expanded=%d kind=%u before=%u after=%u expected=%u\n",env,expanded,k,before,after,expected);return 3;}collected++;mask|=1u<<k;}else{assert(after==before&&w->ram[GRID+loc[k]]==oldtile);refused++;}
  for(unsigned t=0;t<2;t++){const uint32_t*p;unsigned x,y;assert(zt_mp_mode_tick(m,cmd)==1&&!w->result.pickup_sound[0]);assert(zt_mp_mode_frame(m,&p,&x,&y)&&p&&x==640&&y==224);frames++;}
  printf("PASS env=%u expanded=%d kind=%u floor=%u cell=%u amount %u -> %u\n",env,expanded,k,floor,cell,before,after);fflush(stdout);zt_mp_mode_stop(m);
 }
}
printf("PASS %u retail item pickups, %u refusals, %u follow-up frames, collected mask=%04x\n",collected,refused,frames,mask);assert(collected&&mask);free(rom);return 0;}
