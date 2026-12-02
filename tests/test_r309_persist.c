#define _POSIX_C_SOURCE 200809L
#include "zt_inventory_persist_r309.h"
#include "retail_rom_check.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/stat.h>
static uint8_t rom[2097152],ram[65536];
static void equal(const struct zt_native_bank *a,const struct zt_native_bank *b){
 assert(a->bank.cursor.first==b->bank.cursor.first&&a->bank.cursor.selected==b->bank.cursor.selected&&a->bank.reserved==b->bank.reserved&&a->active_mask==b->active_mask);
 for(unsigned i=0;i<15;i++){assert(a->bank.items[i].kind==b->bank.items[i].kind&&a->bank.items[i].amount==b->bank.items[i].amount&&a->bank.items[i].status==b->bank.items[i].status);}
}
static void resign(uint8_t *r){assert(SHA256(r,128,r+128));}
int main(int argc,char **argv){
 assert(argc==2);FILE *f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom&&fgetc(f)==EOF);fclose(f);assert(zt_test_is_exact_retail_rom(rom,sizeof rom));
 uint8_t password[9];memcpy(password,rom+0x585ea,9);uint8_t rec[160],bad[160],different[9];memcpy(different,password,9);different[0]=password[1];
 struct zt_native_bank a={0},b={0},sentinel={0};a.bank.reserved=14;unsigned cases=0;
 for(unsigned first=0;first<15;first++)for(unsigned pos=0;pos<5;pos++)for(unsigned mode=0;mode<3;mode++){
  a.bank.cursor=(struct zt_scroll){(uint8_t)first,(uint8_t)((first+pos)%15)};a.active_mask=mode==2?31:0;
  for(unsigned i=0;i<14;i++)a.bank.items[i]=(struct zt_scroll_item){mode==0?0:(uint16_t)(i+1),mode==0?0:(uint16_t)(i*4037+255),mode==0?0:(uint8_t)(i%4)};
  assert(!zt_r309_encode(rec,&a,password,rom,sizeof rom));assert(!zt_r309_decode(&b,rec,sizeof rec,password,rom,sizeof rom));equal(&a,&b);
  assert(!zt_native_publish(&b,ram,sizeof ram,rom,sizeof rom));assert(!zt_native_sync(&b,ram,sizeof ram));equal(&a,&b);cases++;
 }
 assert(!zt_r309_encode(rec,&a,password,rom,sizeof rom));sentinel=b;
 #define REJECT(p,n,key) do {assert(zt_r309_decode(&b,p,n,key,rom,sizeof rom));equal(&b,&sentinel);}while(0)
 for(unsigned i=0;i<160;i++)for(unsigned bit=0;bit<8;bit++){memcpy(bad,rec,160);bad[i]^=(uint8_t)(1u<<bit);REJECT(bad,160,password);}
 for(unsigned i=0;i<160;i++)REJECT(rec,i,password);
 REJECT(rec,161,password);REJECT(rec,160,different);
 unsigned offsets[]={0,6,8,40,49,50,51,52,53,54,123,124};
 unsigned values[]={0,2,0,0,15,15,13,32,1,2,1,1};
 for(unsigned i=0;i<sizeof offsets/sizeof *offsets;i++){memcpy(bad,rec,160);bad[offsets[i]]=(uint8_t)values[i];resign(bad);REJECT(bad,160,password);}
 memcpy(bad,rec,160);bad[52]=31;bad[53]=bad[54]=bad[55]=bad[56]=0;resign(bad);REJECT(bad,160,password);
 rom[0]^=1;REJECT(rec,160,password);rom[0]^=1;
 char dir[]="/tmp/zt309-test-XXXXXX";assert(mkdtemp(dir));char path[256],sym[256];assert(snprintf(path,sizeof path,"%s/record.zti",dir)>0);assert(snprintf(sym,sizeof sym,"%s/link.zti",dir)>0);
 assert(!zt_r309_save(path,&a,password,rom,sizeof rom));struct stat st;assert(!stat(path,&st)&&st.st_size==160&&(st.st_mode&0777)==0600);assert(zt_r309_save(path,&a,password,rom,sizeof rom));assert(!zt_r309_load(&b,path,password,rom,sizeof rom));equal(&a,&b);assert(zt_r309_load(&b,path,different,rom,sizeof rom));assert(!symlink(path,sym));assert(zt_r309_load(&b,sym,password,rom,sizeof rom));assert(zt_r309_save(sym,&a,password,rom,sizeof rom));assert(!unlink(sym));
 f=fopen(path,"ab");assert(f&&fputc(0,f)==0&&!fclose(f));assert(zt_r309_load(&b,path,password,rom,sizeof rom));assert(!unlink(path));assert(!rmdir(dir));
 printf("PASS %u round-trip and native projection cases; 1280 single-bit corruptions, 161 wrong sizes, identity/semantic rejections, file no-clobber and symlink checks\n",cases);return 0;
}
