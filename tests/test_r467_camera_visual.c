/* Both interpolation endpoints must include the committed native yaw/pitch
 * displacement. No renderer or input stage may apply it again. */
#include "../src/multiplayer/zt_mp_gameplay.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static uint8_t previous[65536],current[65536],before[65536];
static void w(uint8_t*r,unsigned a,unsigned v){r[a]=v>>8;r[a+1]=v;}
static void equal(const ZTR158Pose *a,const ZTR158Pose *b){assert(a->x==b->x&&a->y==b->y&&a->angle==b->angle&&a->vertical==b->vertical);}
int main(void){unsigned cases=0,jumps=0;
 for(unsigned angle=0;angle<512;angle+=8)for(int yaw=-8;yaw<=8;yaw+=4)for(int pitch=-16;pitch<=16;pitch+=8)for(unsigned i=0;i<=8;i++){
  memset(previous,0,sizeof previous);memset(current,0,sizeof current);
  w(previous,0xdec,3200);w(previous,0xdee,3456);w(previous,0xe04,angle);w(previous,0xe1a,32);w(previous,0xe28,yaw);w(previous,0xe2a,pitch);
  w(current,0xdec,3232);w(current,0xdee,3424);w(current,0xe04,(angle+12)&511);w(current,0xe1a,40);w(current,0xe28,-yaw);w(current,0xe2a,-pitch);
  memcpy(before,current,sizeof before);ZTR158Pose a,b,c,expected,actual,legacy;
  zt_mp_camera_visual_pose(previous,NULL,1.0,&a);zt_mp_camera_visual_pose(current,NULL,1.0,&b);
  assert(a.angle==((angle+yaw)&511u)&&a.vertical==32+pitch&&b.angle==((angle+12-yaw)&511u)&&b.vertical==40-pitch);
  double alpha=i/8.0;int da=12-2*yaw,dv=8-2*pitch;
  expected=(ZTR158Pose){3200+4*i,3456-4*i,(uint16_t)((a.angle+(int)(da*alpha)+512)&511),(int16_t)(a.vertical+(int)(dv*alpha)),0};
  zt_mp_camera_visual_pose(current,&a,alpha,&actual);equal(&actual,&expected);
  zt_r158_pose_from_ram(previous,&c);zt_r158_pose_from_ram(current,&legacy);zt_r158_pose_lerp(&c,&legacy,alpha,&legacy);zt_mp_camera_pose(current,&legacy);
  jumps+=legacy.angle!=actual.angle||legacy.vertical!=actual.vertical;
  assert(!memcmp(before,current,sizeof before));
  if(i==0){equal(&actual,&a);}if(i==8){equal(&actual,&b);}
  w(current,0xdec,6000);zt_mp_camera_visual_pose(current,&a,0.0,&actual);zt_mp_camera_visual_pose(current,NULL,1.0,&expected);equal(&actual,&expected);
  cases++;
 }
 assert(jumps);printf("PASS %u displaced interpolation cases, %u old-path discontinuities, wrapped angles, exact endpoints, teleport snap and read-only RAM\n",cases,jumps);return 0;
}
