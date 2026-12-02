#include "zt_inventory_restore_r317.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static _Thread_local struct zt_r310_gate gate;
static _Thread_local unsigned attempted;
/* Retail $FC0 decodes before roster selection; $E10 authorizes restoration. */
static _Thread_local unsigned roster_decoded, campaign_authorized;
static unsigned eligible(ZTCpu *c){ZTR158Game *g=c->user;return g&&g->boot_mode&&g->r311_inventory_requested&&!c->fault&&!c->in_irq;}
void zt_r317_decode_hook(ZTCpu *c,void (*original)(ZTCpu *)){
 const char *path=getenv("ZT_INVENTORY_CONTINUATION_LOAD");
 if(!path||!*path||!eligible(c)){zt_r310_cancel(&gate);roster_decoded=campaign_authorized=0;original(c);return;}
 unsigned sp=c->a[7];
 if(!attempted&&c->ram&&sp>=0xff0000u&&sp<=0xfffffcu&&!(sp&1u)&&c->a[0]==0xff06e8u&&RD32(c,sp)==0x5845cu){
  attempted=1;
  if(zt_r310_select(&gate,c,path,c->ram+0x06e8u))fprintf(stderr,"Extended Inventory: companion rejected; retail password remains available.\n");
 }
 /* A second decoder call at $1024 occurs inside $FC0, before $E10.
  * Use the gate's validated decode path, but withhold final authorization
  * until the actual campaign entry confirms the same key. */
 unsigned roster_call=c->ram&&sp>=0xff0000u&&sp<=0xfffffcu&&!(sp&1u)&&c->a[0]==0xff000au&&RD32(c,sp)==0x1024u;
 if(roster_call&&gate.phase==ZT_R310_MENU_ACCEPTED){
  zt_r310_campaign_entry(&gate,c);
  zt_r310_decode_call(&gate,c,original);
  roster_decoded=gate.phase==ZT_R310_READY;campaign_authorized=0;return;
 }
 zt_r310_decode_call(&gate,c,original);
}
void zt_r317_campaign_entry(ZTCpu *c){
 if(eligible(c)&&roster_decoded&&gate.phase==ZT_R310_READY&&gate.cpu==c&&c->ram&&!memcmp(gate.key,c->ram+0xa,9)){
  campaign_authorized=1;roster_decoded=0;return;
 }
 zt_r310_cancel(&gate);roster_decoded=campaign_authorized=0;
}
int zt_r317_take(ZTCpu *c,struct zt_native_bank *out){if(!eligible(c)||!campaign_authorized)return -1;campaign_authorized=0;return zt_r310_take(&gate,c,out);}
int zt_r317_compatible(const struct zt_native_bank *saved,const struct zt_native_bank *native){
 struct zt_scroll_view v;
 if(!saved||!native||saved->bank.reserved!=14||zt_scroll_project(&saved->bank.cursor,saved->bank.items,14,&v)||v.selected_physical!=2)return -1;
 /* The retail pickup path activates passive equipment; reject transiently
  * suppressed records rather than restoring a mismatched lighting state. */
 static const unsigned passive[]={9,6,1,3,5};unsigned mask=0;
 for(unsigned i=0;i<15;i++)for(unsigned p=0;p<5;p++)if(saved->bank.items[i].kind==passive[p])mask|=1u<<p;
 if(saved->active_mask!=mask)return -1;
 for(unsigned i=0;i<15;i++)if(native->bank.items[i].kind){unsigned j=0;while(j<15&&saved->bank.items[j].kind!=native->bank.items[i].kind)j++;if(j==15)return -1;}
 return 0;
}
