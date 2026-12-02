#include "zt_inventory_hooks_r305.h"
#include "native_game_r158.h"
#include <string.h>
/* Diagnostic only: scoped to the game thread, never registered in production. */
static _Thread_local struct zt_r305_hooks *live;
int zt_r305_attach(struct zt_r305_hooks *h,ZTCpu*c,void (*draw)(ZTCpu*)){
 if(!h||!c||live||c->fault||c->in_irq)return -1;
 memset(h,0,sizeof *h);h->cpu=c;h->direction=1;
 if(zt_native_import(&h->bank,c->ram,65536,c->rom,c->rom_len)||zt_native_publish(&h->bank,c->ram,65536,c->rom,c->rom_len)||zt_r304_hud_redraw(c,31,draw))return -1;
 live=h;return 0;
}
int zt_r305_previous(ZTCpu*c){
 if(!live||live->cpu!=c||live->depth)return 0;
 ZTR158Game*g=c->user;
 if(!g||!g->modern_motion.enabled||!g->modern_previous_pending||RD16(c,0xff0de2))return 0;
 g->modern_previous_pending=0;live->direction=-1;return 1;
}
void zt_r305_dispatch(ZTCpu*c,unsigned op,void (*fn)(ZTCpu*),void (*draw)(ZTCpu*)){
 struct zt_r305_hooks*h=live;
 if(!h||h->cpu!=c){fn(c);return;}
 if(op==21||op==22){FAULT(c,c->last_pc,0x30500000u|op);return;}
 if(h->depth){FAULT(c,c->last_pc,0x30510000u|op);return;}
 h->depth++;
 int rc=0;
 if(op==0){int dir=h->direction;h->direction=1;rc=zt_r304_live_cycle(&h->bank,c,dir,fn,draw);if(!rc){if(dir==1)h->next++;else h->previous++;}}
 else if(op==20){uint32_t a=c->a[2];fn(c);uint32_t n=c->a[2]-a;unsigned o=a&65535u;if(!c->fault&&(a&0xff0000u)==0xff0000u&&n<=40&&!(n%8)&&o<=65536-n)rc=zt_r304_hud_order(c->ram+o,n/8);else rc=-1;if(!rc)h->sat++;}
 else {unsigned kind=op==1?(uint16_t)c->d[0]:op==17?1:op;rc=zt_r304_live_item(&h->bank,c,kind,op==1,fn,draw);if(!rc){if(op==1)h->pickup++;else h->debit++;}}
 h->depth--;
 if(rc)FAULT(c,c->last_pc,0x30520000u|op);
}
