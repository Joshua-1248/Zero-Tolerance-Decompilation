#include "native_game_r158.h"
#include "retail_rom_check.h"
#include "zt_native_transaction.h"
#include "item_inventory_r24.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static ZTR158Game g;static uint8_t rom[2097152],ram[65536];
static unsigned word(const uint8_t *p,unsigned o){return (unsigned)p[o]*256u+p[o+1];}
static void wword(uint8_t *p,unsigned o,unsigned v){p[o]=v>>8;p[o+1]=v;}
static void step(unsigned b){assert(zt_r158_game_vblank(&g,(uint8_t)b,0)==ZT_R158_AT_VBLANK&&!g.cpu.fault);}
static int roster(void){if(g.irq_pc>=0xc63f4&&g.irq_pc<0xc650c)return 1;unsigned sp=g.cpu.a[7]&65535;for(unsigned a=sp;a<65532&&a<sp+160;a+=2){unsigned v=(uint32_t)g.ram[a]<<24|(uint32_t)g.ram[a+1]<<16|(uint32_t)g.ram[a+2]<<8|g.ram[a+3];if(v>=0xc63f4&&v<0xc650c)return 1;}return 0;}
static void boot(unsigned ch){assert(!zt_r164_game_init_boot(&g,rom,sizeof rom));g.skip_intro_parts=1;assert(zt_r158_game_start(&g)==ZT_R158_AT_VBLANK);for(int i=0;i<1800&&zt_r165_game_intro_stage(&g)!=5;i++)step(0);assert(zt_r165_game_intro_stage(&g)==5);for(int i=0;i<2600&&!roster();i++){if(zt_r164_in_gameplay(&g))break;step(i%68<8?128:0);}assert(roster());for(int i=0;i<30;i++)step(0);for(unsigned j=0;j<ch;j++){for(int i=0;i<8;i++)step(1);for(int i=0;i<45;i++)step(0);}assert(RD16(&g.cpu,0xff1030)==ch);for(int i=0;i<2600&&!zt_r164_in_gameplay(&g);i++)step(i%68<8?128:0);assert(zt_r164_in_gameplay(&g));for(int i=0;i<90;i++)step(0);}
extern void f_011084(ZTCpu *),f_011C02(ZTCpu *);
extern void f_010BD8(ZTCpu *),f_010CC6(ZTCpu *),f_010DC0(ZTCpu *),f_010EAC(ZTCpu *),f_010F98(ZTCpu *);
static uint32_t no_read(ZTCpu *c,uint32_t a,unsigned n){(void)c;(void)a;(void)n;return 0;}
static void no_write(ZTCpu *c,uint32_t a,uint32_t v,unsigned n){(void)c;(void)a;(void)v;(void)n;}
static ZTCpu detached(void){ZTCpu c=g.cpu;c.ram=ram;c.irq=NULL;c.raster_hook=NULL;c.footprint=NULL;c.io_read=no_read;c.io_write=no_write;c.ram_write16_filter=NULL;c.fault=0;c.steps=0;c.step_limit=1000000;c.a[6]=0xff8000;c.a[7]=0xfff000;wword(ram,2,0);return c;}
static void call(ZTCpu *c,void (*fn)(ZTCpu *)){PUSH32(c,0xdead);fn(c);if(c->fault){fprintf(stderr,"FAULT pc=%x info=%x\n",c->fault_pc,c->fault_info);}assert(!c->fault&&c->a[7]==0xfff000);}
static unsigned find(struct zt_native_bank *b,unsigned k){for(unsigned i=0;i<15;i++)if(b->bank.items[i].kind==k)return i;return 15;}
static void exercise(unsigned ch){
 memcpy(ram,g.head_ram,sizeof ram);struct zt_native_bank b;assert(!zt_native_import(&b,ram,sizeof ram,rom,sizeof rom));unsigned count=0;
 for(unsigned i=0;i<5;i++){unsigned k=word(ram,0x1036+4*i);assert(b.bank.items[i].kind==k);if(k){assert(b.bank.items[i].amount==word(ram,0x1038+4*i));count++;}}
 for(unsigned i=5;i<15;i++)assert(!b.bank.items[i].kind&&!b.bank.items[i].amount);
 assert(!zt_native_publish(&b,ram,sizeof ram,rom,sizeof rom));
 for(unsigned j=0;j<15;j++){ZTCpu c=detached();call(&c,f_011C02);assert(ram[0x1051]==rom[0x11c1c+b.bank.items[b.bank.cursor.selected].kind]);assert(!zt_native_cycle(&b,1,ram,sizeof ram,rom,sizeof rom));}
 /* Actual native pickup routines for all 14 kinds, including night vision.
  * The test discards VDP writes; not live effects validation. */
 unsigned pickups=0;
 for(unsigned k=1;k<15;k++){for(unsigned round=0;round<3;round++){
   struct zt_native_tx tx;unsigned id=find(&b,k);unsigned old=id<15?b.bank.items[id].amount:0;assert(!zt_native_begin(&b,&tx,ram,sizeof ram,k,1));
   ZTItemInventoryR24 ref={0};for(unsigned p=0;p<5;p++){ref.slots[p].kind=word(ram,0x1036+4*p);ref.slots[p].amount=word(ram,0x1038+4*p);ref.selected_slots[p]=ram[0x104a+p];ref.special_slots[p]=(uint16_t)word(ram,0x105eu+2*p);}ref.item_count=ram[0x104f];ref.incoming_amount=round?256:0;
   int expect=zt_item_receive_r24(&ref,rom,sizeof rom,(uint16_t)k,NULL);wword(ram,0x1034,ref.incoming_amount);ZTCpu c=detached();c.d[0]=k;call(&c,f_011084);int success=(uint16_t)c.d[7]==0;assert(success==(expect==0));
   assert(word(ram,0x1036+4*tx.slot)==ref.slots[tx.slot].kind&&word(ram,0x1038+4*tx.slot)==ref.slots[tx.slot].amount);
   unsigned target=tx.logical;assert(zt_native_finish(&b,&tx,ram,sizeof ram,rom,sizeof rom,success)==(success?0:1));assert(b.bank.items[target].amount==(success?ref.slots[tx.slot].amount:old));assert(!b.bank.items[14].kind);pickups++;
 }}
 /* All 14 kinds must be present without using the reserved fists slot.
  * Execute all five real debit and depletion routines off-screen. */
 for(unsigned k=1;k<=14;k++){assert(find(&b,k)<14);}
 assert(!b.bank.items[14].kind);assert(b.active_mask==31);
 b.active_mask=31;
 const unsigned kinds[]={9,6,1,3,5};void (*fn[])(ZTCpu *)={f_010BD8,f_010CC6,f_010DC0,f_010EAC,f_010F98};
 unsigned debits=0;for(unsigned i=0;i<5;i++){
   unsigned id=find(&b,kinds[i]);assert(id<15);b.bank.items[id].amount=768;assert(!zt_native_publish(&b,ram,sizeof ram,rom,sizeof rom));
   for(unsigned n=0;n<15&&word(ram,0x105eu+2*i)!=5;n++)assert(!zt_native_cycle(&b,1,ram,sizeof ram,rom,sizeof rom));
   assert(word(ram,0x105eu+2*i)==5);struct zt_native_tx tx;assert(!zt_native_begin(&b,&tx,ram,sizeof ram,kinds[i],0));assert(word(ram,0x105eu+2*i)<5);ZTCpu c=detached();call(&c,fn[i]);assert(!zt_native_finish(&b,&tx,ram,sizeof ram,rom,sizeof rom,1));assert(b.bank.items[id].amount==512&&word(ram,0x105eu+2*i)==5);debits++;
   {b.bank.items[id].amount=256;assert(!zt_native_publish(&b,ram,sizeof ram,rom,sizeof rom));assert(!zt_native_begin(&b,&tx,ram,sizeof ram,kinds[i],0));c=detached();call(&c,fn[i]);assert(!zt_native_finish(&b,&tx,ram,sizeof ram,rom,sizeof rom,1));assert(!b.bank.items[id].kind&&word(ram,0x105eu+2*i)==65535);debits++;}
 }
 printf("PASS character %u: %u original starting items, 15 original attribute refreshes, %u retail pickup comparisons, %u original off-screen passive debits\n",ch,count,pickups,debits);
}
int main(int argc,char **argv){setvbuf(stdout,NULL,_IONBF,0);assert(argc==2);FILE *f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom&&fgetc(f)==EOF);fclose(f);assert(zt_test_is_exact_retail_rom(rom,sizeof rom));for(unsigned ch=0;ch<5;ch++){boot(ch);exercise(ch);zt_r158_game_stop(&g);}return 0;}
