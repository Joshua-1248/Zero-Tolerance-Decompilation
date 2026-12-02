#include "native_game_r158.h"
#include "retail_rom_check.h"
#include "zt_native_transaction.h"
#include "zt_inventory_live_r304.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static ZTR158Game g;static uint8_t rom[2097152],ram[65536];
static unsigned word(const uint8_t *p,unsigned o){return (unsigned)p[o]*256u+p[o+1];}
static void step(unsigned b){assert(zt_r158_game_vblank(&g,(uint8_t)b,0)==ZT_R158_AT_VBLANK&&!g.cpu.fault);}
static int roster(void){if(g.irq_pc>=0xc63f4&&g.irq_pc<0xc650c)return 1;unsigned sp=g.cpu.a[7]&65535;for(unsigned a=sp;a<65532&&a<sp+160;a+=2){unsigned v=(uint32_t)g.ram[a]<<24|(uint32_t)g.ram[a+1]<<16|(uint32_t)g.ram[a+2]<<8|g.ram[a+3];if(v>=0xc63f4&&v<0xc650c)return 1;}return 0;}
static void boot(unsigned ch){assert(!zt_r164_game_init_boot(&g,rom,sizeof rom));g.skip_intro_parts=1;assert(zt_r158_game_start(&g)==ZT_R158_AT_VBLANK);for(int i=0;i<1800&&zt_r165_game_intro_stage(&g)!=5;i++)step(0);assert(zt_r165_game_intro_stage(&g)==5);for(int i=0;i<2600&&!roster();i++){if(zt_r164_in_gameplay(&g))break;step(i%68<8?128:0);}assert(roster());for(int i=0;i<30;i++)step(0);for(unsigned j=0;j<ch;j++){for(int i=0;i<8;i++)step(1);for(int i=0;i<45;i++)step(0);}assert(RD16(&g.cpu,0xff1030)==ch);for(int i=0;i<2600&&!zt_r164_in_gameplay(&g);i++)step(i%68<8?128:0);assert(zt_r164_in_gameplay(&g));for(int i=0;i<90;i++)step(0);}
extern void f_010A7A(ZTCpu *),f_0108D6(ZTCpu *),f_011C02(ZTCpu *),f_01125E(ZTCpu *),f_011084(ZTCpu *);
extern void f_010BD8(ZTCpu *),f_010CC6(ZTCpu *),f_010DC0(ZTCpu *),f_010EAC(ZTCpu *),f_010F98(ZTCpu *);
static unsigned done,uploads,cycles,sat_cases,pickups,debits;
static unsigned lng(const uint8_t*p,unsigned o){return (uint32_t)word(p,o)<<16|word(p,o+2);}
static void wait_fifo(ZTCpu*c){for(unsigned i=0;i<16384;i++){
 if(RD16(c,0xc00004)&0x200u)return;
 c->cycles+=8;if(c->raster_hook&&c->cycles>=c->raster_at)c->raster_hook(c);zt_cpu_poll_irq(c);assert(!c->fault);
 }assert(!"VDP FIFO not drained");}
static void verify_tiles(ZTR158Game *game){
 for(unsigned p=0;p<5;p++){
  unsigned k=word(game->ram,0x1036+4*p);const uint8_t*tile=game->vdp.vram+0x9600+512*p;
  if(!k){for(unsigned i=0;i<512;i++)assert(!tile[i]);}
  else{unsigned off=lng(rom,0x10ac8+4*(k-1));assert(off<=sizeof rom-512);if(memcmp(tile,rom+off,104)||memcmp(tile+128,rom+off+128,384)){fprintf(stderr,"slot %u kind %u VRAM mismatch at tick %llu\n",p,k,(unsigned long long)game->ticks);assert(0);}}
 }
}
static void refresh_attr(ZTCpu*c){uint32_t d[8],a[8];memcpy(d,c->d,sizeof d);memcpy(a,c->a,sizeof a);unsigned x=c->x,n=c->n,z=c->z,v=c->v,cf=c->cf;uint32_t pc=c->last_pc;
 PUSH32(c,pc);f_011C02(c);assert(!c->fault&&c->a[7]==a[7]);memcpy(c->d,d,sizeof d);memcpy(c->a,a,sizeof a);c->x=x;c->n=n;c->z=z;c->v=v;c->cf=cf;c->last_pc=pc;}
static void verify_sat(ZTR158Game *game){
 /* Exact original SAT generator on a detached copy: the actual live VDP
  * test below exercises uploads, not final on-screen marker relocation. */
 memcpy(ram,game->ram,sizeof ram);ZTCpu c=game->cpu;c.ram=ram;c.irq=NULL;c.raster_hook=NULL;c.footprint=NULL;c.ram_write16_filter=NULL;c.step_limit=c.steps+100000;c.a[6]=0xff8000;c.a[7]=0xfff000;c.a[2]=0xffe000;ram[0x42]=0;ram[0x43]=1;
 PUSH32(&c,0xdead);f_0108D6(&c);assert(!c.fault&&c.a[7]==0xfff000&&c.a[2]>=0xffe000&&c.a[2]<=0xffe028);unsigned count=(c.a[2]-0xffe000)/8;
 assert(!zt_r304_hud_order(ram+0xe000,count));const unsigned pos[]={168,216,272,328,376};
 for(unsigned i=0;i<count;i++){unsigned tile=word(ram,0xe000+i*8+4);assert(word(ram,0xe000+i*8+6)==pos[(tile-0xe4b0)/16]);}
 sat_cases++;
}
static void redraw(ZTR158Game *game,unsigned mask){
 assert(game->vdp.reg[15]==2);assert(!zt_r304_hud_redraw(&game->cpu,mask,f_010A7A));wait_fifo(&game->cpu);verify_tiles(game);for(unsigned p=0;p<5;p++)uploads+=(mask>>p)&1u;
}
static void hook(ZTR158Game *game){
 if(done)return;
 /* Work on the actual game thread. Stop ordinary main-loop execution until
  * original five-slot RAM and graphics are restored. Test-only item fill. */
 uint8_t saved[0x1068-0x1036];memcpy(saved,game->ram+0x1036,sizeof saved);
 struct zt_native_bank b;assert(!zt_native_import(&b,game->ram,sizeof game->ram,rom,sizeof rom));assert(!zt_native_publish(&b,game->ram,sizeof game->ram,rom,sizeof rom));redraw(game,31);
 for(unsigned pass=0;pass<2;pass++){
  if(pass){for(unsigned k=1;k<=14;k++){
    ZTCpu *c=&game->cpu;uint32_t d[8],a[8];memcpy(d,c->d,sizeof d);memcpy(a,c->a,sizeof a);unsigned x=c->x,nn=c->n,z=c->z,v=c->v,cf=c->cf;uint32_t pc=c->last_pc;uint16_t in=word(game->ram,0x1034);WR16(c,0xff1034,0);c->d[0]=k;PUSH32(c,pc);assert(!zt_r304_live_item(&b,c,k,1,f_011084,f_010A7A));assert(c->a[7]==a[7]);WR16(c,0xff1034,in);memcpy(c->d,d,sizeof d);memcpy(c->a,a,sizeof a);c->x=x;c->n=nn;c->z=z;c->v=v;c->cf=cf;c->last_pc=pc;wait_fifo(c);verify_tiles(game);pickups++;
   }
   for(unsigned k=1;k<=14;k++){unsigned i=0;while(i<15&&b.bank.items[i].kind!=k)i++;assert(i<14);}assert(!b.bank.items[14].kind);
  }
  for(unsigned n=0;n<30;n++){
   struct zt_scroll_view old=b.view.view;ZTCpu*c=&game->cpu;uint32_t d[8],a[8];memcpy(d,c->d,sizeof d);memcpy(a,c->a,sizeof a);unsigned x=c->x,nn=c->n,z=c->z,v=c->v,cf=c->cf;uint32_t pc=c->last_pc;
   PUSH32(c,pc);assert(!zt_r304_live_cycle(&b,c,n<15?1:-1,f_01125E,f_010A7A));assert(c->a[7]==a[7]);memcpy(c->d,d,sizeof d);memcpy(c->a,a,sizeof a);c->x=x;c->n=nn;c->z=z;c->v=v;c->cf=cf;c->last_pc=pc;refresh_attr(c);assert(game->ram[0x1051]==rom[0x11c1c+b.bank.items[b.bank.cursor.selected].kind]);
   wait_fifo(c);verify_tiles(game);for(unsigned p=0;p<5;p++)uploads+=(zt_r304_hud_dirty(&old,&b.view.view)>>p)&1u;verify_sat(game);cycles++;
  }
 }
 const unsigned kinds[]={9,6,1,3,5};void (*fn[])(ZTCpu*)={f_010BD8,f_010CC6,f_010DC0,f_010EAC,f_010F98};
 for(unsigned i=0;i<5;i++){
  unsigned id=0;while(id<15&&b.bank.items[id].kind!=kinds[i])id++;assert(id<14);b.bank.items[id].amount=512;assert(!zt_native_publish(&b,game->ram,sizeof game->ram,rom,sizeof rom));redraw(game,31);
  for(unsigned j=0;j<15&&word(game->ram,0x105eu+2*i)!=5;j++){assert(!zt_native_cycle(&b,1,game->ram,sizeof game->ram,rom,sizeof rom));}assert(word(game->ram,0x105eu+2*i)==5);redraw(game,31);
  for(unsigned j=0;j<2;j++){ZTCpu*c=&game->cpu;uint32_t d[8],a[8];memcpy(d,c->d,sizeof d);memcpy(a,c->a,sizeof a);unsigned x=c->x,nn=c->n,z=c->z,v=c->v,cf=c->cf;uint32_t pc=c->last_pc;PUSH32(c,pc);assert(!zt_r304_live_item(&b,c,kinds[i],0,fn[i],f_010A7A));assert(c->a[7]==a[7]);memcpy(c->d,d,sizeof d);memcpy(c->a,a,sizeof a);c->x=x;c->n=nn;c->z=z;c->v=v;c->cf=cf;c->last_pc=pc;assert(b.bank.items[id].amount==(j?0:256));assert(word(game->ram,0x105eu+2*i)==(j?65535:5));wait_fifo(c);verify_tiles(game);debits++;}
 }
 memcpy(game->ram+0x1036,saved,sizeof saved);redraw(game,31);assert(!memcmp(game->ram+0x1036,saved,sizeof saved));done=1;
}
static void verify_highlight(const ZTR158Game *game){
 static ZTNativeMenuVDP copy;static uint32_t orig[320*224],out[320*224];
 assert(!zt_native_menu_vdp_frame(&game->vdp,orig,320,320,224));
 const unsigned pos[]={40,88,144,200,248};unsigned base=(game->vdp.reg[4]&7u)<<13;
 for(unsigned selected=0;selected<5;selected++){
  copy=game->vdp;assert(!zt_r304_hud_highlight(&copy,selected));assert(!zt_native_menu_vdp_frame(&copy,out,320,320,224));unsigned changed=0;
  for(unsigned y=0;y<224;y++)for(unsigned x=0;x<320;x++)if(orig[y*320+x]!=out[y*320+x]){assert(y<40&&((x>=144&&x<176)||(x>=pos[selected]&&x<pos[selected]+32)));changed++;}
  assert((selected==2)==(changed==0));assert(!zt_r304_hud_highlight(&copy,2));assert(!memcmp(&copy,&game->vdp,sizeof copy));
 }
 copy=game->vdp;copy.vram[base+10]^=1;ZTNativeMenuVDP before=copy;assert(zt_r304_hud_highlight(&copy,1)==-1&&!memcmp(&copy,&before,sizeof copy));
}
int main(int argc,char **argv){setvbuf(stdout,NULL,_IONBF,0);assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom&&fgetc(f)==EOF);fclose(f);assert(zt_test_is_exact_retail_rom(rom,sizeof rom));
 for(unsigned ch=0;ch<5;ch++){boot(ch);verify_highlight(&g);done=uploads=cycles=sat_cases=pickups=debits=0;uint64_t old=g.ticks;g.tick_hook=hook;for(unsigned j=0;j<1800&&!done;j++)step(0);assert(done&&cycles==60&&sat_cases==60&&pickups==14&&debits==10);g.tick_hook=NULL;for(unsigned j=0;j<90;j++)step(0);assert(g.ticks>old);printf("PASS character %u: %u real VDP scrolling redraw checks, %u counted slot uploads (excluding transaction redraws), %u original SAT generation/order checks; 14 live native pickup calls, 10 hidden passive debits, five grid positions checked; original gameplay resumed\n",ch,cycles,uploads,sat_cases);zt_r158_game_stop(&g);}
}
