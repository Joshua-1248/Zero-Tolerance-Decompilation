#include "zt_inventory_password_r310.h"
#include <string.h>
void zt_r310_cancel(struct zt_r310_gate *g){if(g)memset(g,0,sizeof *g);}
int zt_r310_select(struct zt_r310_gate *g,ZTCpu *c,const char *path,const uint8_t key[9]){
 if(!g)return -1;
 zt_r310_cancel(g); /* a failed replacement must never leave an old selection armed */
 if(!c||!c->ram||!c->rom||!key||c->fault||c->in_irq)return -1;
 if(zt_r309_load(&g->bank,path,key,c->rom,c->rom_len))return -1;
 g->cpu=c;memcpy(g->key,key,9);g->phase=ZT_R310_SELECTED;return 0;
}
void zt_r310_campaign_entry(struct zt_r310_gate *g,ZTCpu *c){
 if(!g||g->cpu!=c||g->phase==ZT_R310_IDLE)return;
 /* Actual $E10 entry; menu copies the accepted nine characters to FF000A. */
 if(g->phase!=ZT_R310_MENU_ACCEPTED||!c->ram||c->fault||c->in_irq||memcmp(g->key,c->ram+0x000a,9)){zt_r310_cancel(g);return;}
 g->phase=ZT_R310_CAMPAIGN_ENTERED;
}
void zt_r310_decode_call(struct zt_r310_gate *g,ZTCpu *c,void (*original)(ZTCpu *)){
 unsigned track=0;uint8_t key[9]={0};uint32_t sp=c->a[7];
 if(g&&g->cpu==c&&g->phase!=ZT_R310_IDLE&&c->ram&&!c->fault&&!c->in_irq&&(sp&0xff0000u)==0xff0000u&&(sp&65535u)<=65532u){
  const uint8_t *p=c->ram+(sp&65535u);unsigned ret=(unsigned)p[0]<<24|(unsigned)p[1]<<16|(unsigned)p[2]<<8|p[3];
  /* Only the original submit/campaign decoder call sites, not demo or link calls. */
  if(ret==0x5845cu)track=1;
  else if(ret==0x1024u)track=2;
  if(track){unsigned expected=track==1?0x06e8u:0x000au;
   if((c->a[0]&0xffffffu)!=0xff0000u+expected||(c->a[6]&0xffffffu)!=0xff8000u){zt_r310_cancel(g);track=0;}
   else memcpy(key,c->ram+expected,9);
  }
 }
 original(c);
 if(!track)return;
 if(c->fault||c->a[7]!=sp+4u||(uint16_t)c->d[7]!=0||memcmp(key,g->key,9)){zt_r310_cancel(g);return;}
 if(track==1){
  if(g->phase!=ZT_R310_SELECTED&&g->phase!=ZT_R310_MENU_ACCEPTED){zt_r310_cancel(g);return;}
  memcpy(g->decoded,c->ram+0x28ec,17);g->phase=ZT_R310_MENU_ACCEPTED;
 }else{
  if(g->phase!=ZT_R310_CAMPAIGN_ENTERED||memcmp(g->decoded,c->ram+0x28ec,17)){zt_r310_cancel(g);return;}
  g->phase=ZT_R310_READY;
 }
}
int zt_r310_take(struct zt_r310_gate *g,ZTCpu *c,struct zt_native_bank *out){
 if(!g||!c||!out||g->cpu!=c||g->phase!=ZT_R310_READY||c->fault||c->in_irq)return -1;
 *out=g->bank;zt_r310_cancel(g);return 0;
}
