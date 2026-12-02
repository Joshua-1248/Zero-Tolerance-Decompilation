#include "native_game_r158.h"
#include "retail_rom_check.h"
#include "zt_inventory_persist_r309.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static uint8_t rom[2097152],ram[65536];
extern void f_058720(ZTCpu *),f_058A74(ZTCpu *);
static ZTCpu cpu(void){ZTCpu c={0};c.ram=ram;c.rom=rom;c.rom_len=sizeof rom;c.a[6]=0xff8000;c.a[7]=0xfff000;c.a[0]=0xff5000;c.step_limit=1000000;return c;}
static void call(ZTCpu *c,void (*f)(ZTCpu *)){PUSH32(c,0xdead);f(c);assert(!c->fault&&c->a[7]==0xfff000);}
int main(int argc,char **argv){assert(argc==2);FILE *f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom&&fgetc(f)==EOF);fclose(f);assert(zt_test_is_exact_retail_rom(rom,sizeof rom));
 unsigned count=0;for(unsigned i=1;i<=10;i++)for(unsigned variant=0;variant<3;variant++){
 memset(ram,0,sizeof ram);for(unsigned j=0;j<5;j++){ram[0x28ec+j]=1;ram[0x28f1+j]=(uint8_t)(i+j);ram[0x28f6+j]=(uint8_t)((j+variant)%8);}ram[0x28fb]=55;ram[0x28fc]=(uint8_t)variant;
 ZTCpu c=cpu();call(&c,f_058720);uint8_t pass[9];memcpy(pass,ram+0x5000,9);uint8_t original[17];memcpy(original,ram+0x28ec,17);
 memset(ram+0x28ec,0,17);c=cpu();call(&c,f_058A74);assert((uint16_t)c.d[7]==0);assert(!memcmp(original,ram+0x28ec,10));uint8_t decoded[17];memcpy(decoded,ram+0x28ec,17);
 memset(ram+0x28ec,0,17);c=cpu();call(&c,f_058A74);assert((uint16_t)c.d[7]==0);assert(!memcmp(decoded,ram+0x28ec,17));
 struct zt_native_bank b={0},restored={0};b.bank.reserved=14;b.bank.cursor=(struct zt_scroll){13,1};b.active_mask=31;for(unsigned j=0;j<14;j++)b.bank.items[j]=(struct zt_scroll_item){(uint16_t)(j+1),(uint16_t)(j*4000+i+variant),3};uint8_t rec[160];assert(!zt_r309_encode(rec,&b,pass,rom,sizeof rom));assert(!zt_r309_decode(&restored,rec,sizeof rec,pass,rom,sizeof rom));for(unsigned j=0;j<15;j++)assert(b.bank.items[j].kind==restored.bank.items[j].kind&&b.bank.items[j].amount==restored.bank.items[j].amount);assert(!memcmp(decoded,ram+0x28ec,17));count++;
 }
 printf("PASS %u original encoder + accepted repeatable decoder cases with full 15-slot companion bank; detached RAM\n",count);return 0;}
