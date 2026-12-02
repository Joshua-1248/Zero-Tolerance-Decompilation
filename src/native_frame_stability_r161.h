#ifndef ZT_NATIVE_FRAME_STABILITY_R161_H
#define ZT_NATIVE_FRAME_STABILITY_R161_H
#include <stdint.h>
/* Optional enhanced virtual 68000 CPU budget. The Genesis still receives exactly
 * 60 VBlanks/second. Gameplay remains tied to original $1442 loop passes.
 * R161 aims for four VBlanks per pass (15 passes/sec) by raising effective CPU
 * throughput in expensive scenes, never changing the original opcode logic.
 * This is an enhancement, not Genesis-hardware timing fidelity. */
#define ZT_R161_BASE_CYCLES 128005u
#define ZT_R161_TARGET_VBLANKS 4u
#define ZT_R161_MAX_CYCLES (ZT_R161_BASE_CYCLES * 12u)
typedef struct {
    uint32_t frame_cycles;
    uint32_t observed_cycles;
    unsigned observations;
    int enabled;
} ZTR161FrameStability;
void zt_r161_frame_defaults(ZTR161FrameStability *s);
void zt_r161_frame_set(ZTR161FrameStability *s,int enabled);
void zt_r161_frame_observe(ZTR161FrameStability *s,int64_t pass_cycles);
uint32_t zt_r161_frame_budget(const ZTR161FrameStability *s);
#endif
