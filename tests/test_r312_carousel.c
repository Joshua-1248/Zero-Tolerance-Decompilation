#include "native_game_r158.h"
#include "retail_rom_check.h"
#include "zt_native_transaction.h"
#include "zt_inventory_hooks_r308.h"
#include "native_present_r158.h"
#include "native_enhancements_r160.h"
extern const struct zt_r305_hooks *zt_r311_current(ZTCpu*);
#include <assert.h>
#include <stdio.h>
#include <string.h>
static ZTR158Game g;static uint8_t rom[2097152];
static void step(unsigned b){int st=zt_r158_game_vblank(&g,(uint8_t)b,0);if(st!=ZT_R158_AT_VBLANK||g.cpu.fault)fprintf(stderr,"FAULT state=%d pc=%x info=%x last=%x ticks=%llu\n",st,g.cpu.fault_pc,g.cpu.fault_info,g.cpu.last_pc,(unsigned long long)g.ticks);if(st==ZT_R158_FAULTED)zt_r321_game_fault_details(&g,stderr);assert(st==ZT_R158_AT_VBLANK&&!g.cpu.fault);}
static int roster(void){if(g.irq_pc>=0xc63f4&&g.irq_pc<0xc650c)return 1;unsigned sp=g.cpu.a[7]&65535;for(unsigned a=sp;a<65532&&a<sp+160;a+=2){unsigned v=(uint32_t)g.ram[a]<<24|(uint32_t)g.ram[a+1]<<16|(uint32_t)g.ram[a+2]<<8|g.ram[a+3];if(v>=0xc63f4&&v<0xc650c)return 1;}return 0;}
static void boot(unsigned ch){assert(!zt_r164_game_init_boot(&g,rom,sizeof rom));g.skip_intro_parts=1;g.r311_inventory_requested=1;assert(zt_r158_game_start(&g)==ZT_R158_AT_VBLANK);for(int i=0;i<1800&&zt_r165_game_intro_stage(&g)!=5;i++)step(0);assert(zt_r165_game_intro_stage(&g)==5);for(int i=0;i<2600&&!roster();i++){if(zt_r164_in_gameplay(&g))break;step(i%68<8?128:0);}assert(roster());for(int i=0;i<30;i++)step(0);for(unsigned j=0;j<ch;j++){for(int i=0;i<8;i++)step(1);for(int i=0;i<45;i++)step(0);}assert(RD16(&g.cpu,0xff1030)==ch);for(int i=0;i<2600&&!zt_r164_in_gameplay(&g);i++)step(i%68<8?128:0);assert(zt_r164_in_gameplay(&g));for(int i=0;i<90;i++)step(0);}
extern void zt_r305_test_pickup(ZTCpu*),zt_r305_test_redraw(ZTCpu*);
static struct zt_r305_hooks h;
static unsigned attached,fill_requested,filled;
static unsigned word(const uint8_t*r,unsigned a){return 256u*r[a]+r[a+1];}
static void hook(ZTR158Game*game){
 ZTCpu*c=&game->cpu;const struct zt_r305_hooks*p=zt_r311_current(c);
 if(p&&!p->retired&&!p->suspended){
  if(fill_requested&&!filled){
   for(unsigned k=1;k<=14;k++){
    uint32_t d[8],a[8];memcpy(d,c->d,sizeof d);memcpy(a,c->a,sizeof a);
    unsigned x=c->x,n=c->n,z=c->z,v=c->v,cf=c->cf;uint32_t pc=c->last_pc;unsigned in=word(c->ram,0x1034);
    WR16(c,0xff1034,0);c->d[0]=k;PUSH32(c,pc);zt_r305_test_pickup(c);assert(!c->fault&&c->a[7]==a[7]);
    WR16(c,0xff1034,in);memcpy(c->d,d,sizeof d);memcpy(c->a,a,sizeof a);c->x=x;c->n=n;c->z=z;c->v=v;c->cf=cf;c->last_pc=pc;
   }
   unsigned mask=0;for(unsigned i=0;i<14;i++)mask|=1u<<p->bank.bank.items[i].kind;assert(mask==0x7ffe&&p->pickup==14);filled=1;
  }
  h=*p;attached=1;
 }
}
static unsigned highlights,tiles_checked,sprite_checks;
static uint8_t actual_tile[512],scratch_ram[65536];static unsigned tile_bytes;
static void capture_write(ZTCpu*c,uint32_t a,uint32_t v,unsigned n){(void)c;assert((a==0xc00000||a==0xc00002)&&n==2&&tile_bytes+2<=512);actual_tile[tile_bytes++]=(uint8_t)(v>>8);actual_tile[tile_bytes++]=(uint8_t)v;}
static void check_original_tiles(void){
 static ZTNativeMenuVDP v;
 uint16_t kinds[5]={0},amount[5]={0};
 for(unsigned k=0;k<=14;k++)for(unsigned q=0;q<=256;q++){
  kinds[0]=(uint16_t)k;amount[0]=(uint16_t)(q*256u-(q>0?1u:0u));
  ZTCpu c={0};c.ram=scratch_ram;c.rom=rom;c.rom_len=sizeof rom;c.a[0]=0xff1036;c.a[7]=0xfff000;c.step_limit=100000;c.io_write=capture_write;
  WR16(&c,0xff1036,k);WR16(&c,0xff1038,amount[0]);tile_bytes=0;PUSH32(&c,0xdead);zt_r305_test_redraw(&c);
  assert(!c.fault&&c.a[7]==0xfff000&&tile_bytes==512);assert(!zt_r312_hud_tiles(&v,rom,sizeof rom,kinds,amount));
  if(memcmp(actual_tile,v.vram+0x9600,512)){fprintf(stderr,"tile mismatch k=%u q=%u\n",k,q);assert(0);}tiles_checked++;
 }
 printf("PASS %u complete 512-byte retail icon/digit tile comparisons\n",tiles_checked);
}

static void check_display(void){
 static ZTNativeMenuVDP v,old,before;static uint32_t rgb[320*224];
 unsigned pos=h.bank.view.view.selected_physical;old=g.vdp;before=g.vdp;
 assert(!zt_r286_present_owned(&g,NULL,NULL,rgb,320,320,224,0,NULL,NULL,NULL,&v));
 unsigned base=(v.reg[4]&7u)<<13;static const unsigned cols[]={5,11,18,25,31};
 assert(pos==2&&g.r311_inventory_display==3);
 assert(!zt_r304_hud_highlight(&old,pos));
 assert(word(v.vram,base+2*cols[pos])==0xe360);
 assert(!zt_r312_hud_tiles(&old,rom,sizeof rom,g.r312_inventory_kind,g.r312_inventory_amount));
 assert(!memcmp(v.vram+0x9600,old.vram+0x9600,5*512));
 for(unsigned p=0;p<5;p++){
  unsigned l=(h.bank.bank.cursor.selected+13u+p)%15u;
  assert(h.bank.view.view.logical[p]==l);
  assert(g.r312_inventory_kind[p]==h.bank.bank.items[l].kind);
  assert(g.r312_inventory_amount[p]==h.bank.bank.items[l].amount);
 }
 /* Verify the actual hardware-linked sprite descriptors rather than just
  * logical slot metadata or the source tile pixels. */
 static const unsigned xpos[]={168,216,272,328,376};
 unsigned satbase=(v.reg[5]&0x7eu)<<9,index=0,seen=0;
 for(unsigned n=0;n<80&&index<80;n++){
  const uint8_t*e=v.vram+satbase+index*8u;
  const uint8_t*yl=v.sat_cache_live?v.sat_cache[index]:e;
  unsigned y=word(yl,0)&511u,sl=word(yl,2),tile=word(e,4),x=word(e,6)&511u;
  if(y==131&&(sl&0xf00u)==0xf00u&&tile>=0xe4b0u&&tile<=0xe4f0u&&!((tile-0xe4b0u)&15u)){
   unsigned p=(tile-0xe4b0u)>>4;assert(x==xpos[p]&&!(seen&(1u<<p)));seen|=1u<<p;sprite_checks++;
  }
  index=sl&127u;if(!index)break;
 }
 for(unsigned p=0;p<5;p++)if(g.r312_inventory_kind[p]&&!g.ram[0x1052+p])assert(seen&(1u<<p));
 highlights++;
 assert(!memcmp(&g.vdp,&before,sizeof before));
}
static void circuit(unsigned start,int dir){
 ZTR160Motion m={.enabled=1};
 for(unsigned j=0;j<15;j++){
  unsigned before=dir==1?h.next:h.previous;unsigned first=h.bank.bank.cursor.first;
  if(dir<0){m.previous=1;assert(!zt_r158_game_modern_set(&g,&m));}
  for(unsigned i=0;i<600&&(dir==1?h.next:h.previous)==before;i++)step(dir==1?32:0);
  assert((dir==1?h.next:h.previous)==before+1);
  if(dir<0){m.previous=0;assert(!zt_r158_game_modern_set(&g,&m));}
  for(unsigned i=0;i<30;i++)step(0);
  assert(h.bank.bank.cursor.selected==(start+(dir==1?j+1:14-j))%15);assert(h.bank.bank.cursor.first==(first+(dir==1?1:14))%15);check_display();
 }
}
int main(int argc,char**argv){setvbuf(stdout,NULL,_IONBF,0);assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom&&fgetc(f)==EOF);fclose(f);assert(zt_test_is_exact_retail_rom(rom,sizeof rom));
 check_original_tiles();
 for(unsigned ch=0;ch<5;ch++){boot(ch);attached=highlights=fill_requested=filled=0;g.tick_hook=hook;for(unsigned j=0;j<600&&!attached;j++)step(0);assert(attached);
 for(unsigned p=5;p<15;p++)assert(!h.bank.bank.items[p].kind&&!h.bank.bank.items[p].amount);
 unsigned start=h.bank.bank.cursor.selected;printf("character %u start %u\n",ch,start);
 circuit(start,1);circuit(start,-1);
 fill_requested=1;for(unsigned j=0;j<600&&!filled;j++)step(0);assert(filled);
 circuit(start,1);circuit(start,-1);
 assert(h.sat&&h.next==30&&h.previous==30&&h.pickup==14);assert(!h.bank.bank.items[14].kind&&highlights==60);printf("PASS character %u: automatic boot attach, %u next %u previous, %u injected pickups, %u production grid-copy checks\n",ch,h.next,h.previous,h.pickup,highlights);g.tick_hook=NULL;zt_r158_game_stop(&g);}
 printf("PASS %u linked inventory sprite position checks\n",sprite_checks);return 0;
}
