#include "../src/multiplayer/zt_mp_mode.c"
#include <assert.h>
int main(int argc,char **argv){assert(argc==2);uint8_t *rom=malloc(2097152);FILE*f=fopen(argv[1],"rb");assert(rom&&f&&fread(rom,1,2097152,f)==2097152);fclose(f);
 for(unsigned env=0;env<3;env++){for(unsigned dm=0;dm<2;dm++){
  ZtMpSetup z;zt_mp_defaults(&z);z.enabled=1;z.level=16*env;z.humans=2;z.bots=0;z.deathmatch=dm;z.character[0]=z.character[1]=0;
  ZtMpMode*m=zt_mp_mode_start(rom,2097152,&z,0,0,100,1);assert(m);ZtMpCombatWorld*w=m->session.worlds[z.level].context;unsigned cells[2];
  for(unsigned i=0;i<2;i++){ZtMpCombatMember*p=m->session.actors[i];unsigned x=word(p->ram,0xdec),y=word(p->ram,0xdee),floor=p->ram[0x1029];assert(x<8192&&y<8192&&floor==0);cells[i]=32*(y>>8)+(x>>8);unsigned prop=w->ram[0x7bc6+w->ram[GRID+cells[i]]];assert(rom[0xe23e + prop]==0&&!rom[0xa20a+prop]);if(env==2&&!dm&&!i)assert(cells[i]==920&&prop==119);assert(p->alive);assert(zt_mp_mode_cheat_toggle(m,i,ZT_MP_CHEAT_INVINCIBLE));}
  assert(cells[0]!=cells[1]);ZtMpCommand cmd[36]={0};for(unsigned t=0;t<12;t++)assert(zt_mp_mode_tick(m,cmd)==1);printf("PASS env=%u mode=%s initial cells=%u,%u 12 committed ticks\n",env,dm?"DM":"Co-op",cells[0],cells[1]);zt_mp_mode_stop(m);
 }}
 free(rom);return 0;}
