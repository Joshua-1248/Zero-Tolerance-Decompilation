#include "zt_inventory_hud_r304.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static unsigned count,addr,high,seen;
static void writeio(ZTCpu *c,uint32_t a,uint32_t v,unsigned n){(void)c;assert(n==2);if(a==0xc00004){high=v;}else{assert(a==0xc00006);addr=(high&0x3fff)|((v&3)<<14);}}
static void orig(ZTCpu *c){unsigned p=(c->a[0]-0xff1036u)/4u;assert(p<5&&addr==0x9600u+512*p);seen|=1u<<p;count++;c->d[0]=0; c->a[7]+=4;}
static void wr(uint8_t*p,unsigned v){p[0]=v>>8;p[1]=v;}
static unsigned rd(const uint8_t*p){return p[0]*256u+p[1];}
int main(void){static uint8_t ram[65536];ZTCpu c={0};c.ram=ram;c.io_write=writeio;c.a[6]=0xff8000;c.a[7]=0xfff000;c.d[0]=1234;
 for(unsigned mask=0;mask<32;mask++){seen=count=0;assert(!zt_r304_hud_redraw(&c,mask,orig));assert(seen==mask&&c.a[7]==0xfff000&&c.d[0]==1234);}
 const unsigned pos[]={168,216,272,328,376};unsigned cases=0;
 for(unsigned selected=0;selected<5;selected++)for(unsigned mask=0;mask<32;mask++){
    uint8_t records[40]={0},old[40];unsigned n=0;
    for(unsigned j=0;j<5;j++){unsigned p=(selected+j+3)%5;if(!(mask&(1u<<p)))continue;uint8_t *r=records+n*8;wr(r,131);wr(r+2,0xf00+n+1);wr(r+4,0xe4b0+p*16);wr(r+6,pos[j]);n++;}
    memcpy(old,records,sizeof old);assert(!zt_r304_hud_order(records,n));for(unsigned j=0;j<n;j++){assert(!memcmp(old+8*j,records+8*j,6));assert(rd(records+8*j+6)==pos[(rd(records+8*j+4)-0xe4b0)/16]);}cases++;
 }
 uint8_t bad[8]={0};assert(zt_r304_hud_order(bad,1)==-1);struct zt_scroll_view a={0},b={0};assert(zt_r304_hud_dirty(NULL,&a)==31);assert(!zt_r304_hud_dirty(&a,&b));b.item[3].amount=1;assert(zt_r304_hud_dirty(&a,&b)==8);
 printf("PASS %u native SAT ordering cases; 32 dirty upload masks\n",cases);
}
