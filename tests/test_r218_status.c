#define _POSIX_C_SOURCE 200809L
#include "native_menu_vdp.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
static uint32_t rng=0x218cc387u;
static unsigned rnd(void){rng^=rng<<13;rng^=rng>>17;rng^=rng<<5;return rng;}
static uint64_t digest=UINT64_C(14695981039346656037);
static void add(unsigned x){digest=(digest^x)*UINT64_C(1099511628211);}
static void put(uint8_t *p,unsigned a,unsigned v){p[a]=(uint8_t)(v>>8);p[a+1]=(uint8_t)v;}
static void setup(ZTNativeMenuVDP *v,unsigned k,int dense){
    zt_native_menu_vdp_reset(v);
    for(unsigned i=0;i<sizeof v->vram;i++)v->vram[i]=(uint8_t)rnd();
    v->reg[1]=0x40u|((k&2u)?8u:0u);v->reg[5]=0x50u;
    v->reg[12]=(uint8_t)((k&1u)|((k&4u)?6u:0u));v->odd_field=(k>>3)&1u;
    unsigned max=(k&1u)?80u:64u,origin=(k&4u)?256u:128u;
    for(unsigned i=0;i<max;i++){
        unsigned a=0xa000u+8u*i, y=dense?(origin+(i/10u)*24u):((rnd()%480u)+origin-32u)&1023u;
        unsigned x=dense?128u+(i%10u)*12u:rnd()%512u;
        put(v->vram,a,y);v->vram[a+2]=(uint8_t)(dense?15u:rnd()&15u);
        v->vram[a+3]=(uint8_t)(i+1u<max?i+1u:(k%7u==0?1u:0u));
        if(!dense&&k%5u==0&&i==10u)v->vram[a+3]=81u;
        put(v->vram,a+4,rnd());put(v->vram,a+6,x);
    }
    if(k&8u){v->sat_cache_live=1;for(unsigned i=0;i<max;i++)memcpy(v->sat_cache[i],v->vram+0xa000u+i*8u,4);}
}
static double now(void){struct timespec t;assert(!clock_gettime(CLOCK_MONOTONIC,&t));return t.tv_sec+t.tv_nsec/1e9;}
int main(void){
    static ZTNativeMenuVDP v;unsigned lines=0;
    for(unsigned k=0;k<160;k++){
        setup(&v,k,k%4u==0);unsigned h=(k&2u)?240u:224u;
        for(unsigned y=1;y<=h;y++){
            /* Change live pattern/SAT bytes and display enable between lines,
             * including cached SAT (which should not change on direct writes). */
            if(y%17u==0)v.vram[rnd()&65535u]=(uint8_t)rnd();
            if(y%39u==0)v.reg[1]^=0x40u;
            zt_native_menu_vdp_scan_sprites(&v,y);
            add(v.sprite_collision);add(v.sprite_overflow);add(v.sprite_mask_carry);add(v.sprite_next_line);
            if((y+k)%11u==0)add(zt_native_menu_vdp_status_read(&v));
            lines++;
        }
        zt_native_menu_vdp_vblank(&v);add(zt_native_menu_vdp_status_read(&v));add(v.odd_field);add(v.sprite_mask_carry);
    }
    printf("%u CPU sprite-status scanlines digest %016llx\n",lines,(unsigned long long)digest);
#ifdef R218_EXPECTED
    assert(digest==R218_EXPECTED);
#endif
    for(unsigned dense=0;dense<2u;dense++){
        setup(&v,1,dense);double start=now();unsigned total=0;
        for(unsigned i=0;i<1200;i++){
            v.sprite_next_line=0;v.sprite_mask_carry=0;
            (void)zt_native_menu_vdp_status_read(&v);
            zt_native_menu_vdp_scan_sprites(&v,224u);total+=v.sprite_collision+v.sprite_overflow;
        }
        double elapsed=now()-start;printf("1200 %s frames: %.3f ms (%.4f ms/frame), flags=%u\n",dense?"dense":"sparse",elapsed*1000,elapsed*1000/1200,total);
    }
    puts("PASS R218 CPU sprite-status scan, flags, mask, status reads and display changes");
}
