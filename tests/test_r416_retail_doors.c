#include "../src/multiplayer/zt_mp_mode.c"
#include "../src/original_c/tile_events_r13.h"
#include <assert.h>
static void place(ZtMpCombatMember*m,const uint8_t*rom,unsigned f,unsigned cell,unsigned heading){
 uint8_t*r=m->ram;unsigned grid=GRID+1024*f;
 put(r,0x1028,f);put(r,0xdec,256*(cell%32)+128);put(r,0xdee,256*(cell/32)+128);put(r,0xe04,heading);put(r,0xe00,word(rom,0x8124+4*heading));put(r,0xe02,word(rom,0x8126+4*heading));lng(r,0x1024,0xff0000u+grid);lng(r,0xe12,0xff0000u+grid+cell);lng(r,0xe16,0xff0000u+grid+cell);
 static const unsigned reset[]={0xdf0,0xdf2,0xe1a,0xe1c,0xe20,0xe24,0xe7e,0xe80,0xe82,0xe84,0xe86,0xe88,0x116e,0x1170};for(unsigned i=0;i<sizeof reset/sizeof *reset;i++)put(r,reset[i],0);r[0x2e]=r[0x32]=0;
}
int main(int argc,char**argv){assert(argc==2);uint8_t*rom=malloc(2097152);FILE*f=fopen(argv[1],"rb");assert(rom&&f&&fread(rom,1,2097152,f)==2097152);fclose(f);
 for(unsigned env=0;env<3;env++){
  ZtMpSetup setup;zt_mp_defaults(&setup);setup.enabled=1;setup.humans=2;setup.bots=0;setup.level=16*env;setup.character[0]=setup.character[1]=0;
  ZtMpMode*m=zt_mp_mode_start(rom,2097152,&setup,0,0,100,1);assert(m);ZtMpCombatWorld*w=m->session.worlds[setup.level].context;ZtMpCombatMember*a=m->session.actors[0],*b=m->session.actors[1];
  assert(zt_mp_mode_cheat_toggle(m,0,ZT_MP_CHEAT_INVINCIBLE)&&zt_mp_mode_cheat_toggle(m,1,ZT_MP_CHEAT_INVINCIBLE));
  unsigned floor=0,door=1024,start=1024,heading=0;static const int offsets[]={32,-1,-32,1};
  for(unsigned j=33;j<991&&door==1024;j++){if(j%32==0||j%32==31)continue;unsigned prop=w->ram[0x7bc6+w->ram[GRID+j]];if(prop!=6&&prop!=7)continue;
   for(unsigned d=0;d<4;d++){unsigned k=(unsigned)((int)j+offsets[d]);if(!w->ram[0x7bc6+w->ram[GRID+k]]){door=j;start=k;heading=128*d;break;}}
  }
  assert(door<1024&&start<1024);unsigned raw=w->ram[GRID+door];place(a,rom,floor,start,heading);place(b,rom,floor,start,heading);ZtMpCommand cmd[36]={0};cmd[0].pad=1;
  unsigned t;for(t=0;t<60&&w->ram[GRID+door]==raw;t++)assert(zt_mp_mode_tick(m,cmd)==1);assert(w->ram[GRID+door]!=raw);unsigned open_ticks=t;cmd[0].pad=0;
  place(a,rom,floor,start,heading);place(b,rom,floor,door,heading);for(t=0;t<8;t++)assert(zt_mp_mode_tick(m,cmd)==1);assert(w->ram[GRID+door]!=raw);
  place(b,rom,floor,start,heading);unsigned closed=0;for(t=0;t<8&&!closed;t++){assert(zt_mp_mode_tick(m,cmd)==1);closed=w->ram[GRID+door]==raw;}assert(closed);printf("PASS env=%u floor=%u door=(%u,%u) entered in %u ticks, held by P2, restored in %u ticks\n",env,floor,door%32,door/32,open_ticks,t);
  zt_mp_mode_stop(m);
 }free(rom);return 0;}
