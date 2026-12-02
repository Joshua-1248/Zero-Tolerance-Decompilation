#include "../src/bzt/bzt_frontend_runtime.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static unsigned w(const uint8_t*p){return p[0]*256u+p[1];}
static void tick(BZTFrontend*f,unsigned buttons){int rc=bzt_frontend_step(f,buttons);if(rc)fprintf(stderr,"phase=%d error=%d next=%x\n",f->phase,f->error,f->next_pc);assert(!rc);}
static void wait_phase(BZTFrontend*f,BZTMenuPhase phase){for(unsigned i=0;i<128&&f->phase!=phase;i++)tick(f,0);assert(f->phase==phase);tick(f,0);}
static void panel(BZTFrontend*f,unsigned sel,unsigned p){unsigned base=w(f->rom+0x7af04+sel*2),ptr=(w(f->rom+0x7aef0+4*sel)<<16)|w(f->rom+0x7aef2+4*sel),dest=0xe102+0x1000*p;for(unsigned y=0;y<11;y++)for(unsigned x=0;x<16;x++)assert(w(f->vdp.vram+dest+128*y+2*x)==(uint16_t)(base+w(f->rom+ptr+32+2*(16*y+x))));unsigned a=0x7b5e4+318*sel;for(unsigned x=0;x<17;x++)assert(w(f->vdp.vram+0xe0a4+0x1000*p+2*x)==w(f->rom+0x7bc44+4*(f->rom[a+x]-32)));}
int main(int argc,char**argv){assert(argc==2||argc==3);BZTFrontend*f=calloc(1,sizeof *f);assert(f&&!bzt_frontend_open(f,argv[1],0));assert(f->profile->revision==BZT_PROTOTYPE_3M);wait_phase(f,BZT_MENU_READY);tick(f,128);assert(f->phase==BZT_CHARACTER_FADE);assert(!memcmp(f->ram+0x2c48,"\xb3\x21\xac\xd3\xe5\x42\x13",7));assert(f->ram[0x2c45]==100&&f->ram[0x2c46]==0&&f->ram[0x2c47]==0);for(unsigned i=0;i<5;i++)assert(f->ram[0x2c36+i]==1);for(unsigned i=0;i<10;i++)assert(f->ram[0x2c3b+i]==0);
 wait_phase(f,BZT_CHARACTER_READY);panel(f,0,0);if(argc==3)assert(!zt_native_menu_vdp_save_ppm(&f->vdp,argv[2],320,224));
 unsigned scroll=0;for(unsigned i=0;i<10;i++){int delta=i<5?8:-8;unsigned expected=i<5?(i+1)%5:(14-i)%5;tick(f,i<5?1:2);assert(f->phase==BZT_CHARACTER_SCROLL&&f->selection==expected);panel(f,expected,(i+1)%2);for(unsigned j=0;j<32;j++){tick(f,0);scroll=(uint16_t)(scroll+delta);assert(w(f->ram+0x2a4e)==scroll);assert(w(f->vdp.vsram)==(scroll&0x7ff));assert(w(f->vdp.vram+0xb800)==((0xa8+511-scroll)&511));}assert(f->phase==BZT_CHARACTER_READY);}
 tick(f,128);assert(f->phase==BZT_CHARACTER_EXIT_FADE);for(unsigned i=0;i<128&&f->phase!=BZT_GAME_GRAPHICS_WAIT;i++)tick(f,0);assert(f->phase==BZT_GAME_GRAPHICS_WAIT&&f->next_pc==0x28c4);assert(!f->z80.fault&&!f->unknown_io);
 unsigned base=(w(f->rom+0x97198)<<16)|w(f->rom+0x9719a),source=base+w(f->rom+base+4),width=f->rom[base+2],height=f->rom[base+3],cells=width*height;
 assert(f->campaign_map.base==base&&f->campaign_map.floor_count==w(f->rom+base)&&f->campaign_floor.width==width&&f->campaign_floor.height==height);
 assert(!memcmp(f->ram+0xb9fc,f->rom+source,cells));unsigned marker=0;while(marker<=cells&&f->ram[0xa4ea+f->ram[0xb9fc+marker]]!=0x77)marker++;
 assert(f->campaign_floor.spawn_index==(marker<=cells?marker:1));assert(w(f->ram+0xdfa)==f->campaign_floor.local_x_q8&&w(f->ram+0xdfc)==f->campaign_floor.local_y_q8);
 assert(w(f->ram+0xdf2)==100&&w(f->ram+0x105e)==0&&w(f->ram+0x108e)==32);
 for(unsigned i=0;i<5;i++)assert(w(f->ram+0x1094+2*i)==(i==3?7:65535));
 for(unsigned i=0;i<8;i++)assert(w(f->ram+0x1060+4*i)==(i==0?8:i==7?3:0));
 assert(!memcmp(f->ram+0x3d10,f->rom+0x97a40,56));
 for(unsigned y=0;y<32;y++)assert(!memcmp(f->ram+0xa5fa+32*y,f->rom+source+(y+f->campaign_floor.window_y)*width+f->campaign_floor.window_x,32));
 for(unsigned i=0;i<0x1600;i++)assert(f->ram[0x123a+i]==0);
 assert(w(f->ram+0x283a)==0&&w(f->ram+0x283c)==0&&w(f->ram+0x283e)==0&&w(f->ram+0x1020)==0);
 assert(w(f->ram+0x0e0e)==w(f->rom+0x7a4e)&&w(f->ram+0x0e10)==w(f->rom+0x7a50));
 for(unsigned i=0;i<30;i++)assert(f->ram[0x5da8+8*i]==255);
 assert(w(f->ram+0x0ede)==16&&w(f->ram+0x104e)==0xff&&w(f->ram+0x1050)==0xa5fa);
 assert(f->ram[0x06f2]==(unsigned)((const uint8_t*)memchr(f->ram+0xa4ea,0x85,256)-(f->ram+0xa4ea)));
 printf("PASS native campaign setup: region=%u floor=%u dimensions=%ux%u packed=%u marker=%u camera=(%u,%u) local=(%04x,%04x) next=$%x\n",f->campaign_map.region,f->campaign_floor.floor,width,height,f->campaign_map.packed_bytes,f->campaign_floor.spawn_index,f->campaign_floor.window_x,f->campaign_floor.window_y,f->campaign_floor.local_x_q8,f->campaign_floor.local_y_q8,f->next_pc);printf("PASS July: blank password, cold roster, five character panels, 10 transitions / 320 scroll frames, confirmation through $E20 and campaign setup; frames=%u samples=%llu nonzero=%llu\n",f->frames,(unsigned long long)f->audio.frames_out,(unsigned long long)f->audio.nonzero_frames);bzt_frontend_close(f);free(f);return 0;}
