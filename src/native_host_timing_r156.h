#ifndef ZT_NATIVE_HOST_TIMING_R156_H
#define ZT_NATIVE_HOST_TIMING_R156_H
#include <stddef.h>
#include <stdint.h>

/* Host-only scheduling. No original ROM/CPU timing claim is made here.
 * Each authoritative gameplay subsystem needs its own original-code-derived
 * cadence when recovered. Only the DEVELOPMENT movement slice is runnable. */
#define ZT_R156_VBLANK_NS UINT64_C(16666667)
#define ZT_R156_DEFAULT_MOVEMENT_HZ 15u
#define ZT_R156_DEFAULT_PRESENT_HZ 60u

typedef struct {
    unsigned presentation_hz; /* host drawing only; AVP PC rate table */
    unsigned development_movement_hz; /* explicit provisional adapter */
    int smooth_presentation;
} ZTR156VideoOptions;

typedef struct {
    uint64_t next_vblank_ns;
    uint64_t next_present_ns;
    uint64_t last_movement_ns;
    uint64_t vblank_count;
    ZTR156VideoOptions options;
} ZTR156HostClock;

typedef struct {
    double x,y,dir_x,dir_y,vertical;
} ZTR156ScenePose;

ZTR156VideoOptions zt_r156_video_defaults(void);
unsigned zt_r156_presentation_valid(unsigned hz);
unsigned zt_r156_presentation_neighbor(unsigned hz,int direction);
unsigned zt_r156_movement_valid(unsigned hz);
unsigned zt_r156_movement_neighbor(unsigned hz,int direction);
int zt_r156_video_load(const char *path,ZTR156VideoOptions *out);
int zt_r156_video_save(const char *path,const ZTR156VideoOptions *opt);

/* Host-only client window dimensions in the existing video CFG. */
#define ZT_R504_WINDOW_MAX 8192u
int zt_r504_window_size_load(const char *path,unsigned *width,unsigned *height);
int zt_r504_video_save_size(const char *path,const ZTR156VideoOptions *opt,
                            unsigned width,unsigned height);

void zt_r156_clock_reset(ZTR156HostClock *clock,uint64_t now,
                         const ZTR156VideoOptions *opt);
/* Return: 0 not due, 1 VBlank only, 2 VBlank + movement. At most one
 * VBlank per call; the caller controls max catch-up iterations. */
int zt_r156_vblank_step(ZTR156HostClock *clock,uint64_t now);
int zt_r156_present_due(ZTR156HostClock *clock,uint64_t now);
/* R166 exact host scheduling utilities. No original gameplay clock changes. */
double zt_r166_vblank_phase(const ZTR156HostClock *clock,uint64_t now);
uint64_t zt_r166_sleep_budget_ns(const ZTR156HostClock *clock,uint64_t now,
                                 uint64_t max_ns);
double zt_r156_camera_alpha(const ZTR156HostClock *clock,uint64_t now);
int zt_r156_pose_from_ram(const uint8_t *ram,size_t len,ZTR156ScenePose *out);
/* AVP-style: visual-only short-path interpolation; snap on discontinuities. */
int zt_r156_interpolate_pose(const ZTR156ScenePose *previous,
                             const ZTR156ScenePose *current,double alpha,
                             ZTR156ScenePose *out);
#endif
