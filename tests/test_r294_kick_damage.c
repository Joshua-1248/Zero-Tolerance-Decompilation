#include "native_game_r158.h"
#include "native_window3d_r176.h"
#include "native_quick_kick_r291.h"
#include "retail_rom_check.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static ZTR158Game g;
static uint8_t rom[2097152];
static unsigned word(unsigned at){return (unsigned)g.ram[at]*256+g.ram[at+1];}
static void wword(unsigned at,unsigned val){g.ram[at]=val>>8;g.ram[at+1]=val;}
static unsigned selector;
static void step(unsigned b){unsigned sp=g.cpu.a[7]&65535u;for(unsigned p=sp;p<65532u&&p<sp+160u;p+=2)if(RD32(&g.cpu,0xff0000u+p)==0xe10){g.ram[0x28fc]=(uint8_t)selector;break;}assert(zt_r158_game_vblank(&g,(uint8_t)b,0)==ZT_R158_AT_VBLANK&&!g.cpu.fault);}

static int roster(void){if(g.irq_pc>=0xc63f4&&g.irq_pc<0xc650c)return 1;unsigned sp=g.cpu.a[7]&65535;for(unsigned a=sp;a<65532&&a<sp+160;a+=2){unsigned v=(uint32_t)g.ram[a]<<24|(uint32_t)g.ram[a+1]<<16|(uint32_t)g.ram[a+2]<<8|g.ram[a+3];if(v>=0xc63f4&&v<0xc650c)return 1;}return 0;}
static void boot(void){assert(!zt_r164_game_init_boot(&g,rom,sizeof rom));g.skip_intro_parts=1;assert(zt_r158_game_start(&g)==ZT_R158_AT_VBLANK);for(int i=0;i<1800&&zt_r165_game_intro_stage(&g)!=5;i++)step(0);assert(zt_r165_game_intro_stage(&g)==5);for(int i=0;i<2600&&!roster();i++){if(zt_r164_in_gameplay(&g))break;step(i%68<8?128:0);}assert(roster());for(int i=0;i<30;i++)step(0);for(int i=0;i<2600&&!zt_r164_in_gameplay(&g);i++)step(i%68<8?128:0);assert(zt_r164_in_gameplay(&g));for(int i=0;i<90;i++)step(0);assert(!zt_r165_game_set_options(&g,0,0,1,0,0));}

/* These two entry points are made visible only in a diagnostic copy of the
 * exact production CPU object. No diagnostic code is in the game binary. */
extern void f_012000(ZTCpu *);
extern void f_011C2C(ZTCpu *);
static uint8_t ram[2][65536];
static unsigned spawn(void){
 unsigned grid=RD32(&g.cpu,0xff1024)&65535u;
 for(unsigned y=2;y<30;y++)for(unsigned x=2;x<30;x++){
  unsigned prop=g.ram[0x7bc6+g.ram[grid+y*32+x]];
  if(!((prop>=0x29&&prop<=0x2b)||(prop>=0x65&&prop<=0x6b)))continue;
  if(g.ram[0x7bc6+g.ram[grid+(y+1)*32+x]])continue;
  wword(0x0dec,x*256+128);wword(0x0dee,(y+1)*256+128);
  for(unsigned i=0;i<60;i++)step(0);
  for(unsigned a=RD32(&g.cpu,0xff24ea);a;a=RD32(&g.cpu,a))if((RD16(&g.cpu,a+4)&0x54)==0x54&&RD8(&g.cpu,a+50)==word(0x1028))return a;
  assert(!"no enemy spawned from selected marker");
 }
 return 0;
}
static unsigned run(unsigned a,int dx,int dy,unsigned other_floor,unsigned health,unsigned character,int height){
 unsigned base=a&65535u;uint32_t cb=RD32(&g.cpu,a+10);
 ZTCpu c[2];
 for(unsigned k=0;k<2;k++){
  c[k]=g.cpu;c[k].ram=ram[k];memcpy(ram[k],g.ram,sizeof ram[k]);
  c[k].irq=NULL;c[k].raster_hook=NULL;c[k].footprint=NULL;c[k].step_limit=c[k].steps+1000000;
  /* Identical target, original callback, isolated list and pose. */
  WR32(&c[k],0xff24ea,a);WR16(&c[k],0xff24e8,1);WR32(&c[k],a,0);
  WR16(&c[k],0xff0dec,4096);WR16(&c[k],0xff0dee,4096);WR16(&c[k],0xff0e00,0);WR16(&c[k],0xff0e02,0xff00);
  WR16(&c[k],a+32,4096+dx);WR16(&c[k],a+34,4096+dy);WR8(&c[k],a+50,word(0x1028)+other_floor);WR16(&c[k],a+54,health);
  WR16(&c[k],0xff0de2,0);WR16(&c[k],0xff0e1a,(uint16_t)height);WR16(&c[k],0xff1030,character); /* controlled player state */
  WR16(&c[k],0xff1058,0);WR16(&c[k],0xff105a,k?0:3);WR16(&c[k],0xff105c,k?0:1);
  WR8(&c[k],0xff1050,k?8:0);WR8(&c[k],0xff1051,255);
  WR16(&c[k],0xff002e,0);WR16(&c[k],0xff0032,0); /* no ordinary attack */
  WR32(&c[k],0xff003e,0xff7000);WR16(&c[k],0xff0042,0); /* scratch SAT output */
  c[k].d[3]=3;PUSH32(&c[k],0x11c2c);
 }
 unsigned before=RD16(&c[0],a+54);uint8_t inventory[25];memcpy(inventory,ram[1]+0x1036,25);
 g.modern_motion.enabled=0;f_012000(&c[0]);
 g.modern_motion.enabled=1;g.modern_kick_phase=1;g.head_valid=1;g.head_seen_vblank=g.vblanks;f_011C2C(&c[1]);
 if(c[0].fault||c[1].fault){fprintf(stderr,"fault native=%d pc=%x info=%x quick=%d pc=%x info=%x\n",c[0].fault,c[0].fault_pc,c[0].fault_info,c[1].fault,c[1].fault_pc,c[1].fault_info);abort();}
 assert(g.modern_kick_phase==2);assert(ram[1][0x1050]==8&&ram[1][0x1051]==255);assert(!memcmp(inventory,ram[1]+0x1036,25));
 if(memcmp(ram[0]+base,ram[1]+base,76)){for(unsigned i=0;i<76;i++)if(ram[0][base+i]!=ram[1][base+i])fprintf(stderr,"offset %u native %02x quick %02x\n",i,ram[0][base+i],ram[1][base+i]);abort();}
 int after=(int16_t)RD16(&c[0],a+54);printf("slot=%02x callback=%06x char=%u height=%d dx=%d dy=%d other_floor=%u health=%d -> %d identical actor bytes=76\n",selector,cb,character,height,dx,dy,other_floor,(int16_t)before,after);
 return (unsigned)((int16_t)before-after);
}
int main(int argc,char **argv){setvbuf(stdout,NULL,_IONBF,0);assert(argc==3);selector=strtoul(argv[2],NULL,16);FILE *f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom);fclose(f);assert(zt_test_is_exact_retail_rom(rom,sizeof rom));boot();assert(g.ram[0x28fc]==selector);unsigned a=spawn();assert(a);printf("spawned enemy %x callback=%x\n",a,RD32(&g.cpu,a+10));
 for(unsigned ch=0;ch<5;ch++){
  unsigned damage=ch==3?824:ch==4?524:256;
  assert(run(a,0,-64,0,1000,ch,0)==damage);
  assert(run(a,0,-100,0,1000,ch,0)==damage);
  assert(run(a,0,-128,0,1000,ch,0)==(ch==3?damage:0));
  assert(run(a,0,-64,0,74,ch,0)==damage);
  assert(!run(a,0,64,0,1000,ch,0));
  assert(!run(a,128,-64,0,1000,ch,0));
  assert(run(a,0,-103,0,1000,ch,0)==(ch==3?damage:0));
  assert(!run(a,0,-1024,0,1000,ch,0));
  assert(!run(a,0,-64,1,1000,ch,0));
  /* Original height gates select a different actor flag mask. Compare
   * actual callback results rather than assume all heights can hit. */
  run(a,0,-64,0,1000,ch,16);run(a,0,-64,0,1000,ch,-16);
 }
 g.modern_motion.enabled=0;g.modern_kick_phase=0;zt_r158_game_stop(&g);puts("PASS controlled actual enemy damage, actor state, hit/miss and weapon preservation");return 0;}
