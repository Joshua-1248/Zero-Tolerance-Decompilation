#define main old_shared
#include "test_r420_shared_tick.c"
#undef main
#include "retail_rom_check.h"
extern void module_dispatch(ZTCpu *,uint32_t,uint32_t);
static unsigned heard;
static void hook(ZTCpu*c){if(c->last_pc==0xd760)heard=c->d[0]&65535u;}
static uint32_t rd(ZTCpu*c,uint32_t a,unsigned n){(void)c;(void)a;(void)n;return 0;}
static void wr(ZTCpu*c,uint32_t a,uint32_t v,unsigned n){(void)c;(void)a;(void)v;(void)n;}
int main(int argc,char**argv){assert(argc==2);uint8_t*rom=malloc(2097152);FILE*f=fopen(argv[1],"rb");assert(rom&&f&&fread(rom,1,2097152,f)==2097152);fclose(f);assert(zt_test_is_exact_retail_rom(rom,2097152));unsigned cases=0,injury=0,suits=0,retail=0,live=0,cheats=0,lethal=0;
for(unsigned env=0;env<3;env++)for(unsigned expanded=0;expanded<2;expanded++){
 ZtMpSetup s;zt_mp_defaults(&s);s.enabled=1;s.humans=2;s.bots=0;s.level=env*16;s.character[0]=s.character[1]=0;ZtMpMode*m=zt_mp_mode_start(rom,2097152,&s,expanded,0,100,1);assert(m);ZtMpCombatWorld*w=m->session.worlds[s.level].context;ZtMpCombatMember*a=m->session.actors[0],*b=m->session.actors[1];unsigned fl=0,cell=0,count=0;
 for(unsigned j=0;j<16;j++)for(unsigned c=0;c<1024;c++)if(w->ram[0x7bc6+w->ram[GRID+1024*j+c]]==24){if(!count){fl=j;cell=c;}count++;}
 retail+=count;printf("region=%u expanded=%u retail property24=%u\n",env,expanded,count);
 if(!count){fl=0;cell=12*32+12;w->ram[GRID+cell]=100;w->ram[0x7bc6+100]=24;}
 unsigned addr=GRID+1024*fl+cell;uint8_t*start=malloc(65536),*ref=malloc(65536);assert(start&&ref);memcpy(start,a->ram,65536);struct zt_native_bank initial;if(a->bank)initial=*a->bank;
 for(unsigned suit=0;suit<2;suit++)for(unsigned off=0;off<3;off++){
  memcpy(a->ram,start,65536);if(a->bank)*a->bank=initial;
  position(a,rom,fl,cell);put(a->ram,0xdec,(cell%32)*256+32+48*off);lng(a->ram,0xe16,0);put(a->ram,0xde4,100);put(a->ram,0xde6,100);
  if(suit){assert(zt_mp_cheat_grant(a,0,5,rom,2097152));}else assert(word(a->ram,0x1066)&0x8000u);
  memcpy(ref,a->ram,65536);ref[addr]=w->ram[addr];ref[0x7bc6+ref[addr]]=24;put(ref,0x2912,0);struct zt_native_bank bank;struct zt_native_tx tx={0};if(a->bank){bank=*a->bank;assert(!zt_native_sync(&bank,ref,65536));if(suit)assert(!zt_native_begin(&bank,&tx,ref,65536,5,0));}
  ZTCpu c={0};c.ram=ref;c.rom=rom;c.rom_len=2097152;c.a[6]=0xff8000;c.a[7]=0xfff000;c.a[0]=0xff0000+addr;c.irq_at=INT64_MAX;c.step_limit=500000;c.io_read=rd;c.io_write=wr;c.raster_hook=hook;heard=0;module_dispatch(&c,0xe3f8,0);assert(!c.fault&&c.a[7]==0xfff004);if(a->bank){if(tx.open)assert(!zt_native_finish(&bank,&tx,ref,65536,rom,2097152,1));assert(!zt_native_sync(&bank,ref,65536));}
  unsigned address=0,sound=0;assert(zt_mp_ground_contact(w->ram,a,0,rom,2097152,&address,&sound)==0);assert(sound==heard);static const unsigned fields[]={0xde4,0xde6,0xdf0,0xdf2,0xe1c,0xe20,0xe24,0x1072,0x1066,0x2728};for(unsigned j=0;j<sizeof fields/sizeof *fields;j++)if(word(a->ram,fields[j])!=word(ref,fields[j])){fprintf(stderr,"mismatch env=%u expanded=%u suit=%u off=%u field=%x actual=%x expected=%x\n",env,expanded,suit,off,fields[j],word(a->ram,fields[j]),word(ref,fields[j]));return 2;}
  assert(!memcmp(a->ram+0x1036,ref+0x1036,20));if(a->bank){for(unsigned j=0;j<15;j++){if(a->bank->bank.items[j].kind!=bank.bank.items[j].kind||a->bank->bank.items[j].amount!=bank.bank.items[j].amount){fprintf(stderr,"bank mismatch suit=%u off=%u index=%u %u:%u vs %u:%u\n",suit,off,j,a->bank->bank.items[j].kind,a->bank->bank.items[j].amount,bank.bank.items[j].kind,bank.bank.items[j].amount);return 3;}}assert(a->bank->active_mask==bank.active_mask);}injury+=word(a->ram,0xde4)<100;suits+=suit;unsigned hp=word(a->ram,0xde4);assert(!zt_mp_ground_contact(w->ram,a,0,rom,2097152,&address,&sound)&&!sound&&word(a->ram,0xde4)==hp);cases++;
 }
 memcpy(a->ram,start,65536);if(a->bank)*a->bank=initial;position(a,rom,fl,cell);lng(a->ram,0xe16,0);put(a->ram,0xde4,100);unsigned other=word(b->ram,0xde4);ZtMpCommand cmd[36]={0};assert(zt_mp_mode_tick(m,cmd)==1);assert(word(a->ram,0xde4)<100&&word(b->ram,0xde4)==other&&(w->result.injured&1)&&!(w->result.tile_changed&1));const uint32_t*p;unsigned x,y;assert(zt_mp_mode_frame(m,&p,&x,&y));live++;
 for(unsigned flag=0;flag<3;flag++){
  memcpy(a->ram,start,65536);if(a->bank)*a->bank=initial;position(a,rom,fl,cell);lng(a->ram,0xe16,0);put(a->ram,0xde4,100);put(a->ram,0xde6,100);
  unsigned cf=flag==0?ZT_MP_CHEAT_INVINCIBLE:flag==1?ZT_MP_CHEAT_HEALTH:0;
  if(cf)assert(zt_mp_mode_cheat_toggle(m,0,cf));
  if(flag==2)cmd[0].flags=ZT_MP_CMD_NO_KNOCKBACK;
  assert(zt_mp_mode_tick(m,cmd)==1);assert(a->alive&&word(a->ram,0xde4)==(flag<2?100:word(a->ram,0xde4)));
  if(flag==2){assert(word(a->ram,0xde4)<100&&!word(a->ram,0xdf0)&&!word(a->ram,0xdf2));}else assert(!(w->result.injured&1));
  if(cf)assert(zt_mp_mode_cheat_toggle(m,0,cf));
  cmd[0].flags=0;cheats++;
 }
 memcpy(a->ram,start,65536);if(a->bank)*a->bank=initial;position(a,rom,fl,cell);lng(a->ram,0xe16,0);put(a->ram,0xde4,1);put(a->ram,0xde6,1);
 assert(zt_mp_mode_tick(m,cmd)==1);assert(!a->alive&&b->alive&&(w->result.defeated&1)&&m->successors[0].sequence&&!m->ending);lethal++;
 free(start);free(ref);zt_mp_mode_stop(m);
}
printf("PASS %u native contact comparisons, %u injuries, %u suit cases, %u retail tiles (two inventory modes), %u live frames\n",cases,injury,suits,retail,live);printf("PASS %u cheat cases, %u lethal contacts initiating native successor\n",cheats,lethal);free(rom);return 0;}
