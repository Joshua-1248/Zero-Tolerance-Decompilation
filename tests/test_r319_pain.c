#define _POSIX_C_SOURCE 200809L
#include "native_game_r158.h"
#include "native_preferences_r319.h"
#include "retail_rom_check.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <limits.h>
extern void f_00E662(ZTCpu*), f_00D740(ZTCpu*), f_00D760(ZTCpu*), f_012BAC(ZTCpu*), f_012E7C(ZTCpu*);
static ZTR158Game g;
static uint8_t rom[2097152], footprint[65536];
static uint32_t io_read(ZTCpu*c,uint32_t a,unsigned n){(void)c;(void)a;(void)n;return 0;}
static void io_write(ZTCpu*c,uint32_t a,uint32_t v,unsigned n){(void)c;(void)a;(void)v;(void)n;}
static void reset(int mute){
 memset(&g,0,sizeof g);memset(footprint,0,sizeof footprint);
 ZTCpu*c=&g.cpu;c->ram=g.ram;c->rom=rom;c->rom_len=sizeof rom;c->user=&g;
 c->a[6]=0xff8000;c->a[7]=0xfff000;c->a[0]=0xff4000;c->a[3]=0xff119c;c->step_limit=1000000;
 c->irq_at=INT64_MAX;c->raster_at=INT64_MAX;c->io_read=io_read;c->io_write=io_write;c->footprint=footprint;
 g.r315_real_campaign=1;g.r319_mute_player_pain=mute;
 WR16(c,0xff0de4,100);WR16(c,0xff0de6,100);WR16(c,0xff1064,0xffff);WR16(c,0xff1066,0xffff);
 WR16(c,0xff0dec,128);WR16(c,0xff0dee,128);
 /* No sound hardware commands in this detached test: original dispatcher
  * still reads its enable word FF0014 for ID 27 (class 2). */
 c->d[0]=27;PUSH32(c,0xdead);
}
static void finished(int dispatched){
 ZTCpu*c=&g.cpu;
 if(c->fault)fprintf(stderr,"fault %x info %x last %x\n",c->fault_pc,c->fault_info,c->last_pc);
 assert(!c->fault&&c->a[7]==0xfff000&&!g.r319_pain_scope);
 assert(!!(footprint[0x14]&1u)==dispatched);
}
int main(int argc,char**argv){
 assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom&&fgetc(f)==EOF);fclose(f);assert(zt_test_is_exact_retail_rom(rom,sizeof rom));
 const unsigned sites[]={0x1602c,0x196ba,0x1a5e0,0x1aa10};
 for(unsigned i=0;i<4;i++)for(int mute=0;mute<2;mute++)for(int local=0;local<2;local++){
  reset(mute);g.cpu.a[3]=local?0xff119c:0xff5000;
  zt_r319_sound_site(&g.cpu,f_00D740,sites[i]);finished(!(mute&&local));
 }
 for(int mute=0;mute<2;mute++){
  reset(mute);f_012BAC(&g.cpu);finished(1); /* real melee attack start */
  reset(mute);f_00D760(&g.cpu);finished(1); /* shared unclassified ID */
 }
 uint16_t health[2];
 for(int mute=0;mute<2;mute++){
  reset(mute);f_00E662(&g.cpu);finished(!mute);health[mute]=(uint16_t)RD16(&g.cpu,0xff0de4);
 }
 assert(health[0]<100&&health[0]==health[1]);
 /* Retain audio for unrelated source and non-campaign scopes. */
 reset(1);g.r315_real_campaign=0;zt_r319_sound_site(&g.cpu,f_00D760,0xe690);finished(1);
 reset(1);g.cpu.d[0]=28;zt_r319_sound_site(&g.cpu,f_00D760,0xe690);finished(1);
 reset(1);zt_r319_sound_site(&g.cpu,f_00D740,0x19d80);finished(1);
 reset(1);zt_r319_sound_site(&g.cpu,f_00D740,0x1b3d0);finished(1);
 char path[]="/tmp/zt319-prefs-XXXXXX";int fd=mkstemp(path);assert(fd>=0);close(fd);assert(!unlink(path));
 assert(zt_r319_preferences_load(path)==1);assert(!zt_r319_preferences_save(path,0));assert(!zt_r319_preferences_load(path));assert(!zt_r319_preferences_save(path,1));assert(zt_r319_preferences_load(path)==1);assert(!unlink(path));
 printf("PASS 16 scoped contact cases, 2 real melee starts, fire damage health %u/%u, other sounds and config persistence\n",health[0],health[1]);
}
