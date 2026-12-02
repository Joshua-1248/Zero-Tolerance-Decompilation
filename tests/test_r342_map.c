#include "native_automap_zoom_r342.h"
#include "native_controls_r159.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static uint8_t ram[65536],rom[0xe33e];
static ZTNativeMenuVDP v;
static uint32_t frame[320*224],out[6400];
static void w(uint8_t *p,unsigned a,unsigned value){p[a]=value>>8;p[a+1]=value;}
int main(void){
 ZTR159Controls c;zt_r159_controls_defaults(&c);
 assert(c.key[ZT_R159_ZOOM_IN]=='='&&c.key[ZT_R159_ZOOM_OUT]=='-');
 assert(c.pad[ZT_R159_ZOOM_IN]==-1&&c.pad[ZT_R159_ZOOM_OUT]==-1);
 assert(ZT_R159_QUICKSAVE==14&&ZT_R159_QUICKLOAD==15);
 const char *cfg="/tmp/zt_r342_controls.cfg";
 FILE *f=fopen(cfg,"w");assert(f);fputs("scheme=1\nkey14=65474\npad15=9\n",f);assert(!fclose(f));
 assert(!zt_r159_controls_load(&c,cfg));assert(c.scheme==1&&c.key[14]==65474&&c.pad[15]==9&&c.key[16]=='='&&c.key[17]=='-');
 c.key[16]='i';c.pad[16]=11;c.pad[17]=-6;assert(!zt_r159_controls_save(&c,cfg));
 ZTR159Controls reload;zt_r159_controls_defaults(&reload);assert(!zt_r159_controls_load(&reload,cfg));assert(reload.key[16]=='i'&&reload.pad[16]==11&&reload.pad[17]==-6&&reload.pad[15]==9);remove(cfg);
 ZTHostGamepadR151 pad;zt_host_pad_init(&pad);pad.enabled=1;pad.fd=3;pad.button_count=16;pad.axis_count=4;
 zt_host_pad_event(&pad,1,11,1);assert(zt_host_pad_binding_down(c.pad[16],&pad));
 zt_host_pad_event(&pad,2,2,-32767);assert(zt_host_pad_binding_down(c.pad[17],&pad));
 assert(zt_r342_zoom_step(0,1,0)==1&&zt_r342_zoom_step(1,1,0)==1&&zt_r342_zoom_step(1,0,1)==0&&zt_r342_zoom_step(0,0,1)==-1&&zt_r342_zoom_step(-1,0,1)==-1&&zt_r342_zoom_step(0,1,1)==0);
 unsigned char keys[ZT_R159_ACTIONS]={0};keys[ZT_R159_ZOOM_IN]=1;ZTR160Motion m;uint8_t bits;
 zt_r160_modern_sample(&c,keys,NULL,&m,&bits);assert(!bits&&!m.forward&&!m.lateral&&!m.turn&&!m.jump&&!m.crouch&&!m.previous&&!m.quick_kick);
 v.reg[1]=0x40;v.reg[2]=0x30;v.reg[12]=1;v.reg[16]=1;
 w(ram,0x1024,0xff);w(ram,0x1026,0x7000);
 ram[0x7bc6+1]=1;rom[0xe23f]=1;
 w(v.cram,98,0x00ee);w(v.cram,100,0x000e);
 memset(v.vram+0x347*32,0x11,32);memset(v.vram+0x348*32,0x22,32);
 for(unsigned y=0;y<10;y++)for(unsigned x=0;x<10;x++)w(v.vram,0xc89a+y*128+x*2,0xe347);
 for(unsigned y=0;y<80;y++)for(unsigned x=0;x<80;x++)frame[(136+y)*320+104+x]=r342_color(&v,49);
 frame[(136+40)*320+104+40]=0xff00ff00u;
 ram[0x7000+6*32+6]=1;
 assert(zt_r342_automap(ram,rom,sizeof rom,&v,frame,320,16,16,1,out)==1);
 assert(out[32*80+32]==0xff00ff00u);
 assert(zt_r342_automap(ram,rom,sizeof rom,&v,frame,320,16,16,-1,out)==1);
 assert(out[0]==r342_color(&v,50));assert(out[40*80+40]==0xff00ff00u);
 assert(!zt_r342_automap(ram,rom,sizeof rom,&v,frame,320,16,16,0,out));
 v.reg[2]=0x38;v.reg[4]=6;assert(zt_r342_map_layout(&v));assert(zt_r342_automap(ram,rom,sizeof rom,&v,frame,320,16,16,-1,out));
 v.reg[4]=7;assert(!zt_r342_map_layout(&v));v.reg[4]=6;
 v.reg[1]=0;assert(!zt_r342_automap(ram,rom,sizeof rom,&v,frame,320,16,16,1,out));
 puts("PASS zoom controls, native bit isolation, bounds, original palette, wider map, marker, default/off bypass");
}
