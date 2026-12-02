#include "native_host_timing_r156.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static void put(const char *p,const char *s){FILE *f=fopen(p,"w");assert(f);assert(fputs(s,f)>=0);assert(!fclose(f));}
int main(int argc,char **argv){assert(argc==2);const char *p=argv[1];unsigned w,h;ZTR156VideoOptions v=zt_r156_video_defaults(),q;
 remove(p);assert(zt_r504_window_size_load(p,&w,&h)==1&&w==640&&h==448);
 put(p,"video.presentation_hz=144\nvideo.smooth_presentation=0\ndevelopment.movement_hz=30\n");assert(!zt_r156_video_load(p,&v));assert(v.presentation_hz==144&&!v.smooth_presentation&&v.development_movement_hz==30);assert(zt_r504_window_size_load(p,&w,&h)==1&&w==640&&h==448);
 assert(!zt_r504_video_save_size(p,&v,1253,701));assert(!zt_r504_window_size_load(p,&w,&h)&&w==1253&&h==701);assert(!zt_r156_video_load(p,&q)&&!memcmp(&v,&q,sizeof v));
 v.presentation_hz=240;v.smooth_presentation=1;assert(!zt_r156_video_save(p,&v));assert(!zt_r504_window_size_load(p,&w,&h)&&w==1253&&h==701);assert(!zt_r156_video_load(p,&q)&&!memcmp(&v,&q,sizeof v));
 assert(zt_r504_video_save_size(p,&v,8193,700)<0);assert(!zt_r504_window_size_load(p,&w,&h)&&w==1253&&h==701);
 const char *bad[]={"video.window_width=0\nvideo.window_height=700\n","video.window_width=-1\nvideo.window_height=700\n","video.window_width=8193\nvideo.window_height=700\n","video.window_width=999999999999999999999999\nvideo.window_height=700\n","video.window_width=700\n","video.window_width=700x\nvideo.window_height=500\n","video.window_width=700\nvideo.window_height=0\n"};
 for(unsigned i=0;i<sizeof bad/sizeof *bad;i++){put(p,bad[i]);assert(zt_r504_window_size_load(p,&w,&h)==1&&w==640&&h==448);}
 assert(!zt_r504_video_save_size(p,&v,8192,8192));assert(!zt_r504_window_size_load(p,&w,&h)&&w==8192&&h==8192);remove(p);puts("PASS missing/legacy/invalid CFG, exact non-integer sizes, video setting save retains dimensions, bounds");return 0;}
