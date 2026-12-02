#include "native_controls_r159.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void){
    ZTR159Controls c;unsigned char k[ZT_R159_ACTIONS]={0};
    ZTHostGamepadR151 joy;
    zt_r159_controls_defaults(&c);assert(c.scheme==ZT_R159_ORIGINAL);
    assert(c.key[ZT_R159_PREVIOUS]=='r' && c.key[ZT_R159_QUICK_KICK]=='v');
    {ZTR160Motion m;uint8_t b;unsigned char k2[ZT_R159_ACTIONS]={0};
     k2[ZT_R159_PREVIOUS]=k2[ZT_R159_QUICK_KICK]=1;
     zt_r160_modern_sample(&c,k2,NULL,&m,&b);assert(m.previous&&m.quick_kick&&!b);
     k2[ZT_R159_NEXT]=1;zt_r160_modern_sample(&c,k2,NULL,&m,&b);assert(!m.previous&&m.quick_kick&&b==0x20);}
    assert(c.key[ZT_R159_FORWARD]=='w');
    assert(c.key[ZT_R159_QUICK_TURN]=='q' && c.pad[ZT_R159_QUICK_TURN]==-1);
    assert(zt_r159_modern_bits(&c,k,NULL)==0);
    k[ZT_R159_JUMP]=1;assert(zt_r159_modern_bits(&c,k,NULL)==0);
    k[ZT_R159_JUMP]=0;k[ZT_R159_CROUCH]=1;
    assert(zt_r159_modern_bits(&c,k,NULL)==0);
    k[ZT_R159_CROUCH]=0;k[ZT_R159_FORWARD]=1;k[ZT_R159_STRAFE_LEFT]=1;
    assert(zt_r159_modern_bits(&c,k,NULL)==0);
    k[ZT_R159_STRAFE_LEFT]=0;k[ZT_R159_TURN_RIGHT]=1;
    assert(zt_r159_modern_bits(&c,k,NULL)==0);
    memset(k,0,sizeof(k));k[ZT_R159_FIRE]=1;k[ZT_R159_NEXT]=1;k[ZT_R159_MAP]=1;
    assert(zt_r159_modern_bits(&c,k,NULL)==0xb0);
    memset(k,0,sizeof(k));k[ZT_R159_QUICK_TURN]=1;
    assert(zt_r159_modern_bits(&c,k,NULL)==0); /* no Genesis pad combo */
    memset(k,0,sizeof(k));zt_host_pad_init(&joy);joy.fd=3;joy.axis_count=4;joy.button_count=8;
    joy.axes[1]=-24000;joy.axes[0]=24000;joy.axes[3]=-25000;
    assert(zt_r159_modern_bits(&c,k,&joy)==0); /* strafe overrides walk+turn */
    joy.axes[0]=0;assert(zt_r159_modern_bits(&c,k,&joy)==0);
    joy.axes[1]=-8000;joy.axes[3]=0;
    assert(zt_r159_modern_bits(&c,k,&joy)==0);
    joy.buttons[2]=1;assert(zt_r159_modern_bits(&c,k,&joy)==0x10);
    joy.buttons[2]=0;
    assert(zt_r159_controls_save(&c,"/tmp/zt_r159_controls_test.cfg")==0);
    {ZTR159Controls b;zt_r159_controls_defaults(&b);
     b.scheme=1;b.deadzone_percent=50;
     assert(zt_r159_controls_load(&b,"/tmp/zt_r159_controls_test.cfg")==0);
     assert(b.deadzone_percent==c.deadzone_percent && b.scheme==c.scheme);
     assert(memcmp(b.key,c.key,sizeof c.key)==0);
     assert(memcmp(b.pad,c.pad,sizeof c.pad)==0);}
    remove("/tmp/zt_r159_controls_test.cfg");
    puts("R159 modern controls PASS");return 0;
}
