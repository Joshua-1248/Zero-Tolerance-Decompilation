#include "native_frame_stability_r161.h"
#include <assert.h>
#include <limits.h>
#include <stdint.h>
#include <stdio.h>
int main(void){
    ZTR161FrameStability s={0};
    zt_r161_frame_defaults(&s);
    assert(zt_r161_frame_budget(&s)==128005u);
    zt_r161_frame_observe(&s,600000); /* Off must not change timing. */
    assert(zt_r161_frame_budget(&s)==128005u && s.observations==0);
    zt_r161_frame_set(&s,1);
    zt_r161_frame_observe(&s,800000);
    assert(s.frame_cycles==200000u);
    for(unsigned i=0;i<40;i++)zt_r161_frame_observe(&s,1600000);
    assert(s.frame_cycles>=399900u && s.frame_cycles<=400000u);
    /* Heavy scene: budget increases without changing nominal VBlank rate. */
    for(unsigned i=0;i<40;i++)zt_r161_frame_observe(&s,4800000);
    assert(s.frame_cycles>1100000u && s.frame_cycles<=1200000u);
    zt_r161_frame_observe(&s,INT64_MAX);
    assert(s.frame_cycles<=ZT_R161_MAX_CYCLES);
    zt_r161_frame_set(&s,0);
    assert(zt_r161_frame_budget(&s)==ZT_R161_BASE_CYCLES);
    assert(s.observations==0);
    zt_r161_frame_set(&s,1);
    zt_r161_frame_observe(&s,10000);
    assert(s.frame_cycles==ZT_R161_BASE_CYCLES);
    puts("PASS R161 deterministic adaptive 15 Hz virtual frame budget");
    return 0;
}
