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
static unsigned attached,fill_requested,filled,transition,completed;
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
 if(h.restores>completed){after_grants=h.bank;completed=h.restores;}
 if(transition==1){
  assert(!zt_native_sync(&h.bank,c->ram,65536));
  /* Diagnostic fixture: nonzero low bytes in visible and hidden amounts. */
  for(unsigned i=0;i<14;i++)if(h.bank.bank.items[i].amount>256)h.bank.bank.items[i].amount-=(uint16_t)(i+1);
  assert(!zt_native_publish(&h.bank,c->ram,65536,c->rom,c->rom_len));
  assert(!zt_r304_hud_redraw(c,31,zt_r305_test_redraw));
  WR16(c,0xff0de4,0);transition=2;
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
static void verify_death(unsigned ch){
 circuit(h.bank.bank.cursor.selected,1,5+ch);
 transition=1;
 for(unsigned i=0;i<6000&&!roster();i++)step(0);
 assert(roster()&&h.exports==1&&h.suspended&&h.death);
 assert(h.owner==ch&&!g.ram[0x28ec+ch]);
 for(unsigned i=0;i<30;i++)step(0);
 unsigned next=(ch+1)%5;
 for(unsigned i=0;i<5&&word(g.ram,0x1030)!=next;i++){for(unsigned j=0;j<8;j++)step(1);for(unsigned j=0;j<45;j++)step(0);}
 assert(word(g.ram,0x1030)==next&&g.ram[0x28ec+next]==1);
 for(unsigned i=0;i<6000&&completed<1;i++)step(i%68<8?128:0);
 assert(h.exports==1&&h.restores==1&&h.deaths==1&&!h.suspended&&completed==1&&h.successor==next);
 assert(word(g.ram,0x271c)==0&&word(g.ram,0x1030)==next);
 assert(h.saved.bank.cursor.first==h.restored.bank.cursor.first&&h.saved.bank.cursor.selected==h.restored.bank.cursor.selected);
 struct zt_bank expected=h.saved.bank;
 unsigned fractional=0;
 for(unsigned i=0;i<15;i++){
  assert(h.restored.bank.items[i].kind==expected.items[i].kind&&h.restored.bank.items[i].amount==expected.items[i].amount);
  assert(!h.restored.bank.items[i].status);fractional+=(expected.items[i].amount&255u)!=0;
 }
 for(unsigned j=0;j<2;j++){
  unsigned k=word(rom,0xf98+next*8+j*4),q=word(rom,0xf9a+next*8+j*4);
  if(k){int rc=zt_bank_pickup(&expected,rom,sizeof rom,k,(uint16_t)q,0,NULL);assert(rc==0||rc==1);}
 }
 for(unsigned i=0;i<15;i++){
  assert(after_grants.bank.items[i].kind==expected.items[i].kind);
  if(after_grants.bank.items[i].amount!=expected.items[i].amount)fprintf(stderr,"grant mismatch slot %u expected %u actual %u\n",i,expected.items[i].amount,after_grants.bank.items[i].amount);
  assert(after_grants.bank.items[i].amount==expected.items[i].amount);
 }
 assert(fractional>=10&&h.restored.active_mask==31&&!h.restored.bank.items[14].kind);
 unsigned start=h.bank.bank.cursor.selected;circuit(start,1,15);circuit(start,-1,15);
 printf("PASS death %u -> %u: 15 exact restored slots, cursor, 5 passive references, retail grants, %u fractional quantities, 30 subsequent selections\n",ch,next,fractional);
}
int main(int argc,char**argv){setvbuf(stdout,NULL,_IONBF,0);assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom&&fgetc(f)==EOF);fclose(f);assert(zt_test_is_exact_retail_rom(rom,sizeof rom));
 for(unsigned ch=0;ch<5;ch++){
  boot(ch);attached=fill_requested=filled=highlights=transition=completed=0;g.tick_hook=hook;for(unsigned j=0;j<600&&!attached;j++)step(0);assert(attached);
  fill_requested=1;for(unsigned j=0;j<600&&!filled;j++)step(0);assert(filled);
  verify_death(ch);
  g.tick_hook=NULL;zt_r158_game_stop(&g);
 }return 0;
}
