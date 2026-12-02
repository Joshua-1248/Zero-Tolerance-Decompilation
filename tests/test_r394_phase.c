#include "../new/multiplayer/zt_mp_lifecycle.h"
#include "../src/native_game_r158.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
extern void f_0023C2(ZTCpu *);
static uint8_t a[65536],b[65536];
static void put(unsigned x,unsigned v){a[x]=v>>8;a[x+1]=v;}
int main(void){
    for(unsigned k=0;k<4096;k++){
        memset(a,0,sizeof a);put(0xeb6,k%2?65535:k);
        for(unsigned i=0;i<4;i++){
            unsigned p=0xbcd6+22*i;put(p,22);a[p+2]=(k+i)%5;a[p+3]=1+i;put(p+4,k&1?6:14);
            put(p+6,4*i);put(p+8,k+i);put(p+10,0xffff);put(p+12,14);
            put(p+14,4*i+2);put(p+16,k*3+i);put(p+18,0xffff);put(p+20,6);
        }
        memcpy(b,a,sizeof a);ZTCpu c={0};c.ram=b;c.a[6]=0xff8000;c.a[7]=0xffeffc;c.irq_at=INT64_MAX;c.step_limit=10000;f_0023C2(&c);
        assert(!c.fault&&c.a[7]==0xfff000&&zt_mp_world_phase_scratch(a)&&!memcmp(a,b,sizeof a));
    }
    memset(a,0,sizeof a);put(0xbcd6,1);assert(!zt_mp_world_phase_scratch(a));
    puts("PASS 4096 native phase/animated texture comparisons, wraparound and malformed record guard");return 0;
}
