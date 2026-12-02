#define _POSIX_C_SOURCE 200809L
#include "native_host_timing_r156.h"
#include <stdio.h>
#include <string.h>
#include <limits.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <ctype.h>

static const unsigned presentation_rates[]={
    24u,30u,50u,60u,75u,85u,90u,100u,120u,144u,165u,
    180u,200u,240u,280u,300u,360u,480u,500u,540u,1000u
};
static const unsigned movement_rates[]={15u,20u,30u,60u};

ZTR156VideoOptions zt_r156_video_defaults(void){
    ZTR156VideoOptions v={ZT_R156_DEFAULT_PRESENT_HZ,
                        ZT_R156_DEFAULT_MOVEMENT_HZ,1};
    return v;
}
static unsigned valid(const unsigned *rates,unsigned n,unsigned hz,
                       unsigned fallback){
    for(unsigned i=0;i<n;i++)if(rates[i]==hz)return hz;
    return fallback;
}
static unsigned neighbor(const unsigned *rates,unsigned n,unsigned hz,
                         int direction,unsigned fallback){
    unsigned index=0;
    for(unsigned i=0;i<n;i++)if(rates[i]==fallback){index=i;break;}
    for(unsigned i=0;i<n;i++)if(rates[i]==hz){index=i;break;}
    if(direction>0)index=(index+1u)%n;
    else if(direction<0)index=(index+n-1u)%n;
    return rates[index];
}
unsigned zt_r156_presentation_valid(unsigned hz){
    return valid(presentation_rates,21u,hz,ZT_R156_DEFAULT_PRESENT_HZ);
}
unsigned zt_r156_presentation_neighbor(unsigned hz,int direction){
    return neighbor(presentation_rates,21u,hz,direction,
                    ZT_R156_DEFAULT_PRESENT_HZ);
}
unsigned zt_r156_movement_valid(unsigned hz){
    return valid(movement_rates,4u,hz,ZT_R156_DEFAULT_MOVEMENT_HZ);
}
unsigned zt_r156_movement_neighbor(unsigned hz,int direction){
    return neighbor(movement_rates,4u,hz,direction,
                    ZT_R156_DEFAULT_MOVEMENT_HZ);
}
int zt_r156_video_load(const char *path,ZTR156VideoOptions *out){
    FILE *f;
    char line[128];
    ZTR156VideoOptions options=zt_r156_video_defaults();
    if(!path||!out)return -1;
    f=fopen(path,"r");
    if(!f){*out=options;return 1;}
    while(fgets(line,sizeof(line),f)){
        unsigned value;
        if(sscanf(line,"video.presentation_hz=%u",&value)==1)
            options.presentation_hz=zt_r156_presentation_valid(value);
        else if(sscanf(line,"video.smooth_presentation=%u",&value)==1)
            options.smooth_presentation=value?1:0;
        else if(sscanf(line,"development.movement_hz=%u",&value)==1)
            options.development_movement_hz=zt_r156_movement_valid(value);
    }
    (void)fclose(f);
    *out=options;
    return 0;
}
static unsigned r504_dimension(const char *text){
    char *end;
    errno=0;
    unsigned long n=strtoul(text,&end,10);
    if(errno||end==text||!n||n>ZT_R504_WINDOW_MAX)return 0;
    while(isspace((unsigned char)*end))end++;
    return *end?0:(unsigned)n;
}
int zt_r504_window_size_load(const char *path,unsigned *width,unsigned *height){
    unsigned w=0,h=0;
    char line[128];
    if(!path||!width||!height)return -1;
    FILE *f=fopen(path,"r");
    if(f){
        while(fgets(line,sizeof line,f)){
            if(!strncmp(line,"video.window_width=",19))w=r504_dimension(line+19);
            else if(!strncmp(line,"video.window_height=",20))h=r504_dimension(line+20);
        }
        (void)fclose(f);
    }
    *width=w&&h?w:640u;*height=w&&h?h:448u;
    return w&&h?0:1;
}
/* Atomic replacement avoids a truncated CFG during resize or interruption. */
static int r504_video_write(const char *path,const ZTR156VideoOptions *opt,
                           unsigned width,unsigned height){
    if(!path||!opt)return -1;
    size_t n=strlen(path);
    if(n>SIZE_MAX-12u)return -1;
    char *tmp=malloc(n+12u);if(!tmp)return -2;
    memcpy(tmp,path,n);memcpy(tmp+n,".tmp.XXXXXX",12u);
    int fd=mkstemp(tmp);if(fd<0){free(tmp);return -2;}
    FILE *f=fdopen(fd,"w");
    if(!f){close(fd);unlink(tmp);free(tmp);return -2;}
    int result=fprintf(f,"video.presentation_hz=%u\n"
              "video.smooth_presentation=%u\n"
              "development.movement_hz=%u\n",
              zt_r156_presentation_valid(opt->presentation_hz),
              opt->smooth_presentation?1u:0u,
              zt_r156_movement_valid(opt->development_movement_hz));
    if(result>=0&&width&&height)result=fprintf(f,"video.window_width=%u\nvideo.window_height=%u\n",width,height);
    int closed=fclose(f);
    int ok=result>=0&&closed==0&&rename(tmp,path)==0;
    if(!ok)unlink(tmp);
    free(tmp);return ok?0:-3;
}
int zt_r504_video_save_size(const char *path,const ZTR156VideoOptions *opt,
                            unsigned width,unsigned height){
    if(!width||!height||width>ZT_R504_WINDOW_MAX||height>ZT_R504_WINDOW_MAX)return -1;
    return r504_video_write(path,opt,width,height);
}
int zt_r156_video_save(const char *path,const ZTR156VideoOptions *opt){
    unsigned w,h;
    if(!path||!opt)return -1;
    if(zt_r504_window_size_load(path,&w,&h)!=0)w=h=0;
    return r504_video_write(path,opt,w,h);
}
static uint64_t plus_sat(uint64_t base,uint64_t step){
    return UINT64_MAX-base<step?UINT64_MAX:base+step;
}
void zt_r156_clock_reset(ZTR156HostClock *clock,uint64_t now,
                         const ZTR156VideoOptions *opt){
    if(!clock)return;
    memset(clock,0,sizeof(*clock));
    clock->options=opt?*opt:zt_r156_video_defaults();
    clock->options.presentation_hz=zt_r156_presentation_valid(
                                    clock->options.presentation_hz);
    clock->options.development_movement_hz=zt_r156_movement_valid(
                                    clock->options.development_movement_hz);
    clock->options.smooth_presentation=clock->options.smooth_presentation?1:0;
    clock->next_vblank_ns=now;
    clock->next_present_ns=now;
    clock->last_movement_ns=now;
}
int zt_r156_vblank_step(ZTR156HostClock *clock,uint64_t now){
    unsigned divisor;
    if(!clock||now<clock->next_vblank_ns)return 0;
    /* Rephase a lagged development host clock. Never run a burst of dozens of
     * original gameplay updates to catch up with a stalled host compositor. */
    if(now-clock->next_vblank_ns>ZT_R156_VBLANK_NS*4u)
        clock->next_vblank_ns=now;
    clock->vblank_count++;
    clock->next_vblank_ns=plus_sat(clock->next_vblank_ns,ZT_R156_VBLANK_NS);
    divisor=60u/clock->options.development_movement_hz;
    if(clock->vblank_count%divisor==0u){
        clock->last_movement_ns=clock->next_vblank_ns-ZT_R156_VBLANK_NS;
        return 2;
    }
    return 1;
}
int zt_r156_present_due(ZTR156HostClock *clock,uint64_t now){
    uint64_t period,steps;
    if(!clock||now<clock->next_present_ns)return 0;
    period=UINT64_C(1000000000)/clock->options.presentation_hz;
    steps=(now-clock->next_present_ns)/period+1u;
    if(steps>(UINT64_MAX-clock->next_present_ns)/period)
        clock->next_present_ns=UINT64_MAX;
    else clock->next_present_ns+=steps*period;
    return 1;
}
double zt_r166_vblank_phase(const ZTR156HostClock *clock,uint64_t now){
    uint64_t remaining;
    if(!clock)return 0.0;
    if(now>=clock->next_vblank_ns)return 1.0;
    remaining=clock->next_vblank_ns-now;
    if(remaining>=ZT_R156_VBLANK_NS)return 0.0;
    return 1.0-(double)remaining/(double)ZT_R156_VBLANK_NS;
}
uint64_t zt_r166_sleep_budget_ns(const ZTR156HostClock *clock,uint64_t now,
                                 uint64_t max_ns){
    uint64_t step;
    if(!clock || clock->next_present_ns<=now ||
       clock->next_vblank_ns<=now)return 0u;
    step=clock->next_present_ns-now;
    if(step>clock->next_vblank_ns-now)step=clock->next_vblank_ns-now;
    if(step>max_ns)step=max_ns;
    return step;
}
double zt_r156_camera_alpha(const ZTR156HostClock *clock,uint64_t now){
    uint64_t period,elapsed;
    if(!clock||!clock->options.smooth_presentation)return 1.0;
    period=ZT_R156_VBLANK_NS*(60u/clock->options.development_movement_hz);
    if(now<=clock->last_movement_ns)return 0.0;
    elapsed=now-clock->last_movement_ns;
    if(elapsed>=period)return 1.0;
    return (double)elapsed/(double)period;
}
static int signed16(const uint8_t *ram,unsigned off){
    unsigned v=((unsigned)ram[off]<<8u)|ram[off+1u];
    return v>=0x8000u?(int)v-65536:(int)v;
}
int zt_r156_pose_from_ram(const uint8_t *ram,size_t len,ZTR156ScenePose *out){
    if(!ram||!out||len<0x0e1cu)return -1;
    out->x=(double)(uint16_t)signed16(ram,0x0decu)/256.0;
    out->y=(double)(uint16_t)signed16(ram,0x0deeu)/256.0;
    out->dir_x=(double)signed16(ram,0x0e00u)/256.0;
    out->dir_y=(double)signed16(ram,0x0e02u)/256.0;
    out->vertical=(double)signed16(ram,0x0e1au)/64.0;
    return 0;
}
static double absd(double v){return v<0.0?-v:v;}
int zt_r156_interpolate_pose(const ZTR156ScenePose *previous,
                            const ZTR156ScenePose *current,double alpha,
                            ZTR156ScenePose *out){
    if(!previous||!current||!out)return 0;
    if(alpha<0.0)alpha=0.0;
    if(alpha>1.0)alpha=1.0;
    /* Snap through forced pose changes, teleporting or large vertical jumps.
     * Normalized orientation interpolation is presentation-only; the original
     * RAM direction words remain unmodified. */
    if(absd(current->x-previous->x)>0.75 ||
       absd(current->y-previous->y)>0.75 ||
       absd(current->dir_x-previous->dir_x)>1.0 ||
       absd(current->dir_y-previous->dir_y)>1.0 ||
       absd(current->vertical-previous->vertical)>0.75){
        *out=*current;
        return 0;
    }
    out->x=previous->x+(current->x-previous->x)*alpha;
    out->y=previous->y+(current->y-previous->y)*alpha;
    out->dir_x=previous->dir_x+(current->dir_x-previous->dir_x)*alpha;
    out->dir_y=previous->dir_y+(current->dir_y-previous->dir_y)*alpha;
    out->vertical=previous->vertical+(current->vertical-previous->vertical)*alpha;
    return 1;
}
