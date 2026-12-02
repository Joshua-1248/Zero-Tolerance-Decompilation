/* R142 ROM-free original $1E00E decimal VDP tile pair checks. */
#include "native_original_counter_1e00e.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
typedef struct {uint16_t busy;unsigned n;uint32_t a[3],v[3];unsigned sizes[3];} Mock;
static uint16_t r16(void*ctx,uint32_t a){Mock*m=ctx;return a==0xFF0002u?m->busy:0;}
static void w16(void*ctx,uint32_t a,uint16_t n){Mock*m=ctx;assert(m->n<3u);m->a[m->n]=a;m->v[m->n]=n;m->sizes[m->n++]=2u;}
static void w32(void*ctx,uint32_t a,uint32_t n){Mock*m=ctx;assert(m->n<3u);m->a[m->n]=a;m->v[m->n]=n;m->sizes[m->n++]=4u;}
static void run(Mock*m,unsigned n){
    const ZTBus bus={m,NULL,r16,NULL,NULL,w16,w32,NULL};
    memset(m,0,sizeof(*m));
    assert(zt_native_original_counter_1e00e(&bus,(uint16_t)n)==0);
    assert(m->n==3u);
    assert(m->a[0]==0xC00004u&&m->sizes[0]==4u&&m->v[0]==0x44820003u);
    assert(m->a[1]==0xC00000u&&m->sizes[1]==2u&&m->v[1]==((n/10u+0xE58Eu)&0xffffu));
    assert(m->a[2]==0xC00000u&&m->sizes[2]==2u&&m->v[2]==((n%10u+0xE58Eu)&0xffffu));
}
int main(void){
    Mock m={0};const ZTBus bus={&m,NULL,r16,NULL,NULL,w16,w32,NULL};
    for(unsigned n=0;n<=255u;n++)run(&m,n);
    for(unsigned n=256u;n<=65535u;n+=79u)run(&m,n);
    run(&m,65535u);
    m.busy=1u;m.n=0u;
    assert(zt_native_original_counter_1e00e(&bus,37u)==-2&&m.n==0u);
    assert(zt_native_original_counter_1e00e(NULL,3u)==-1);
    puts("PASS R142 original $1E00E unsigned decimal tile pair and FF0002 busy-state tests");
    return 0;
}
