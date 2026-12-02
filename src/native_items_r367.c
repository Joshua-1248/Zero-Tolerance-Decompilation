/* Host-side inventory actions. Only executed by the game worker at $1442.
 * Retail pickup/palette/display routines remain authoritative. */
#include "native_items_r367.h"
#include "native_game_r158.h"
#include "zt_inventory_hooks_r308.h"
#include <stdio.h>
#include <string.h>
extern void zt_r305_test_pickup(ZTCpu *);
extern const struct zt_r305_hooks *zt_r311_current(ZTCpu *);
extern void zt_r367_palette(ZTCpu *),zt_r367_light_refresh(ZTCpu *);
static unsigned passive_index(unsigned k){return k==9?0:k==6?1:k==1?2:k==3?3:k==5?4:5;}
static unsigned own(ZTCpu *c,unsigned k){
 const struct zt_r305_hooks *h=zt_r311_current(c);
 if(h&&!h->retired&&!h->suspended){for(unsigned i=0;i<15;i++)if(h->bank.bank.items[i].kind==k&&h->bank.bank.items[i].amount)return 1;return 0;}
 for(unsigned i=0;i<5;i++)if(RD16(c,0xff1036+4*i)==k&&RD16(c,0xff1038+4*i))return 1;
 return 0;
}
static void snapshot(ZTR158Game *g){
 ZTCpu*c=&g->cpu;g->r367_owned=g->r367_active=0;
 for(unsigned k=1;k<=14;k++)if(own(c,k)){g->r367_owned|=1u<<k;unsigned i=passive_index(k);if(i<5&&RD16(c,0xff105eu+2*i)<0x8000)g->r367_active|=1u<<k;}
}
int zt_r367_request(ZTR158Game*g,unsigned op,unsigned k){
 if(!g||!g->thread_started||op<1||op>ZT_R368_TOGGLE_SELECTED||(op==ZT_R367_GRANT&&(k<1||k>14))||(op==ZT_R367_TOGGLE&&!zt_r368_toggleable(k))||(op==ZT_R368_TOGGLE_SELECTED&&k!=0))return -1;
 pthread_mutex_lock(&g->lock);
 if(g->state!=ZT_R158_AT_VBLANK||g->r367_request||!g->r315_real_campaign||!zt_r164_in_gameplay(g)||(op==ZT_R367_ALL&&!g->r311_inventory_requested)){
 pthread_mutex_unlock(&g->lock);return -1;}
 g->r367_request=op;g->r367_kind=k;g->r367_result=0;
 pthread_mutex_unlock(&g->lock);return 0;
}
struct regs {uint32_t d[8],a[8],pc;unsigned x,n,z,v,cf;};
static void save_regs(ZTCpu*c,struct regs*r){memcpy(r->d,c->d,sizeof r->d);memcpy(r->a,c->a,sizeof r->a);r->pc=c->last_pc;r->x=c->x;r->n=c->n;r->z=c->z;r->v=c->v;r->cf=c->cf;}
static void restore_regs(ZTCpu*c,const struct regs*r){memcpy(c->d,r->d,sizeof r->d);memcpy(c->a,r->a,sizeof r->a);c->last_pc=r->pc;c->x=r->x;c->n=r->n;c->z=r->z;c->v=r->v;c->cf=r->cf;}
static int grant(ZTCpu*c,unsigned k){
 struct regs r;save_regs(c,&r);unsigned incoming=RD16(c,0xff1034);unsigned cap=RD16(c,0x11240+2*k);
 /* Retail capped repeat pickup. 99 rounds or the item's actual capacity. */
 WR16(c,0xff1034,cap);c->d[0]=k;PUSH32(c,r.pc);zt_r305_test_pickup(c);
 if(c->fault||c->a[7]!=r.a[7]){if(!c->fault)FAULT(c,c->last_pc,0x36700001u);return -1;}
 int rc=(uint16_t)c->d[7]&&!own(c,k)?-1:0;
 WR16(c,0xff1034,incoming);restore_regs(c,&r);return rc;
}
int zt_r367_toggle_cpu(ZTCpu*c,unsigned k){
 if(!zt_r368_toggleable(k)||!own(c,k))return -1;
 unsigned i=passive_index(k),off=0xff105eu+2*i,old=RD16(c,off),slot=5;
 const struct zt_r305_hooks *h=zt_r311_current(c);
 if(old&0x8000){for(unsigned j=0;j<5;j++)if(RD16(c,0xff1036+4*j)==k){slot=j;break;}if(slot==5&&!h)return -1;}
 struct regs r;save_regs(c,&r);unsigned mode=RD16(c,0xff0eb2);
 WR16(c,off,(old&0x8000)?slot:0xffff);
 if(k==6||k==9){
  /* Same palette restoration as $112F2/$11300, then original $1D46.
   * NV takes precedence over flashlight exactly as in retail. */
  if(k==9&&!(old&0x8000)){c->d[0]=63;c->a[0]=RD16(c,0xff271a)?0x21f2:0x20f2;PUSH32(c,r.pc);zt_r367_palette(c);if(c->fault)return -1;}
  WR16(c,0xff0eb2,0xffff);c->d[0]=mode;PUSH32(c,r.pc);zt_r367_light_refresh(c);
  if(c->fault||c->a[7]!=r.a[7]){if(!c->fault)FAULT(c,c->last_pc,0x36700002u);return -1;}
 }
 if(h&&zt_native_sync(&((struct zt_r305_hooks*)h)->bank,c->ram,65536)){FAULT(c,c->last_pc,0x36700003u);return -1;}
 restore_regs(c,&r);return 0;
}
void zt_r367_service(ZTR158Game*g){
 ZTCpu*c=&g->cpu;if(!g->r315_real_campaign||c->in_irq||c->fault||g->quit||RD16(c,0xff0de2)){g->r367_owned=g->r367_active=0;if(g->r367_request){g->r367_request=0;g->r367_result=ZT_R367_REFUSED;}return;}
 snapshot(g);unsigned op=g->r367_request,k=g->r367_kind;if(!op)return;
 const struct zt_r305_hooks*h=zt_r311_current(c);
 if(g->r311_inventory_requested&&(!h||h->retired||h->suspended||h->depth))return;
 /* Execute one grant per loop, leaving all ordinary timing and VBlank handoffs active. */
 int rc=0;
 if(op==ZT_R367_ALL){if(!h)rc=-1;else{while(k<15&&!zt_r367_weapon(k))k++;if(k<15){rc=grant(c,k);g->r367_kind=k+1;if(!rc&&k<14){snapshot(g);return;}}}}
 else if(op==ZT_R367_GRANT)rc=grant(c,k);
 else {
  /* $FF104A selects the projected physical slot in both inventory modes.
   * Resolve at the worker's safe main-loop head, not from the HUD snapshot. */
  if(op==ZT_R368_TOGGLE_SELECTED){unsigned slot=RD8(c,0xff104a);k=slot<5?RD16(c,0xff1036+4*slot):0;}
  rc=zt_r367_toggle_cpu(c,k);
 }
 g->r367_request=0;g->r367_result=rc?ZT_R367_REFUSED:ZT_R367_OK;snapshot(g);
 fprintf(stderr,"R367 inventory action %u kind %u: %s\n",op,k,rc?"refused (not owned or inventory full)":"applied");
}
static int enabled(ZTCpu*c){ZTR158Game*g=c?c->user:NULL;return g&&c==&g->cpu&&g->cheats.infinite_items&&g->r315_real_campaign&&!c->in_irq&&!c->fault;}
int zt_r367_skip_debit(ZTCpu*c,unsigned op){
 /* The shared whole-unit debit deletes the selected slot at <=1 unit.
  * Bypass that debit for a fueled flamethrower under Infinite Ammo,
  * just as R367 does for selected consumables under Infinite Item Usage. */
 ZTR158Game*g=c?c->user:NULL;
 if(op==23&&g&&c==&g->cpu&&g->cheats.infinite_ammo&&g->r315_real_campaign&&!c->in_irq&&!c->fault){
  unsigned p=RD8(c,0xff104a);
  if(p<5&&RD16(c,0xff1036+4*p)==13&&RD16(c,0xff1038+4*p)){c->a[7]+=4;return 1;}
 }
 if(!enabled(c))return 0;
 unsigned k=op==17?1:op;
 if(op==23){unsigned p=RD8(c,0xff104a);if(p>=5)return 0;k=RD16(c,0xff1036+4*p);if(k!=2&&k!=4&&k!=7)return 0;}
 else if(op!=17&&op!=9&&op!=6&&op!=3&&op!=5)return 0;
 if(!own(c,k))return 0;
 /* This is a cheat: bypass the debit routine, not its caller's action. */
 c->a[7]+=4;return 1;
}
void zt_r367_fractional_protect(ZTCpu*c){
 ZTR158Game*g=c?c->user:NULL;
 if(!g||c!=&g->cpu||!g->r315_real_campaign||c->in_irq||c->fault)return;
 unsigned p=RD8(c,0xff104a);
 if(p>=5)return;
 unsigned k=RD16(c,0xff1036+4*p);
 /* Both weapons and equipment use these original quarter-unit paths.
  * Keep their cheats independent; positive fuel may fire indefinitely,
  * but an empty or unowned weapon is not granted fuel by the cheat. */
 if(((k==4&&g->cheats.infinite_items)||(k==13&&g->cheats.infinite_ammo))&&RD16(c,0xff1038+4*p)){c->cf=0;c->z=0;}
}
