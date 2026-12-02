#include "native_frame_stability_r161.h"
#include <string.h>
void zt_r161_frame_defaults(ZTR161FrameStability *s){
    if(s){memset(s,0,sizeof(*s));s->frame_cycles=ZT_R161_BASE_CYCLES;}
}
void zt_r161_frame_set(ZTR161FrameStability *s,int enabled){
    if(!s)return;
    enabled=!!enabled;
    if(s->enabled==enabled)return;
    zt_r161_frame_defaults(s);
    s->enabled=enabled;
}
void zt_r161_frame_observe(ZTR161FrameStability *s,int64_t pass_cycles){
    uint32_t desired;
    if(!s||!s->enabled||pass_cycles<=0)return;
    /* Ignore impossible captures and clamp bad outliers, never wrap. */
    if((uint64_t)pass_cycles > (uint64_t)ZT_R161_MAX_CYCLES*ZT_R161_TARGET_VBLANKS*4u)
        pass_cycles=(int64_t)ZT_R161_MAX_CYCLES*ZT_R161_TARGET_VBLANKS*4u;
    desired=(uint32_t)((uint64_t)pass_cycles/ZT_R161_TARGET_VBLANKS);
    if(desired<ZT_R161_BASE_CYCLES)desired=ZT_R161_BASE_CYCLES;
    if(desired>ZT_R161_MAX_CYCLES)desired=ZT_R161_MAX_CYCLES;
    /* Smoothing prevents sudden boost swings from one expensive frame. */
    if(s->observations==0)s->frame_cycles=desired;
    else s->frame_cycles=(uint32_t)(((uint64_t)s->frame_cycles*3u+desired+2u)/4u);
    if(s->observations<UINT32_MAX)s->observations++;
    s->observed_cycles=(uint32_t)((uint64_t)pass_cycles>UINT32_MAX?UINT32_MAX:pass_cycles);
}
uint32_t zt_r161_frame_budget(const ZTR161FrameStability *s){
    return s&&s->enabled?s->frame_cycles:ZT_R161_BASE_CYCLES;
}
