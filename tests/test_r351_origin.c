#define _POSIX_C_SOURCE 200809L
#include "native_automap_zoom_r347.h"
#include "r351_origin_reference.h"
#include <assert.h>
#include <stdio.h>
#include <time.h>
static uint8_t ram[65536],rom[0xe33e];
static uint16_t live[100];
static uint32_t rng=0x351;
static unsigned next(void){rng=rng*1664525u+1013904223u;return rng>>16;}
static double now(void){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return t.tv_sec+t.tv_nsec*1e-9;}
static void fill(unsigned x,unsigned y){for(unsigned j=0;j<10;j++)for(unsigned i=0;i<10;i++)live[j*10+i]=r342_tile(ram,rom,0x7000,x+i,y+j);}
static void compare(unsigned cx,unsigned cy){unsigned ox,oy,rx,ry;unsigned a=r351_reference_origin(ram,rom,0x7000,cx,cy,live,&rx,&ry),b=r349_map_origin(ram,rom,0x7000,cx,cy,live,&ox,&oy);assert(a==b&&ox==rx&&oy==ry);}
int main(void){
    unsigned n=0;
    for(unsigned mode=0;mode<4;mode++){
        for(unsigned i=0;i<256;i++){ram[0x7bc6+i]=(uint8_t)next();rom[0xe23eu+i]=(uint8_t)(mode==0?0:mode==1?next()%2:next());}
        for(unsigned i=0;i<1024;i++)ram[0x7000+i]=(uint8_t)(mode==2?i%32:next());
        for(unsigned cy=0;cy<=22;cy++)for(unsigned cx=0;cx<=22;cx++){
            fill(cx,cy);compare(cx,cy);n++;
            for(unsigned i=0;i<100;i++){uint16_t old=live[i];live[i]=0;compare(cx,cy);n++;live[i]=old;}
            for(int dy=-2;dy<=2;dy++)for(int dx=-2;dx<=2;dx++){fill(r342_clamp((int)cx+dx,22),r342_clamp((int)cy+dy,22));compare(cx,cy);n++;}
        }
    }
    printf("PASS %u comparisons against exact R350: perfect centers, every single mismatch position, displaced matches, all map origins and ambiguity\n",n);
    volatile unsigned check=0;
    for(unsigned mode=0;mode<3;mode++){
        fill(11,11);if(mode==1)live[99]=0;if(mode==2)fill(13,13);
        unsigned x,y;double t=now();for(unsigned i=0;i<200000;i++)check+=r351_reference_origin(ram,rom,0x7000,11,11,live,&x,&y)+x+y;double old=now()-t;
        t=now();for(unsigned i=0;i<200000;i++)check-=r349_map_origin(ram,rom,0x7000,11,11,live,&x,&y)+x+y;double new=now()-t;
        assert(!check);printf("%s: R350 %.6fs R351 %.6fs ratio %.2fx\n",mode==0?"perfect center":mode==1?"last texel mismatch":"offset two cells",old,new,old/new);
    }
}
