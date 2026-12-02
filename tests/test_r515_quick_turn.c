#include "native_present_r158.h"
#include <assert.h>
#include <stdio.h>
int main(void){
    unsigned n=0; ZTR158Pose a={1000,1000,0,0,0},b=a,out;
    for(unsigned angle=0;angle<512;angle++)for(unsigned delta=240;delta<=272;delta++){
        a.angle=angle;b.angle=(angle+delta)&511;
        for(unsigned i=0;i<=4;i++){
            assert(!zt_r158_pose_lerp(&a,&b,i/4.0,&out));
            assert(out.angle==((angle+delta*i/4)&511));n++;
        }
    }
    a.angle=0;b.angle=256;b.x=a.x+300;
    assert(zt_r158_pose_lerp(&a,&b,.5,&out)&&out.angle==b.angle);
    b.x=a.x;b.angle=128;
    assert(zt_r158_pose_lerp(&a,&b,.5,&out)&&out.angle==b.angle);
    printf("PASS %u quick-turn samples, wraparound and teleport guards\n",n);
}
