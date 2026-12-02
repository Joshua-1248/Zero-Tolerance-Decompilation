#ifndef ZT_NATIVE_CRASH_R321_H
#define ZT_NATIVE_CRASH_R321_H
#include <stdint.h>
#include <stdio.h>
/* Host-only diagnostics; never dereference game pointers from a signal handler. */
/* Parent waits for the game child, including uncatchable termination.
 * Returns -1 in the game process, otherwise the final shell status. */
int zt_crash_supervise(void);
/* Host publishes only at the parked VBlank boundary; no game pointer is
 * retained by the reporter. The shared flight recorder survives child death. */
typedef struct {
    unsigned vblank,level,pc,irq_pc,ticks,state,cheats,settings,pose_xy,pose_av,
             health,input,move,turn_flags,selected,kind[5],amount[5],fault_pc,fault_info;
} ZTCrashFrame;
void zt_crash_frame(const ZTCrashFrame *frame);
void zt_crash_phase(unsigned phase);
void zt_crash_event(const char *event);
void zt_crash_finish(int status);
void zt_crash_init(const char *revision);
void zt_crash_sample(unsigned stage, uint32_t pc, uint32_t vblank, unsigned level,
                     unsigned settings);
FILE *zt_crash_runtime_open(const char *reason, int state, uint32_t pc, uint32_t info);
#endif
