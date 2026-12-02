#include "zt_inventory_hud_r304.h"
#include <string.h>
static unsigned rd(const uint8_t *p){return (unsigned)p[0]*256u+p[1];}
static void wr(uint8_t *p,unsigned v){p[0]=(uint8_t)(v>>8);p[1]=(uint8_t)v;}
unsigned zt_r304_hud_dirty(const struct zt_scroll_view *old,const struct zt_scroll_view *next){
    if(!next)return 0;
    if(!old)return 31;
    unsigned m=0;
    for(unsigned i=0;i<5;i++)if(old->item[i].kind!=next->item[i].kind||old->item[i].amount!=next->item[i].amount)m|=1u<<i;
    return m;
}
/* Wait for the same original shared VDP flag as $10B00. While waiting the
 * normal scheduler still services raster events and VBlank. Limit protects
 * an invalid call site rather than spinning forever in a host hook. */
#ifndef ZT_R312_CANDIDATE
static int wait_flag(ZTCpu *c){
    for(unsigned i=0;i<16384;i++){
        if(c->fault)return -1;
        if(!RD16(c,0xff0002u))return 0;
        c->cycles+=22;
        if(c->raster_hook&&c->cycles>=c->raster_at)c->raster_hook(c);
        zt_cpu_poll_irq(c);
    }
    return -1;
}
#endif
int zt_r304_hud_redraw(ZTCpu *c,unsigned mask,void (*original)(ZTCpu *)){
    if(!c||!original||!c->ram||c->fault||c->in_irq||(c->a[6]&0xffffffu)!=0xff8000u||(mask&~31u))return -1;
    if(!mask)return 0;
#ifdef ZT_R312_CANDIDATE
    /* Host snapshot owns the remapped tiles. Do not interrupt the original
     * shared VDP port stream with a second synthetic upload. */
    return 0;
#else
    uint32_t d[8],a[8];memcpy(d,c->d,sizeof d);memcpy(a,c->a,sizeof a);
    unsigned x=c->x,n=c->n,z=c->z,v=c->v,cf=c->cf;uint32_t pc=c->last_pc;
    int rc=0;
    for(unsigned i=0;i<5;i++)if(mask&(1u<<i)){
        if(wait_flag(c)){rc=-1;break;}
        unsigned addr=0x9600u+512u*i;
        c->cycles+=28;WR32(c,0xc00004u,((0x4000u|(addr&0x3fffu))<<16)|(addr>>14));
        if(c->fault){rc=-1;break;}
        c->a[0]=0xff1036u+4*i;PUSH32(c,pc);original(c);
        if(c->fault||c->a[7]!=a[7]){rc=-1;break;}
    }
    if(!c->fault){memcpy(c->d,d,sizeof d);memcpy(c->a,a,sizeof a);c->x=x;c->n=n;c->z=z;c->v=v;c->cf=cf;c->last_pc=pc;}
    return rc;
#endif
}
int zt_r304_hud_order(uint8_t *r,unsigned count){
    static const unsigned pos[5]={168,216,272,328,376};
    unsigned seen=0,slots[5];
    if(!r||count>5)return -1;
    for(unsigned j=0;j<count;j++){
        const uint8_t *p=r+8*j;unsigned tile=rd(p+4),x=rd(p+6),i;
        if(rd(p)!=131||(rd(p+2)&0xff00u)!=0x0f00u||tile<0xe4b0u||tile>0xe4f0u||((tile-0xe4b0u)&15u))return -1;
        for(i=0;i<5&&x!=pos[i];i++){} if(i==5)return -1;
        i=(tile-0xe4b0u)>>4;if(seen&(1u<<i))return -1;seen|=1u<<i;slots[j]=i;
    }
    for(unsigned j=0;j<count;j++)wr(r+8*j+6,pos[slots[j]]);
    return 0;
}
int zt_r304_hud_highlight(ZTNativeMenuVDP *v,unsigned selected){
    static const unsigned cols[5]={5,11,18,25,31};
    static const unsigned blue[5]={0xe35b,0xe365,0xe365,0xe365,0xe379};
    static const unsigned red[5]={0xe360,0xe36a,0xe36a,0xe36a,0xe37c};
    if(!v||selected>=5||!(v->reg[1]&0x40u)||!(v->reg[12]&1u)||(v->reg[12]&14u)||(v->reg[11]&7u)||(v->reg[16]&3u)!=1u)return -1;
    unsigned scroll=(v->reg[13]&63u)<<10,base=(v->reg[4]&7u)<<13;
    if((rd(v->vram+scroll+2)&1023u)||(rd(v->vsram+2)&2047u))return -1;
    /* Exactly one complete red grid, four complete blue grids. Refuse any
     * unmatched layout, e.g. menus, status effects, partial uploads. */
    unsigned previous=5;
    for(unsigned i=0;i<5;i++){
        unsigned first=rd(v->vram+base+2*cols[i]);int is_red=first==red[0];
        if(is_red){if(previous!=5)return -1;previous=i;}
        for(unsigned y=0;y<5;y++)for(unsigned x=0;x<4;x++)if(rd(v->vram+base+2*(64*y+cols[i]+x))!=(is_red?red[y]:blue[y]))return -1;
    }
    if(previous==5)return -1;
    if(previous!=selected)for(unsigned y=0;y<5;y++)for(unsigned x=0;x<4;x++){
        wr(v->vram+base+2*(64*y+cols[previous]+x),blue[y]);
        wr(v->vram+base+2*(64*y+cols[selected]+x),red[y]);
    }
    return 0;
}

/* $10A7A / $1DF54: the first 104 and last 384 bytes are retail icon art;
 * the intervening 24 bytes are six rows of original two-digit font data. */
int zt_r312_hud_tiles(ZTNativeMenuVDP*v,const uint8_t*rom,size_t n,const uint16_t kind[5],const uint16_t amount[5]){
    if(!v||!rom||!kind||!amount||n<0x15a06eu+15u*24u)return -1;
    unsigned offsets[5]={0};
    for(unsigned i=0;i<5;i++){
        if(kind[i]>14)return -1;
        if(kind[i]){const uint8_t*p=rom+0x10ac8u+4u*(kind[i]-1u);unsigned a=(rd(p)<<16)|rd(p+2);if(a>n-512)return -1;offsets[i]=a;}
    }
    for(unsigned i=0;i<5;i++){
        uint8_t*d=v->vram+0x9600u+512u*i;
        if(!kind[i]){memset(d,0,512);continue;}
        memcpy(d,rom+offsets[i],512);
        unsigned q=(((uint16_t)(amount[i]-1u)>>8)+1u)&127u;
        unsigned u=q%10u,t=q/10u;
        unsigned uoff=0x15a06eu+(u/2u)*24u+(u&1u)*2u;
        unsigned toff=0x15a06eu+(t/2u)*24u+(t&1u)*2u;
        for(unsigned y=0;y<6;y++){
            if(q<10u)wr(d+104+4*y,0);else memcpy(d+104+4*y,rom+toff+4*y,2);
            memcpy(d+106+4*y,rom+uoff+4*y,2);
        }
    }
    return 0;
}
