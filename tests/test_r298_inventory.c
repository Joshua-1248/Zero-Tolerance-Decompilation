#include "native_inventory_r298.h"
#include "retail_rom_check.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static uint8_t rom[2097152];
int main(int argc,char **argv){assert(argc==2);FILE *f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom&&fgetc(f)==EOF);fclose(f);assert(zt_test_is_exact_retail_rom(rom,sizeof rom));
 ZTR298Inventory s={0};uint8_t slots[5];
 for(unsigned k=1;k<=14;k++){assert(zt_r298_inv_receive(&s,rom,sizeof rom,k,0)==1);assert(s.amount[k]==zt_r298_inv_word(rom,0x11222u+2*k));}
 assert(s.count==14&&s.selected==0);
 for(unsigned k=1;k<=14;k++){assert(zt_r298_inv_cycle(&s,1)==k);zt_r298_inv_visible(&s,slots);assert(memchr(slots,k,5));}
 assert(zt_r298_inv_cycle(&s,1)==0);
 for(unsigned k=14;k;k--){assert(zt_r298_inv_cycle(&s,-1)==k);zt_r298_inv_visible(&s,slots);assert(memchr(slots,k,5));}
 assert(zt_r298_inv_cycle(&s,-1)==0);
 for(unsigned k=1;k<=14;k++){unsigned max=zt_r298_inv_word(rom,0x11240u+2*k);for(unsigned j=0;j<100;j++)zt_r298_inv_receive(&s,rom,sizeof rom,k,0);assert(s.amount[k]==max);}
 assert(s.count==14);s.selected=14;assert(zt_r298_inv_consume(&s,14,s.amount[14])==1&&!s.amount[14]&&s.count==13&&!s.selected);
 assert(zt_r298_inv_receive(&s,rom,sizeof rom,14,64)==1&&s.amount[14]==64&&s.count==14);
 for(unsigned k=1;k<=14;k++){assert(zt_r298_inv_consume(&s,k,s.amount[k])==1&&!s.amount[k]);}
 assert(!s.count&&!zt_r298_inv_cycle(&s,1));
 puts("PASS isolated 14-item inventory bank, original quantity tables and caps, reversible selection, five-slot view, consumption and reacquisition");return 0;
}
