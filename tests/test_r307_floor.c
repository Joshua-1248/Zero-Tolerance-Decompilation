#include "native_game_r158.h"
#include "retail_rom_check.h"
#include "zt_native_transaction.h"
#include "zt_inventory_hooks_r307.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static ZTR158Game g;static uint8_t rom[2097152];
static void step(unsigned b){int st=zt_r158_game_vblank(&g,(uint8_t)b,0);if(st!=ZT_R158_AT_VBLANK||g.cpu.fault)fprintf(stderr,"FAULT state=%d pc=%x info=%x last=%x ticks=%llu\n",st,g.cpu.fault_pc,g.cpu.fault_info,g.cpu.last_pc,(unsigned long long)g.ticks);assert(st==ZT_R158_AT_VBLANK&&!g.cpu.fault);}
static int roster(void){if(g.irq_pc>=0xc63f4&&g.irq_pc<0xc650c)return 1;unsigned sp=g.cpu.a[7]&65535;for(unsigned a=sp;a<65532&&a<sp+160;a+=2){unsigned v=(uint32_t)g.ram[a]<<24|(uint32_t)g.ram[a+1]<<16|(uint32_t)g.ram[a+2]<<8|g.ram[a+3];if(v>=0xc63f4&&v<0xc650c)return 1;}return 0;}
static void boot(unsigned ch){assert(!zt_r164_game_init_boot(&g,rom,sizeof rom));g.skip_intro_parts=1;assert(zt_r158_game_start(&g)==ZT_R158_AT_VBLANK);for(int i=0;i<1800&&zt_r165_game_intro_stage(&g)!=5;i++)step(0);assert(zt_r165_game_intro_stage(&g)==5);for(int i=0;i<2600&&!roster();i++){if(zt_r164_in_gameplay(&g))break;step(i%68<8?128:0);}assert(roster());for(int i=0;i<30;i++)step(0);for(unsigned j=0;j<ch;j++){for(int i=0;i<8;i++)step(1);for(int i=0;i<45;i++)step(0);}assert(RD16(&g.cpu,0xff1030)==ch);for(int i=0;i<2600&&!zt_r164_in_gameplay(&g);i++)step(i%68<8?128:0);assert(zt_r164_in_gameplay(&g));for(int i=0;i<90;i++)step(0);}
extern void zt_r305_test_pickup(ZTCpu*),zt_r305_test_redraw(ZTCpu*);
static struct zt_r305_hooks h;
static unsigned attached,fill_requested,filled,transition,completed,source_floor,prior_debit,after_debit;
static struct zt_native_bank before_floor;
static struct zt_native_bank after_grants;
static unsigned word(const uint8_t*r,unsigned a){return 256u*r[a]+r[a+1];}
static void hook(ZTR158Game*game){
 ZTCpu*c=&game->cpu;
 if(!attached){unsigned kinds[5],amounts[5];for(unsigned p=0;p<5;p++){kinds[p]=word(game->ram,0x1036+4*p);amounts[p]=word(game->ram,0x1038+4*p);}
 assert(!zt_r305_attach(&h,c,zt_r305_test_redraw));for(unsigned p=0;p<5;p++){assert(h.bank.bank.items[p].kind==kinds[p]);if(kinds[p])assert(h.bank.bank.items[p].amount==amounts[p]);}for(unsigned p=5;p<15;p++)assert(!h.bank.bank.items[p].kind&&!h.bank.bank.items[p].amount);attached=1;}
 if(fill_requested&&!filled){
  for(unsigned k=1;k<=14;k++){uint32_t d[8],a[8];memcpy(d,c->d,sizeof d);memcpy(a,c->a,sizeof a);unsigned x=c->x,n=c->n,z=c->z,v=c->v,cf=c->cf;uint32_t pc=c->last_pc;unsigned in=word(c->ram,0x1034);WR16(c,0xff1034,0);c->d[0]=k;PUSH32(c,pc);zt_r305_test_pickup(c);assert(!c->fault&&c->a[7]==a[7]);WR16(c,0xff1034,in);memcpy(c->d,d,sizeof d);memcpy(c->a,a,sizeof a);c->x=x;c->n=n;c->z=z;c->v=v;c->cf=cf;c->last_pc=pc;}
  unsigned mask=0;for(unsigned i=0;i<14;i++)mask|=1u<<h.bank.bank.items[i].kind;assert(mask==0x7ffe&&h.pickup==14);filled=1;
 }
 if(transition==2&&word(c->ram,0x1028)!=source_floor){
  assert(!zt_native_sync(&h.bank,c->ram,65536));after_grants=h.bank;after_debit=h.debit;completed++;transition=3;
 }
 if(transition==1){
  assert(!zt_native_sync(&h.bank,c->ram,65536));
  /* Diagnostic fixture: nonzero low bytes in visible and hidden amounts. */
  for(unsigned i=0;i<14;i++)if(h.bank.bank.items[i].amount>256)h.bank.bank.items[i].amount-=(uint16_t)(i+1);
  assert(!zt_native_publish(&h.bank,c->ram,65536,c->rom,c->rom_len));
  assert(!zt_r304_hud_redraw(c,31,zt_r305_test_redraw));
  before_floor=h.bank;prior_debit=h.debit;
  unsigned floor=word(c->ram,0x1028),map=RD32(c,0xff1024)&65535u,found=1024;
  source_floor=floor;unsigned target=floor?85:86;
  for(unsigned i=0;i<1024;i++)if(c->ram[0x7bc6+c->ram[map+i]]==target){found=i;break;}
  if(found==1024){fprintf(stderr,"missing %u on floor %u\n",target,floor);for(unsigned i=0;i<1024;i++){unsigned t=c->ram[0x7bc6+c->ram[map+i]];if(t>=80&&t<=90)fprintf(stderr,"type %u at %u,%u\n",t,i%32,i/32);}assert(found<1024);}
  WR16(c,0xff0dec,(found%32)*256+128);WR16(c,0xff0dee,(found/32)*256+128);
  WR16(c,0xff116e,floor?(uint16_t)-64:64);WR16(c,0xff1170,floor?1:(uint16_t)-1);transition=2;
 }
}
static unsigned highlights;
static void check_display(void){
 static ZTNativeMenuVDP v;v=g.vdp;unsigned pos=h.bank.view.view.selected_physical;
 if(!zt_r304_hud_highlight(&v,pos)){unsigned base=(v.reg[4]&7u)<<13;static const unsigned cols[]={5,11,18,25,31};assert(word(v.vram,base+2*cols[pos])==0xe360);highlights++;}
}
static void circuit(unsigned start,int dir,unsigned count){
 ZTR160Motion m={.enabled=1};
 for(unsigned j=0;j<count;j++){
  unsigned before=dir==1?h.next:h.previous;
  if(dir<0){m.previous=1;assert(!zt_r158_game_modern_set(&g,&m));}
  for(unsigned i=0;i<600&&(dir==1?h.next:h.previous)==before;i++)step(dir==1?32:0);
  assert((dir==1?h.next:h.previous)==before+1);
  if(dir<0){m.previous=0;assert(!zt_r158_game_modern_set(&g,&m));}
  for(unsigned i=0;i<30;i++)step(0);
  assert(h.bank.bank.cursor.selected==(start+(dir==1?j+1:14-j))%15);check_display();
 }
}
static void verify_floor(unsigned ch){
 circuit(h.bank.bank.cursor.selected,1,5+ch);
 for(unsigned trial=0;trial<2;trial++){
  unsigned floor=word(g.ram,0x1028);assert(floor==trial);
  transition=1;unsigned target=completed+1;
  for(unsigned i=0;i<600&&completed<target;i++)step(0);
  assert(completed==target&&transition==3&&word(g.ram,0x1028)==(floor?0:1));
  assert(h.exports==0&&h.restores==0&&!h.suspended&&word(g.ram,0x271c)==0&&word(g.ram,0x1030)==ch);
  assert(before_floor.bank.cursor.first==after_grants.bank.cursor.first&&before_floor.bank.cursor.selected==after_grants.bank.cursor.selected);
  assert(before_floor.active_mask==31&&after_grants.active_mask==31);
  unsigned changed=0;
  for(unsigned i=0;i<15;i++){
   struct zt_scroll_item a=before_floor.bank.items[i],b=after_grants.bank.items[i];
   assert(a.kind==b.kind);
   if(a.amount!=b.amount){fprintf(stderr,"floor %u char %u kind %u amount %u -> %u debit calls %u\n",floor,ch,a.kind,a.amount,b.amount,after_debit-prior_debit);changed++;}
  }
  assert(!changed&&!after_grants.bank.items[14].kind);
  printf("PASS char %u floor %u -> %u: 15 exact slots, selection/window, all 5 passive references; %u debit calls\n",ch,floor,word(g.ram,0x1028),after_debit-prior_debit);
  for(unsigned i=0;i<60;i++)step(0);
  unsigned start=h.bank.bank.cursor.selected;circuit(start,1,15);circuit(start,-1,15);
 }
}
int main(int argc,char**argv){setvbuf(stdout,NULL,_IONBF,0);assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom&&fgetc(f)==EOF);fclose(f);assert(zt_test_is_exact_retail_rom(rom,sizeof rom));
 for(unsigned ch=0;ch<5;ch++){
  boot(ch);attached=fill_requested=filled=highlights=transition=completed=0;g.tick_hook=hook;for(unsigned j=0;j<600&&!attached;j++)step(0);assert(attached);
  fill_requested=1;for(unsigned j=0;j<600&&!filled;j++)step(0);assert(filled);
  verify_floor(ch);
  g.tick_hook=NULL;zt_r158_game_stop(&g);
 }return 0;
}
