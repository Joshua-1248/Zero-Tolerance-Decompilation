#define _POSIX_C_SOURCE 200809L
#include "native_automap_zoom_r347.h"
#include <assert.h>
#include <stdio.h>
#include <time.h>
static uint8_t ram[65536],rom[0xe33e];
static uint16_t live[100];
static uint32_t rng=0x349;
static unsigned next(void){rng=rng*1664525u+1013904223u;return rng>>16;}
static unsigned reference(unsigned cx,unsigned cy,unsigned *ox,unsigned *oy){
    unsigned best=0,dist=UINT32_MAX;*ox=cx;*oy=cy;
    for(int dy=-2;dy<=2;dy++)for(int dx=-2;dx<=2;dx++){
        unsigned x=r342_clamp((int)cx+dx,22),y=r342_clamp((int)cy+dy,22),score=0;
        unsigned d=(unsigned)(dx*dx+dy*dy);
        for(unsigned j=0;j<10;j++)for(unsigned i=0;i<10;i++)score+=r342_tile(ram,rom,0x7000,x+i,y+j)==live[j*10+i];
        if(score>best||(score==best&&d<dist)){best=score;dist=d;*ox=x;*oy=y;}
    }
    return best;
}
static double now(void){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return t.tv_sec+t.tv_nsec*1e-9;}
int main(void){
    unsigned count=0,accepted=0,rejected=0;
    for(unsigned mode=0;mode<5;mode++){
        for(unsigned i=0;i<256;i++){ram[0x7bc6+i]=(uint8_t)next();rom[0xe23eu+i]=(uint8_t)(mode==0?0:mode==1?next()%2:next()%256);}
        for(unsigned i=0;i<1024;i++)ram[0x7000+i]=(uint8_t)(mode==2?i%32:next());
        for(unsigned cy=0;cy<=22;cy++)for(unsigned cx=0;cx<=22;cx++)for(int dy=-2;dy<=2;dy++)for(int dx=-2;dx<=2;dx++){
            unsigned x=r342_clamp((int)cx+dx,22),y=r342_clamp((int)cy+dy,22);
            for(unsigned j=0;j<10;j++)for(unsigned i=0;i<10;i++)live[j*10+i]=r342_tile(ram,rom,0x7000,x+i,y+j);
            unsigned errors=mode>=3?next()%11:0;
            for(unsigned i=0;i<errors;i++)live[i]=0;
            unsigned ox,oy,rx,ry;unsigned a=reference(cx,cy,&rx,&ry),b=r349_map_origin(ram,rom,0x7000,cx,cy,live,&ox,&oy);
            assert(a==b&&ox==rx&&oy==ry);count++;if(b>=95)accepted++;else rejected++;
        }
    }
    printf("PASS %u origin cases; %u accepted, %u rejected; exact scores, positions and ties\n",count,accepted,rejected);
    assert(accepted&&rejected);
    unsigned x,y;volatile unsigned check=0;double start=now();
    for(unsigned i=0;i<100000;i++)check+=reference(i%23,(i/23)%23,&x,&y)+x+y;
    double old=now()-start;start=now();
    for(unsigned i=0;i<100000;i++)check-=r349_map_origin(ram,rom,0x7000,i%23,(i/23)%23,live,&x,&y)+x+y;
    double new=now()-start;assert(!check);printf("100000 origin searches: R348 %.6fs R349 %.6fs speedup %.2fx\n",old,new,old/new);
}
