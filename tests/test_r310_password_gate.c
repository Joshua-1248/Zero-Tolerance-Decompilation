#define _POSIX_C_SOURCE 200809L
#include "zt_inventory_password_r310.h"
#include "retail_rom_check.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
static uint8_t rom[2097152],ram[65536],ref_ram[65536];
extern void f_058720(ZTCpu *),f_058A74(ZTCpu *);
static ZTCpu cpu(void){ZTCpu c={0};c.ram=ram;c.rom=rom;c.rom_len=sizeof rom;c.a[6]=0xff8000;c.a[7]=0xfff000;c.a[0]=0xff5000;c.step_limit=1000000;return c;}
static void call(ZTCpu *c,void (*f)(ZTCpu *)){PUSH32(c,0xdead);f(c);assert(!c->fault&&c->a[7]==0xfff000);}
static void decoded(struct zt_r310_gate *g,ZTCpu *c,const uint8_t *key,unsigned site,unsigned offset){
 memcpy(ram+offset,key,9);c->a[0]=0xff0000+offset;c->a[7]=0xfff000;
 PUSH32(c,site);memcpy(ref_ram,ram,sizeof ram);ZTCpu ref=*c;ref.ram=ref_ram;
 f_058A74(&ref);zt_r310_decode_call(g,c,f_058A74);
 assert(!memcmp(ram,ref_ram,sizeof ram));assert(!memcmp(c->d,ref.d,sizeof c->d));assert(!memcmp(c->a,ref.a,sizeof c->a));
 assert(c->x==ref.x&&c->n==ref.n&&c->z==ref.z&&c->v==ref.v&&c->cf==ref.cf&&c->cycles==ref.cycles&&c->fault==ref.fault&&c->last_pc==ref.last_pc);
}
static void equal(const struct zt_native_bank*a,const struct zt_native_bank*b){assert(a->bank.cursor.first==b->bank.cursor.first&&a->bank.cursor.selected==b->bank.cursor.selected&&a->active_mask==b->active_mask&&a->bank.reserved==b->bank.reserved);for(unsigned j=0;j<15;j++){assert(a->bank.items[j].kind==b->bank.items[j].kind&&a->bank.items[j].amount==b->bank.items[j].amount&&a->bank.items[j].status==b->bank.items[j].status);}}
int main(int argc,char**argv){assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom&&fgetc(f)==EOF);fclose(f);assert(zt_test_is_exact_retail_rom(rom,sizeof rom));
 char dir[]="/tmp/zt310-XXXXXX";assert(mkdtemp(dir));char path[256];assert(snprintf(path,sizeof path,"%s/record.zti",dir)>0);unsigned cases=0;
 for(unsigned i=1;i<=10;i++)for(unsigned variant=0;variant<3;variant++){
 memset(ram,0,sizeof ram);for(unsigned j=0;j<5;j++){ram[0x28ec+j]=1;ram[0x28f1+j]=(uint8_t)(i+j);ram[0x28f6+j]=(uint8_t)((j+variant)%8);}ram[0x28fb]=55;ram[0x28fc]=(uint8_t)variant;
 ZTCpu c=cpu();call(&c,f_058720);uint8_t key[9],bad[9];memcpy(key,ram+0x5000,9);memset(bad,'_',9);
 struct zt_native_bank b={0},out={0},zero={0};b.bank.reserved=14;b.bank.cursor=(struct zt_scroll){13,1};b.active_mask=31;for(unsigned j=0;j<14;j++)b.bank.items[j]=(struct zt_scroll_item){(uint16_t)(j+1),(uint16_t)(j*4000+i+variant),3};assert(!zt_r309_save(path,&b,key,rom,sizeof rom));
 struct zt_r310_gate g={0};assert(!zt_r310_select(&g,&c,path,key));assert(g.phase==ZT_R310_SELECTED);assert(zt_r310_take(&g,&c,&out));equal(&out,&zero);
 /* Other decoder call sites do not authorize a continuation. */
 decoded(&g,&c,key,0x1ca04,0x5000);assert(g.phase==ZT_R310_SELECTED);
 decoded(&g,&c,key,0x5845c,0x6e8);assert(g.phase==ZT_R310_MENU_ACCEPTED);assert(zt_r310_take(&g,&c,&out));
 memcpy(ram+0xa,key,9);zt_r310_campaign_entry(&g,&c);assert(g.phase==ZT_R310_CAMPAIGN_ENTERED);
 decoded(&g,&c,key,0x1024,0xa);assert(g.phase==ZT_R310_READY);ZTCpu other=c;assert(zt_r310_take(&g,&other,&out));assert(!zt_r310_take(&g,&c,&out));equal(&b,&out);assert(g.phase==ZT_R310_IDLE&&zt_r310_take(&g,&c,&out));
 /* Cancel on direct campaign entry, rejected menu key, changed accepted key,
  * early re-decode, wrong pointer or explicit replacement failure. */
 assert(!zt_r310_select(&g,&c,path,key));zt_r310_campaign_entry(&g,&c);assert(g.phase==ZT_R310_IDLE);
 assert(!zt_r310_select(&g,&c,path,key));decoded(&g,&c,bad,0x5845c,0x6e8);assert(g.phase==ZT_R310_IDLE);
 assert(!zt_r310_select(&g,&c,path,key));decoded(&g,&c,key,0x5845c,0x6e8);memcpy(ram+0xa,bad,9);zt_r310_campaign_entry(&g,&c);assert(g.phase==ZT_R310_IDLE);
 assert(!zt_r310_select(&g,&c,path,key));decoded(&g,&c,key,0x1024,0xa);assert(g.phase==ZT_R310_IDLE);
 assert(!zt_r310_select(&g,&c,path,key));decoded(&g,&c,key,0x5845c,0x5000);assert(g.phase==ZT_R310_IDLE);
 assert(!zt_r310_select(&g,&c,path,key));assert(zt_r310_select(&g,&c,"/no-such-zt310-file",key));assert(g.phase==ZT_R310_IDLE);
 assert(!zt_r310_select(&g,&c,path,key));zt_r310_cancel(&g);assert(g.phase==ZT_R310_IDLE);
 assert(!unlink(path));cases++;
 }
 assert(!rmdir(dir));printf("PASS %u explicit file -> original menu decoder -> campaign entry -> original campaign decoder -> one-shot bank handoff; 210 cancellation cases; native decoder state parity\n",cases);return 0;}
