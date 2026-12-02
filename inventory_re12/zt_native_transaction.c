#include "zt_native_transaction.h"
#include <string.h>
#define SLOTS 0x1036u
#define SELECT 0x104au
#define COUNT 0x104fu
#define STATUS 0x1052u
#define PASSIVE 0x105eu
#define END 0x1068u
/* Sign-only native gates accept a nonnegative hidden marker. NEVER enter an
 * original debit routine until it is replaced by a real index 0..4. */
#define HIDDEN 5u
static const uint8_t kinds[]={9,6,1,3,5};
static uint16_t rd(const uint8_t *p){return (uint16_t)((unsigned)p[0]<<8|p[1]);}
static void wr(uint8_t *p,unsigned n){p[0]=(uint8_t)(n>>8);p[1]=(uint8_t)n;}
static unsigned find(const struct zt_bank *b,unsigned k){for(unsigned i=0;i<15;i++)if(b->items[i].kind==k)return i;return 15;}
static unsigned phys(const struct zt_snapshot *s,unsigned id){for(unsigned i=0;i<5;i++)if(s->view.logical[i]==id)return i;return HIDDEN;}
static void put(uint8_t *r,unsigned i,struct zt_scroll_item item){wr(r+SLOTS+4*i,item.kind);wr(r+SLOTS+4*i+2,item.amount);r[STATUS+i]=item.status;}
static struct zt_scroll_item get(const uint8_t *r,unsigned i){unsigned k=rd(r+SLOTS+4*i);return (struct zt_scroll_item){(uint16_t)k,k?rd(r+SLOTS+4*i+2):0,r[STATUS+i]};}
static unsigned passive_mask(const uint8_t *r){unsigned m=0;for(unsigned i=0;i<5;i++)if(!(rd(r+PASSIVE+2*i)&0x8000u))m|=1u<<i;return m;}
static void indices(const struct zt_native_bank *b,uint8_t *r){for(unsigned i=0;i<5;i++){unsigned id=find(&b->bank,kinds[i]);wr(r+PASSIVE+2*i,(id==15||!(b->active_mask&(1u<<i)))?0xffffu:phys(&b->view,id));}}
int zt_native_import(struct zt_native_bank *b,const uint8_t *r,size_t n,const uint8_t *rom,size_t rn){
    if(!b||!r||n<END)return -1;
    struct zt_native_bank t={0};if(zt_bank_import(&t.bank,r,n))return -1;
    uint8_t tmp[END];memcpy(tmp,r,END);if(zt_bank_project(&t.bank,tmp,END,rom,rn,&t.view))return -1;
    t.active_mask=(uint8_t)passive_mask(r);for(unsigned i=0;i<5;i++)if((t.active_mask&(1u<<i))&&find(&t.bank,kinds[i])==15)return -1;
    *b=t;return 0;
}
int zt_native_publish(struct zt_native_bank *b,uint8_t *r,size_t n,const uint8_t *rom,size_t rn){
    if(!b||!r||n<END)return -1;
    if(zt_bank_project(&b->bank,r,n,rom,rn,&b->view))return -1;
    indices(b,r);return 0;
}
int zt_native_sync(struct zt_native_bank *b,const uint8_t *r,size_t n){
    if(!b||!r||n<END)return ZT_SYNC_BAD_ARGUMENT;
    /* Derive a canonical projection before using any cached logical index.
     * A stale or corrupt map must never index outside the 15-slot bank. */
    struct zt_scroll_view canonical;
    if(zt_scroll_project(&b->bank.cursor,b->bank.items,b->bank.reserved,&canonical))return ZT_SYNC_BAD_BANK;
    if(canonical.selected_physical!=b->view.view.selected_physical||
       memcmp(canonical.logical,b->view.view.logical,5))return ZT_SYNC_BAD_MAPPING;
    if(r[SELECT]!=canonical.selected_physical)return ZT_SYNC_BAD_SELECTION;
    unsigned seen=0;
    for(unsigned i=0;i<5;i++){unsigned x=r[SELECT+i];if(x>=5||(seen&(1u<<x)))return ZT_SYNC_BAD_PERMUTATION;seen|=1u<<x;}
    struct zt_native_bank t=*b;unsigned count=0;
    for(unsigned p=0;p<5;p++){unsigned l=canonical.logical[p];struct zt_scroll_item x=get(r,p);if(x.kind&&x.kind!=t.bank.items[l].kind)return ZT_SYNC_KIND_CHANGED;t.bank.items[l]=x;count+=x.kind!=0;}
    if(count!=r[COUNT])return ZT_SYNC_BAD_COUNT;
    if(zt_scroll_project(&t.bank.cursor,t.bank.items,t.bank.reserved,&t.view.view))return ZT_SYNC_BAD_RESULT;
    t.active_mask=(uint8_t)passive_mask(r);*b=t;return 0;
}
int zt_native_cycle(struct zt_native_bank *b,int direction,uint8_t *r,size_t n,const uint8_t *rom,size_t rn){
    if(!b)return -1;
    struct zt_native_bank t=*b;if(zt_native_sync(&t,r,n)||zt_scroll_step(&t.bank.cursor,direction))return -1;
#ifdef ZT_R312_CANDIDATE
    /* The retail inventory is a centered carousel: every selection moves
     * exactly one item through the middle, including empty slots. */
    t.bank.cursor.first=(uint8_t)((t.bank.cursor.selected+13u)%15u);
#endif
    if(zt_native_publish(&t,r,n,rom,rn))return -1;
    *b=t;return 0;
}
int zt_native_begin(struct zt_native_bank *b,struct zt_native_tx *tx,uint8_t *r,size_t n,unsigned kind,int pickup){
    if(!b||!tx||!r||n<END||kind<1||kind>14||(pickup!=0&&pickup!=1))return -1;
    struct zt_native_bank t=*b;if(zt_native_sync(&t,r,n))return -1;
    unsigned l=find(&t.bank,kind),p=HIDDEN;
    if(l==15){if(!pickup)return 1;for(l=0;l<15;l++)if(l!=t.bank.reserved&&!t.bank.items[l].kind)break;if(l==15)return 1;}
    else p=phys(&t.view,l);
    if(!pickup){unsigned i=0;while(i<5&&kinds[i]!=kind)i++;if(i==5)return -1;if(!(t.active_mask&(1u<<i)))return 1;}
    if(p==HIDDEN){
        if(pickup&&!t.bank.items[l].kind){for(p=0;p<5;p++)if(!get(r,p).kind)break;}
        if(p>=5)p=(t.view.view.selected_physical+1u)%5u;
    }
    /* A new pickup goes into the first empty native slot. If there is an
     * earlier hole, use that as scratch and map the result to the intended
     * logical slot. Never consume the reserved fists slot in the bank. */
    if(pickup&&!t.bank.items[l].kind)for(unsigned j=0;j<p;j++)if(!get(r,j).kind){p=j;break;}
    *tx=(struct zt_native_tx){.before=t,.slot=(uint8_t)p,.logical=(uint8_t)l,.kind=(uint8_t)kind,.pickup=(uint8_t)pickup,.open=1};
    memcpy(tx->raw,r+SLOTS,sizeof tx->raw);put(r,p,t.bank.items[l]);
    unsigned count=0;for(unsigned j=0;j<5;j++)count+=get(r,j).kind!=0;r[COUNT]=(uint8_t)count;
    for(unsigned i=0;i<5;i++){
        if(!(t.active_mask&(1u<<i)))continue;
        unsigned id=find(&t.bank,kinds[i]),idx=phys(&t.view,id);
        if(kinds[i]==kind)idx=p;
        else if(idx==p&&id!=l)idx=HIDDEN;
        wr(r+PASSIVE+2*i,idx);
    }
    *b=t;return 0;
}
int zt_native_finish(struct zt_native_bank *b,struct zt_native_tx *tx,uint8_t *r,size_t n,const uint8_t *rom,size_t rn,int success){
    if(!b||!tx||!tx->open||!r||n<END)return -1;
    struct zt_native_bank t=tx->before;struct zt_scroll_item x=get(r,tx->slot);unsigned m=passive_mask(r);
    int ok=success&&(x.kind==tx->kind||(!tx->pickup&&!x.kind));
    /* Restore only inventory-owned bytes, never animation/screen fields. */
    memcpy(r+SLOTS,tx->raw,COUNT-SLOTS+1u);
    r[0x1051u]=tx->raw[0x1051u-SLOTS];
    memcpy(r+STATUS,tx->raw+STATUS-SLOTS,5u);
    memcpy(r+PASSIVE,tx->raw+PASSIVE-SLOTS,10u);tx->open=0;
    if(ok){t.bank.items[tx->logical]=x;t.active_mask=(uint8_t)m;}
    if(zt_native_publish(&t,r,n,rom,rn))return -1;
    *b=t;return ok?0:1;
}
