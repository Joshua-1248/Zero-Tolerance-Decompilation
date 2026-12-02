#include "zt_inventory_adapter.h"
#define SLOTS 0x1036u
#define SELECT 0x104au
#define COUNT 0x104fu
#define ATTR 0x1051u
#define STATUS 0x1052u
#define RAM_MIN 0x1057u
#define DEFAULT 0x11222u
#define LIMIT 0x11240u
#define ATTR_TABLE 0x11c1cu
static uint16_t rd(const uint8_t *p){return (uint16_t)((unsigned)p[0]<<8|p[1]);}
static void wr(uint8_t *p,uint16_t v){p[0]=(uint8_t)(v>>8);p[1]=(uint8_t)v;}
static int view(const struct zt_bank *b,struct zt_scroll_view *v){return b?zt_scroll_project(&b->cursor,b->items,b->reserved,v):-1;}
static int permutation(const uint8_t *r){unsigned mask=0; for(unsigned i=0;i<5;i++){unsigned x=r[SELECT+i];if(x>=5||mask&(1u<<x))return 0;mask|=1u<<x;}return 1;}
int zt_bank_import(struct zt_bank *out,const uint8_t *r,size_t n){
    if(!out||!r||n<RAM_MIN||!permutation(r))return -1;
    struct zt_bank b={0};b.reserved=14;unsigned count=0;
    if(zt_scroll_init(&b.cursor,0,r[SELECT]))return -1;
    for(unsigned i=0;i<5;i++){b.items[i]=(struct zt_scroll_item){rd(r+SLOTS+4*i),rd(r+SLOTS+4*i+2),r[STATUS+i]};if(!b.items[i].kind)b.items[i].amount=0;count+=b.items[i].kind!=0;}
    struct zt_scroll_view v;if(count!=r[COUNT]||view(&b,&v))return -1;*out=b;return 0;
}
int zt_bank_project(const struct zt_bank *b,uint8_t *r,size_t n,const uint8_t *rom,size_t rn,struct zt_snapshot *out){
    struct zt_scroll_view v;if(!r||n<RAM_MIN||!rom||rn<ATTR_TABLE+15u||!out||view(b,&v))return -1;
    unsigned count=0;for(unsigned i=0;i<5;i++){wr(r+SLOTS+4*i,v.item[i].kind);wr(r+SLOTS+4*i+2,v.item[i].amount);r[STATUS+i]=v.item[i].status;r[SELECT+i]=(uint8_t)((v.selected_physical+i)%5);count+=v.item[i].kind!=0;}
    r[COUNT]=(uint8_t)count;r[ATTR]=rom[ATTR_TABLE+v.item[v.selected_physical].kind];*out=(struct zt_snapshot){v,r[ATTR]};return 0;
}
int zt_bank_reconcile(struct zt_bank *b,const struct zt_snapshot *s,const uint8_t *r,size_t n){
    struct zt_scroll_view v;if(!s||!r||n<RAM_MIN||view(b,&v)||!permutation(r)||r[SELECT]!=v.selected_physical||v.selected_physical!=s->view.selected_physical||v.fists_mask!=s->view.fists_mask)return -1;
    struct zt_bank tmp=*b;unsigned count=0;
    for(unsigned i=0;i<5;i++){struct zt_scroll_item old=v.item[i];struct zt_scroll_item snap=s->view.item[i];if(v.logical[i]!=s->view.logical[i]||old.kind!=snap.kind||old.amount!=snap.amount||old.status!=snap.status)return -1;
        uint16_t k=rd(r+SLOTS+4*i),q=rd(r+SLOTS+4*i+2);if(!k)q=0; if((k&&k!=old.kind)||q>old.amount)return -1;
        tmp.items[v.logical[i]]=(struct zt_scroll_item){k,q,r[STATUS+i]};count+=k!=0;
    }
    if(count!=r[COUNT]||view(&tmp,&v))return -1;
    *b=tmp;return 0;
}
int zt_bank_pickup(struct zt_bank *b,const uint8_t *rom,size_t rn,unsigned k,uint16_t incoming,int busy,unsigned *slot){
    struct zt_scroll_view v;if(!rom||rn<LIMIT+30||k<1||k>14||view(b,&v))return -1;
    unsigned i=0;while(i<15&&b->items[i].kind!=k)i++;int fresh=i==15;
    if(fresh){for(i=0;i<15;i++)if(i!=b->reserved&&!b->items[i].kind)break;if(i==15)return 1;}
    if(busy)return 2;
    uint16_t q=incoming?incoming:rd(rom+DEFAULT+2*k),lim=rd(rom+LIMIT+2*k);
    if(!fresh){if(b->items[i].amount==lim)return 1;q=(uint16_t)(b->items[i].amount+q);if(q>lim)q=lim;}
    b->items[i]=(struct zt_scroll_item){(uint16_t)k,q,3};if(slot)*slot=i;return 0;
}
int zt_bank_debit(struct zt_bank *b,unsigned k,int suppressed,struct zt_passive_plan *out){
    struct zt_scroll_view v;if(!out||view(b,&v)||k>14||suppressed<0||suppressed>1)return -1;
    struct zt_passive_request r={0};r.kind=(uint8_t)k;r.vest_suppressed=(uint8_t)suppressed;
    unsigned i;for(i=0;i<15;i++)if(b->items[i].kind==k&&k)break;
    if(i<15){r.owned=1;r.quantity=b->items[i].amount;}for(unsigned j=0;j<5;j++)r.page[j]=(uint8_t)v.item[j].kind;
    struct zt_passive_plan p=zt_passive_plan_debit(&r);if(p.route==ZT_ROUTE_INVALID)return -1;
    if(p.route==ZT_ROUTE_VISIBLE||p.route==ZT_ROUTE_OFF_PAGE){if(p.remove_item)b->items[i]=(struct zt_scroll_item){0};else b->items[i].amount=p.quantity_after;}
    *out=p;return 0;
}
