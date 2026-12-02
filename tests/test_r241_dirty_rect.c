#define _POSIX_C_SOURCE 200809L
#include "native_window_scale_r159.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
static int oracle(const uint32_t*a,size_t as,const uint32_t*b,size_t bs,unsigned w,unsigned h,ZTR159Viewport*r){
 unsigned x0=w,y0=h,x1=0,y1=0;
 for(unsigned y=0;y<h;y++)for(unsigned x=0;x<w;x++)if(a[y*as+x]!=b[y*bs+x]){if(x<x0)x0=x;if(y<y0)y0=y;if(x+1>x1)x1=x+1;if(y+1>y1)y1=y+1;}
 if(y0==h){*r=(ZTR159Viewport){0,0,0,0};return 0;}*r=(ZTR159Viewport){x0,y0,x1-x0,y1-y0};return 1;
}
static uint32_t rng=12345;static uint32_t rnd(void){rng=rng*1664525u+1013904223u;return rng;}
static uint64_t ns(void){struct timespec t;assert(!clock_gettime(CLOCK_MONOTONIC,&t));return (uint64_t)t.tv_sec*1000000000u+t.tv_nsec;}
int main(void){
 unsigned cases=0;
 for(unsigned n=0;n<1200;n++){
  unsigned w=1+rnd()%513,h=1+rnd()%99,as=w+3,bs=w+7;
  uint32_t*a=calloc((size_t)as*h,4),*b=calloc((size_t)bs*h,4);assert(a&&b);
  for(unsigned y=0;y<h;y++)for(unsigned x=0;x<w;x++)a[y*as+x]=b[y*bs+x]=rnd();
  unsigned count=n%13==0?0:1+rnd()%40;
  for(unsigned i=0;i<count;i++){unsigned y=rnd()%h,x=rnd()%w;b[y*bs+x]^=0x101u;}
  ZTR159Viewport r,q;int actual=zt_r216_dirty_rect(a,as,b,bs,w,h,&r);assert(actual==oracle(a,as,b,bs,w,h,&q));assert(r.x==q.x&&r.y==q.y&&r.width==q.width&&r.height==q.height);cases++;free(a);free(b);
 }
 const unsigned w=2560,h=1440;size_t total=(size_t)w*h;
 uint32_t*a=calloc(total,4),*b=calloc(total,4);assert(a&&b);
 for(unsigned y=340;y<860;y++)for(unsigned x=457;x<2103;x++)b[(size_t)y*w+x]=1;
 ZTR159Viewport r;uint64_t start=ns();unsigned sum=0;
 for(unsigned i=0;i<150;i++){assert(zt_r216_dirty_rect(a,w,b,w,w,h,&r)==1);sum+=r.width;}
 double ms=(ns()-start)/150000000.0;assert(sum==150*1646u&&r.x==457&&r.y==340&&r.height==520);
 printf("PASS R241 %u randomized exact rectangles; 2560x1440 changed region %.3f ms/scan\n",cases,ms);free(a);free(b);return 0;
}
