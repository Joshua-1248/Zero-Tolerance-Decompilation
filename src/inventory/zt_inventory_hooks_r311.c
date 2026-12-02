#include "zt_inventory_hooks_r308.h"
#include "native_game_r158.h"
#include <string.h>
/* Candidate: automatic campaign-entry attachment on the original game thread. */
static _Thread_local struct zt_r305_hooks *live;
static _Thread_local struct zt_r305_hooks automatic_bank;
static void display(ZTCpu*c,unsigned n){ ZTR158Game*g=c->user; if(g)g->r311_inventory_display=n; }
const struct zt_r305_hooks *zt_r311_current(ZTCpu*c){return live&&live->cpu==c?live:NULL;}

int zt_r305_attach(struct zt_r305_hooks *h,ZTCpu*c,void (*draw)(ZTCpu*)){
 if(!h||!c||live||c->fault||c->in_irq)return -1;
 memset(h,0,sizeof *h);h->cpu=c;h->direction=1;
 if(zt_native_import(&h->bank,c->ram,65536,c->rom,c->rom_len)||zt_native_publish(&h->bank,c->ram,65536,c->rom,c->rom_len)||zt_r304_hud_redraw(c,31,draw))return -1;
 live=h;return 0;
}
int zt_r305_previous(ZTCpu*c){
 if(!live||live->cpu!=c||live->depth||live->suspended||live->retired)return 0;
 ZTR158Game*g=c->user;
 if(!g||!g->modern_motion.enabled||!g->modern_previous_pending||RD16(c,0xff0de2))return 0;
 g->modern_previous_pending=0;live->direction=-1;return 1;
}
void zt_r305_dispatch(ZTCpu*c,unsigned op,void (*fn)(ZTCpu*),void (*draw)(ZTCpu*)){
 struct zt_r305_hooks*h=live;
 if(!h||h->cpu!=c||h->retired){fn(c);return;}
 if(h->suspended){fn(c);return;}
 if(op==21||op==22){FAULT(c,c->last_pc,0x30500000u|op);return;}
 if(h->depth){FAULT(c,c->last_pc,0x30510000u|op);return;}
 display(c,0);h->depth++;
 int rc=0;
 if(op==0){int dir=h->direction;h->direction=1;rc=zt_r304_live_cycle(&h->bank,c,dir,fn,draw);if(!rc){if(dir==1)h->next++;else h->previous++;}}
 else if(op==20){uint32_t a=c->a[2];fn(c);uint32_t n=c->a[2]-a;unsigned o=a&65535u;if(!c->fault&&(a&0xff0000u)==0xff0000u&&n<=40&&!(n%8)&&o<=65536-n)rc=zt_r304_hud_order(c->ram+o,n/8);else rc=-1;if(!rc)h->sat++;}
 else {unsigned kind=op==1?(uint16_t)c->d[0]:op==17?1:op;rc=zt_r304_live_item(&h->bank,c,kind,op==1,fn,draw);if(!rc){if(op==1)h->pickup++;else h->debit++;}}
 h->depth--;
 if(!rc&&!c->fault)display(c,1u+h->bank.view.view.selected_physical);
 if(rc)FAULT(c,c->last_pc,0x30520000u|op);
}
/* Explicit original world transition: $1AB8 export, $13D6 restore, before scripted grants. */
static void export_bank(ZTCpu*c,unsigned death){
 struct zt_r305_hooks*h=live;
 if(!h||h->cpu!=c||h->retired)return;
 if(h->depth||h->suspended||zt_native_sync(&h->bank,c->ram,65536)){FAULT(c,c->last_pc,0x30600001u);return;}
 h->saved=h->bank;h->owner=RD16(c,0xff1030);h->world=RD16(c,0xff271c);
 display(c,0);h->death=death;h->suspended=1;h->exports++;
}
void zt_r306_export(ZTCpu*c){export_bank(c,0);}
void zt_r307_death_export(ZTCpu*c){export_bank(c,1);}
void zt_r306_restore(ZTCpu*c,void (*pickup)(ZTCpu*),void (*draw)(ZTCpu*)){
 struct zt_r305_hooks*h=live;
 if(!h||h->cpu!=c||!h->suspended)return;
 unsigned successor=RD16(c,0xff1030);
 if(h->depth||successor>=5||h->owner>=5||(!h->death&&h->owner!=successor)||(h->death&&(h->owner==successor||RD8(c,0xff28ec+h->owner)||!RD8(c,0xff28ec+successor)))||h->world!=RD16(c,0xff271c)||zt_native_import(&h->bank,c->ram,65536,c->rom,c->rom_len))goto fail;
 uint32_t d[8],a[8];memcpy(d,c->d,sizeof d);memcpy(a,c->a,sizeof a);
 unsigned x=c->x,n=c->n,z=c->z,v=c->v,cf=c->cf,pc=c->last_pc,in=RD16(c,0xff1034);
 /* Native restored visible items; replay missing kinds so equipment effects initialize. */
 h->suspended=0;
 if(zt_native_publish(&h->bank,c->ram,65536,c->rom,c->rom_len))goto fail;
 for(unsigned i=0;i<15;i++){
  struct zt_scroll_item item=h->saved.bank.items[i];if(!item.kind)continue;
  unsigned j;for(j=0;j<15&&h->bank.bank.items[j].kind!=item.kind;j++){}
  if(j<15)continue;
  WR16(c,0xff1034,item.amount);c->d[0]=item.kind;PUSH32(c,pc);pickup(c);
  if(c->fault||c->a[7]!=a[7]||(uint16_t)c->d[7])goto fail;
 }
 for(unsigned i=0;i<15;i++){
  unsigned k=h->bank.bank.items[i].kind;if(!k)continue;
  unsigned j;for(j=0;j<15&&h->saved.bank.items[j].kind!=k;j++){}
  if(j==15)goto fail;
 }
 h->saved.active_mask=h->bank.active_mask;
 for(unsigned i=0;i<15;i++)h->saved.bank.items[i].status=0;
 h->bank=h->saved;
 if(zt_native_publish(&h->bank,c->ram,65536,c->rom,c->rom_len)||zt_r304_hud_redraw(c,31,draw))goto fail;
 WR16(c,0xff1034,in);memcpy(c->d,d,sizeof d);memcpy(c->a,a,sizeof a);c->x=x;c->n=n;c->z=z;c->v=v;c->cf=cf;c->last_pc=pc;
 display(c,1u+h->bank.view.view.selected_physical);h->restored=h->bank;h->restores++;h->successor=successor;if(h->death)h->deaths++;h->death=0;return;
fail:
 FAULT(c,c->last_pc,0x30600002u);
}

/* Last survivor branch $19D8: discard old campaign state. */
void zt_r308_gameover(ZTCpu*c){
 struct zt_r305_hooks*h=live;
 if(!h||h->cpu!=c||h->retired)return;
 if(h->depth||h->suspended){FAULT(c,c->last_pc,0x30800001u);return;}
 display(c,0);unsigned gameovers=h->gameovers+1,restarts=h->restarts;
 memset(h,0,sizeof *h);h->cpu=c;h->direction=1;h->retired=1;h->gameovers=gameovers;h->restarts=restarts;
}
/* $E10 is the actual menu-to-campaign call, unlike demo entry $E64. */
void zt_r308_campaign_entry(ZTCpu*c){
 ZTR158Game*g=c->user;
 if(!live&&g&&g->r311_inventory_requested&&g->boot_mode){
  memset(&automatic_bank,0,sizeof automatic_bank);automatic_bank.cpu=c;automatic_bank.retired=1;automatic_bank.direction=1;live=&automatic_bank;
 }
 if(live&&live->cpu==c&&live->retired)live->restart_armed=1;
}
/* Import after native initialization and scripted grants, before first loop. */
void zt_r308_loop(ZTCpu*c,void (*draw)(ZTCpu*)){
 struct zt_r305_hooks*h=live;
 if(!h||h->cpu!=c||!h->retired||!h->restart_armed)return;
 if(zt_native_import(&h->bank,c->ram,65536,c->rom,c->rom_len)){FAULT(c,c->last_pc,0x30800002u);return;}
 h->fresh=h->bank;
 if(zt_native_publish(&h->bank,c->ram,65536,c->rom,c->rom_len)||zt_r304_hud_redraw(c,31,draw)){FAULT(c,c->last_pc,0x30800003u);return;}
 h->retired=0;h->restart_armed=0;h->restarts++;display(c,1u+h->bank.view.view.selected_physical);
}
