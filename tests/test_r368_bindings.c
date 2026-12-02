#define _POSIX_C_SOURCE 200809L
#include "native_controls_r159.h"
#include <assert.h>
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
int main(void){
 ZTR159Controls c,d;zt_r159_controls_defaults(&c);assert(ZT_R159_ACTIONS==22);assert(ZT_R159_ZOOM_OUT==17);
 assert(c.key[18]=='l'&&c.key[19]=='n'&&c.key[20]=='b'&&c.key[21]=='t');
 for(unsigned i=18;i<22;i++){assert(c.pad[i]==-1);assert(!strstr(zt_r159_action_name(i),"Invalid"));}
 char path[]="/tmp/zt-r368-binding-XXXXXX";int fd=mkstemp(path);assert(fd>=0);FILE*f=fdopen(fd,"w");assert(f);fputs("scheme=1\nkey0=105\nkey1=108\npad17=10\n",f);assert(!fclose(f));assert(!zt_r159_controls_load(&c,path));assert(c.scheme==1&&c.key[0]=='i'&&c.pad[17]==10&&c.key[21]=='t'&&c.key[1]=='l'&&c.key[18]==0);
 c.key[18]='u';c.key[19]=0;c.pad[18]=11;c.pad[19]=12;c.pad[20]=-10;c.pad[21]=13;
 assert(!zt_r159_controls_save(&c,path));zt_r159_controls_defaults(&d);assert(!zt_r159_controls_load(&d,path));assert(!memcmp(c.key,d.key,sizeof c.key)&&!memcmp(c.pad,d.pad,sizeof c.pad));unlink(path);
 unsigned char keys[ZT_R159_ACTIONS]={0};ZTR160Motion m;uint8_t bits;ZTHostGamepadR151 pad;zt_host_pad_init(&pad);pad.enabled=1;pad.fd=0;pad.axis_count=8;pad.button_count=16;
 for(unsigned i=18;i<22;i++){keys[i]=1;}
 pad.buttons[11]=pad.buttons[12]=pad.buttons[13]=1;
 zt_r160_modern_sample(&c,keys,&pad,&m,&bits);assert(!bits&&!m.forward&&!m.lateral&&!m.turn&&!m.quick_kick&&!m.jump&&!m.crouch&&!m.previous&&!m.quick_turn);
 unsigned held=0;pad.buttons[11]=0;assert(!zt_r368_pad_edge(&pad,11,&held));
 pad.buttons[11]=1;pad.tap_buttons[11]=1;assert(zt_r368_pad_edge(&pad,11,&held));
 pad.tap_buttons[11]=0;assert(!zt_r368_pad_edge(&pad,11,&held));
 pad.buttons[11]=0;assert(!zt_r368_pad_edge(&pad,11,&held));
 pad.tap_buttons[11]=1;assert(zt_r368_pad_edge(&pad,11,&held)&&!held);
 pad.tap_buttons[11]=0;assert(!zt_r368_pad_edge(&pad,11,&held));
 pad.axes[4]=32767;assert(zt_r368_pad_edge(&pad,-11,&held));assert(!zt_r368_pad_edge(&pad,-11,&held));
 pad.axes[4]=0;assert(!zt_r368_pad_edge(&pad,-11,&held));
 puts("PASS R368 defaults, config compatibility, persistence, no Genesis input leakage");return 0;
}
