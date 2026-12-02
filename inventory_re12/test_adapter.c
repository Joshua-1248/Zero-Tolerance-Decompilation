#include "zt_inventory_adapter.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static uint8_t rom[0x11c40], ram[65536], original[65536];
static void wr(unsigned a,unsigned v){rom[a]=(uint8_t)(v>>8);rom[a+1]=(uint8_t)v;}
static void seed(void){memset(ram,0,sizeof ram);for(unsigned i=0;i<5;i++)ram[0x104a+i]=(uint8_t)i;ram[0x1037]=7;ram[0x1038]=2;ram[0x104f]=1;ram[0x1052]=3;}
int main(void){unsigned checks=0;for(unsigned k=1;k<15;k++){wr(0x11222+2*k,512);wr(0x11240+2*k,1024);rom[0x11c1c+k]=(uint8_t)(k+32);}
for(unsigned selected=0;selected<5;selected++){seed();for(unsigned i=0;i<5;i++)ram[0x104a+i]=(uint8_t)((selected+i)%5);struct zt_bank b;assert(!zt_bank_import(&b,ram,sizeof ram));assert(b.cursor.selected==selected&&b.reserved==14);for(unsigned i=1;i<15;i++)assert(!b.items[i].kind);unsigned slot;
for(unsigned k=1;k<15;k++){if(k!=7)assert(!zt_bank_pickup(&b,rom,sizeof rom,k,0,0,&slot)&&slot!=14);}assert(!b.items[14].kind);
for(int d=-1;d<=1;d+=2)for(unsigned j=0;j<30;j++){memcpy(original,ram,sizeof ram);struct zt_snapshot s;assert(!zt_bank_project(&b,ram,sizeof ram,rom,sizeof rom,&s));assert(ram[0x104a]==s.view.selected_physical);for(unsigned x=0;x<sizeof ram;x++)if(!(x>=0x1036&&x<=0x104f)&&x!=0x1051&&!(x>=0x1052&&x<=0x1056))assert(ram[x]==original[x]);assert(!zt_bank_reconcile(&b,&s,ram,sizeof ram));assert(!zt_scroll_step(&b.cursor,d));checks++;}
struct zt_snapshot s;assert(!zt_bank_project(&b,ram,sizeof ram,rom,sizeof rom,&s));unsigned i=0;while(i<5&&!s.view.item[i].kind)i++;assert(i<5);unsigned logical=s.view.logical[i], amount=b.items[logical].amount;assert(amount>0);unsigned q=amount-1;ram[0x1038+4*i]=(uint8_t)(q>>8);ram[0x1039+4*i]=(uint8_t)q;assert(!zt_bank_reconcile(&b,&s,ram,sizeof ram)&&b.items[logical].amount==q);assert(!zt_bank_pickup(&b,rom,sizeof rom,b.items[logical].kind,1,0,0));assert(!zt_bank_project(&b,ram,sizeof ram,rom,sizeof rom,&s));struct zt_bank saved=b;ram[0x1037]=15;assert(zt_bank_reconcile(&b,&s,ram,sizeof ram)==-1&&!memcmp(&saved,&b,sizeof b));assert(!zt_bank_project(&b,ram,sizeof ram,rom,sizeof rom,&s));assert(!zt_scroll_step(&b.cursor,1));assert(zt_bank_reconcile(&b,&s,ram,sizeof ram)==-1);
for(unsigned k=1;k<15;k++){assert(!zt_bank_pickup(&b,rom,sizeof rom,k,512,0,&slot));assert(b.items[slot].amount==1024);assert(zt_bank_pickup(&b,rom,sizeof rom,k,512,0,0)==1);}
struct zt_passive_plan p;assert(!zt_bank_debit(&b,3,1,&p)&&p.route==ZT_ROUTE_SUPPRESSED);for(unsigned j=0;j<4;j++)assert(!zt_bank_debit(&b,9,0,&p));assert(p.remove_item&&p.original_display_tail==0x112f2);assert(!zt_bank_debit(&b,9,0,&p)&&p.route==ZT_ROUTE_ABSENT);
}
puts("PASS: 5 initial selections, 300 scrolling/projection/reconcile cycles, full 14-item banks, RAM write boundaries, stale and invalid rollback, repeat pickups, passive suppression and depletion.");assert(checks==300);return 0;}
