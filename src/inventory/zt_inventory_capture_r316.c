#include "zt_inventory_capture_r316.h"
#include "zt_inventory_persist_r309.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern const struct zt_r305_hooks *zt_r311_current(ZTCpu *);
/* 0 captured; 1 not eligible or already saved; -1 invalid/I/O failure. */
int zt_r316_capture(const struct zt_r305_hooks *h,ZTCpu *c,unsigned ret,uint32_t out,const char *dir){
 if(!dir||!*dir||!h||!c||h->cpu!=c||h->depth||h->retired||h->suspended||c->fault||c->in_irq||ret!=0x57f88u)return 1;
 const unsigned base=0x8000u-22724u;
 if(!c->ram||out<0xff0000u+base||out>0xff0000u+base+15u*9u||(out-0xff0000u-base)%9u)return 1;
 struct zt_native_bank b=h->bank;
 if(zt_native_sync(&b,c->ram,65536))return -1;
 uint8_t key[9],rec[160];memcpy(key,c->ram+(out&65535u),9);
 if(zt_r309_encode(rec,&b,key,c->rom,c->rom_len))return -1;
 /* Distinguish full banks sharing a retail password. Hex names avoid path ambiguity. */
 char hex[51];static const char digits[]="0123456789abcdef";
 for(unsigned i=0;i<25;i++){unsigned v=i<9?key[i]:rec[128+i-9];hex[2*i]=digits[v>>4];hex[2*i+1]=digits[v&15];}hex[50]=0;
 char path[4096];int n=snprintf(path,sizeof path,"%s/%s.zti",dir,hex);
 if(n<0||(size_t)n>=sizeof path)return -1;
 if(zt_r309_save(path,&b,key,c->rom,c->rom_len)){
  struct zt_native_bank existing;uint8_t check[160];
  if(zt_r309_load(&existing,path,key,c->rom,c->rom_len)||zt_r309_encode(check,&existing,key,c->rom,c->rom_len)||memcmp(check,rec,sizeof rec))return -1;
  return 1;
 }
 fprintf(stderr,"Extended Inventory companion for password %.*s: %s\n",9,(const char*)key,path);return 0;
}
void zt_r316_encode_hook(ZTCpu *c,void (*original)(ZTCpu *)){
 const char *dir=getenv("ZT_INVENTORY_CONTINUATION_DIR");
 const struct zt_r305_hooks *h=dir&&*dir?zt_r311_current(c):NULL;
 uint32_t out=c->a[0],sp=c->a[7];unsigned ret=0;
 if(h&&c->ram&&sp>=0xff0000u&&sp<=0xfffffcu&&!(sp&1u)){
  const uint8_t *p=c->ram+(sp&65535u);ret=(unsigned)p[0]<<24|(unsigned)p[1]<<16|(unsigned)p[2]<<8|p[3];
 }
 original(c);
 if(h&&!c->fault&&c->a[7]==sp+4u&&zt_r316_capture(h,c,ret,out,dir)<0)
  fprintf(stderr,"Extended Inventory companion capture failed; original password unchanged.\n");
}
