#include "zt_inventory_live_r304.h"
#include <string.h>
static int valid(const struct zt_native_bank *b,ZTCpu*c,void (*fn)(ZTCpu*),void (*draw)(ZTCpu*)){return b&&c&&c->ram&&c->rom&&!c->fault&&!c->in_irq&&fn&&draw&&(c->a[6]&0xffffffu)==0xff8000u;}
static void record_bank(ZTInventoryFaultR322 *t,const struct zt_native_bank *b){
 if(!t||!b)return;
 t->cursor_first=b->bank.cursor.first;t->cursor_selected=b->bank.cursor.selected;
 t->reserved=b->bank.reserved;t->active_mask=b->active_mask;
 for(unsigned i=0;i<15;i++){t->kind[i]=b->bank.items[i].kind;t->amount[i]=b->bank.items[i].amount;t->status[i]=b->bank.items[i].status;}
 memcpy(t->mapping,b->view.view.logical,5);
}
static int result(ZTInventoryFaultR322 *t,ZTCpu *c,unsigned stage,int rc){
 if(t){t->stage=stage;t->result=rc;if(c){t->sp_after=c->a[7];t->pc_after=c->last_pc;if(c->ram)memcpy(t->after,c->ram+0x1036,50);}}
 return rc;
}
int zt_r322_live_cycle(struct zt_native_bank *b,ZTCpu*c,int dir,void (*cycle)(ZTCpu*),void (*draw)(ZTCpu*),ZTInventoryFaultR322 *t){
 if(t){memset(t,0,sizeof *t);t->direction=dir;record_bank(t,b);if(c){t->sp_before=c->a[7];t->pc_before=c->last_pc;if(c->ram)memcpy(t->before,c->ram+0x1036,50);}}
 if(!valid(b,c,cycle,draw)||(dir!=1&&dir!=-1))return result(t,c,ZT_INV_CYCLE_ENTRY,-1);
 int sync=zt_native_sync(b,c->ram,65536);if(sync){if(t)t->sync_result=sync;return result(t,c,ZT_INV_CYCLE_PRE_SYNC,-2);}
 struct zt_scroll_view old=b->view.view;uint8_t select[5];memcpy(select,c->ram+0x104a,5);uint32_t sp=c->a[7];
 /* Original sound, timing and register effects. Restore the native order before
  * reconciling any real writes made while the original routine was running. */
 cycle(c);if(t)memcpy(t->original_return,c->ram+0x1036,50);memcpy(c->ram+0x104a,select,5);
 if(c->fault)return result(t,c,ZT_INV_CYCLE_ORIGINAL,-3);
 if(c->a[7]!=sp+4u)return result(t,c,ZT_INV_CYCLE_STACK,-4);
 struct zt_native_bank next=*b;
 sync=zt_native_sync(&next,c->ram,65536);if(sync){if(t)t->sync_result=sync;return result(t,c,ZT_INV_CYCLE_POST_SYNC,-5);}
 if(zt_scroll_step(&next.bank.cursor,dir))return result(t,c,ZT_INV_CYCLE_STEP,-6);
#ifdef ZT_R312_CANDIDATE
 next.bank.cursor.first=(uint8_t)((next.bank.cursor.selected+13u)%15u);
#endif
 if(zt_native_publish(&next,c->ram,65536,c->rom,c->rom_len))return result(t,c,ZT_INV_CYCLE_PUBLISH,-7);
 *b=next;
 if(zt_r304_hud_redraw(c,zt_r304_hud_dirty(&old,&b->view.view),draw))return result(t,c,ZT_INV_CYCLE_HUD,-8);
 return result(t,c,ZT_INV_CYCLE_COMPLETE,0);
}
int zt_r304_live_cycle(struct zt_native_bank *b,ZTCpu*c,int dir,void (*cycle)(ZTCpu*),void (*draw)(ZTCpu*)){
 return zt_r322_live_cycle(b,c,dir,cycle,draw,NULL);
}
int zt_r304_live_item(struct zt_native_bank*b,ZTCpu*c,unsigned k,int pickup,void (*item)(ZTCpu*),void (*draw)(ZTCpu*)){
 if(!valid(b,c,item,draw))return -1;
 struct zt_native_tx tx;int rc=zt_native_begin(b,&tx,c->ram,65536,k,pickup);if(rc)return rc<0?-1:1;
 uint32_t sp=c->a[7];item(c);int success=!c->fault&&c->a[7]==sp+4u&&(!pickup||(uint16_t)c->d[7]==0);
 unsigned scratch=tx.slot;struct zt_scroll_view old=tx.before.view.view;
 int finish=zt_native_finish(b,&tx,c->ram,65536,c->rom,c->rom_len,success);
 if(c->fault||c->a[7]!=sp+4u||finish<0)return -1;
 /* Native scratch drawing may have overwritten a different logical icon.
  * Redraw that physical cell even if logical contents didn't change. */
 if(zt_r304_hud_redraw(c,(1u<<scratch)|zt_r304_hud_dirty(&old,&b->view.view),draw))return -1;
 return 0; /* Original D7/flags preserved; handled even if pickup refused. */
}
