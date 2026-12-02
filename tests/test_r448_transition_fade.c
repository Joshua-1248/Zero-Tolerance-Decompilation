#include "../new/multiplayer/zt_mp_transition.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static uint8_t ram[65536],saved[65536],rom[2097152];
static unsigned randstate=0x448;
static unsigned next(void){randstate=1664525u*randstate+1013904223u;return randstate>>16;}
static void put(uint8_t *r,unsigned off,unsigned val){r[off]=(uint8_t)(val>>8);r[off+1]=(uint8_t)val;}
/* Independent model of $1CBC/$1CC04's per-channel, alternate-field
 * updates and conditional 64-color CRAM transfers. */
static void expected(ZtMpFadePlan *p,const uint16_t start[64],const uint16_t target[64],unsigned toggle,unsigned mode){
    uint16_t pal[64];memcpy(pal,start,sizeof pal);unsigned stable=0,channel=0;
    memset(p,0,sizeof *p);
    while(stable!=2){
        assert(++p->fields<=ZT_MP_FADE_MAX_FIELDS);
        if(!stable){ZtMpFadeFrame *f=&p->frame[p->count++];f->field=(uint16_t)p->fields;memcpy(f->colors,pal,sizeof pal);}
        unsigned changed=0;toggle^=1;
        if(toggle){
            channel=(channel+1)%3;unsigned shift=channel*4,mask=14u<<shift;
            for(unsigned i=0;i<64;i++){
                unsigned a=pal[i]&mask,b=target[i]&mask;
                if(a!=b){changed=1;unsigned d=2u<<shift;a=a<b?a+d:a-d;}
                pal[i]=(uint16_t)((pal[i]& (0xeeeu^mask))|a);
            }
        }
        stable=changed?0:stable+1;
    }
    p->branch=mode==0?ZT_MP_TRANSITION_CAMPAIGN:mode==3?ZT_MP_TRANSITION_MODE3:ZT_MP_TRANSITION_OTHER;
}
int main(void){
    unsigned cases=0,frames=0,fields=0;uint16_t start[64],target[64];ZtMpFadePlan got,want;
    unsigned modes[]={0,3,1,0xffff};
    for(unsigned pattern=0;pattern<128;pattern++)for(unsigned toggle=0;toggle<2;toggle++)for(unsigned m=0;m<4;m++){
        memset(ram,0xa5,sizeof ram);put(ram,0,pattern&1?0xffff:0);put(ram,0x6dc,modes[m]);ram[0x7fd]=(uint8_t)(0xa1|toggle*2);
        for(unsigned i=0;i<64;i++){
            start[i]=(uint16_t)(pattern==0?0xeee:pattern==1?0:next()&0xeee);
            target[i]=(uint16_t)(pattern==0?0:pattern==1?0xeee:pattern==2?start[i]:next()&0xeee);
            put(ram,0x6f6+2*i,start[i]);put(rom,0x1ccee + 2*i,target[i]);
        }
        memcpy(saved,ram,sizeof ram);memset(&got,0x5a,sizeof got);
        expected(&want,start,target,toggle,modes[m]);
        assert(zt_mp_transition_capture(ram,rom,sizeof rom,0x1234,&got));
        assert(!memcmp(saved,ram,sizeof ram));
        assert(got.fields==want.fields&&got.count==want.count&&got.branch==want.branch);
        for(unsigned j=0;j<got.count;j++){
            assert(got.frame[j].field==want.frame[j].field);
            assert(!memcmp(got.frame[j].colors,want.frame[j].colors,sizeof start));
        }
        cases++;frames+=got.count;fields+=got.fields;
    }
    want=got;assert(!zt_mp_transition_capture(ram,rom,sizeof rom,0,&got));assert(!memcmp(&got,&want,sizeof got));
    assert(!zt_mp_transition_capture(ram,rom,0,1,&got));assert(!memcmp(&got,&want,sizeof got));
    assert(!zt_mp_transition_capture(NULL,rom,sizeof rom,1,&got));assert(!memcmp(&got,&want,sizeof got));
    printf("PASS %u native consumer-preamble cases, %u synthetic fields, %u CRAM uploads (%u color words); private RAM and invalid-input rollback\n",cases,fields,frames,64*frames);return 0;
}
