#include "../src/bzt/bzt_frontend_runtime.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static unsigned w(const uint8_t*p){return p[0]*256u+p[1];}
static void step(BZTFrontend*f,unsigned key){assert(!bzt_frontend_step(f,(uint8_t)key));}
static void tap(BZTFrontend*f,unsigned key){step(f,key);step(f,0);}
static void ready(BZTFrontend*f){for(unsigned i=0;f->phase==BZT_MENU_FADE&&i<128;i++)step(f,0);assert(f->phase==BZT_MENU_READY);step(f,0);}
static void check_text(BZTFrontend*f,unsigned rom,unsigned dest){for(unsigned y=0;y<2;y++)for(unsigned x=0;f->rom[rom+x];x++){unsigned ch=f->rom[rom+x];assert(w(f->vdp.vram+dest+128*y+2*x)==w(f->rom+0x7bc44+4*(ch-32)+2*y));}}
int main(int argc,char**argv){assert(argc==2||argc==3);BZTFrontend*f=calloc(1,sizeof *f);assert(f);assert(!bzt_frontend_open(f,argv[1],0));assert(f->profile->revision==BZT_PROTOTYPE_3M);
 /* Decode original short and word branch displacements independently. */
 assert(w(f->rom+0x23b7e)==0x6700);assert(0x23b80+w(f->rom+0x23b80)==0x23b8c);assert(w(f->rom+0x23b82+2)==2&&w(f->rom+0x23b8c+2)==1);assert(w(f->rom+0x2240e)==0x6742&&0x22410+0x42==0x22452);
 ready(f);assert(w(f->ram+0x2a52)==0x41);tap(f,2);assert(w(f->ram+0x2a52)==0x41);tap(f,128);assert(f->phase==BZT_MENU_CONFIG&&f->selection==5&&w(f->ram+0x874)==2);
 assert(w(f->vdp.vram+0xb800)==0x114&&w(f->vdp.vram+0xb804)==0x84ae);
 unsigned labels[]={0x82210,0x8221a,0x82223,0x8222a,0x82231,0x82266},dest[]={0xc314,0xc414,0xc514,0xc614,0xc714,0xc914};for(unsigned i=0;i<6;i++)check_text(f,labels[i],dest[i]);
 if(argc==3)assert(!zt_native_menu_vdp_save_ppm(&f->vdp,argv[2],320,224));
 tap(f,2);assert(f->selection==0);tap(f,2);assert(f->selection==1);tap(f,64);assert(w(f->ram+0x16)==1);check_text(f,0x8224e,0xc426);tap(f,64);assert(w(f->ram+0x16)==0);check_text(f,0x8223d,0xc426);tap(f,64);assert(w(f->ram+0x16)==1);
 tap(f,2);assert(f->selection==2);tap(f,64);assert(!(w(f->ram+0x14)&1));check_text(f,0x8225e,0xc522);tap(f,64);assert(w(f->ram+0x14)&1);check_text(f,0x82262,0xc522);
 tap(f,2);assert(f->selection==3);tap(f,64);assert(!(w(f->ram+0x14)&2));check_text(f,0x8225e,0xc622);tap(f,64);assert(w(f->ram+0x14)&2);
 tap(f,2);assert(f->selection==4);tap(f,4);assert(w(f->ram+0x2a4e)==153&&!memcmp(f->ram+0x1024,"99",3));tap(f,8);assert(w(f->ram+0x2a4e)==0&&!memcmp(f->ram+0x1024,"00",3));tap(f,8);assert(w(f->ram+0x2a4e)==1);tap(f,64);assert(w(f->ram+0x14)==15);for(unsigned i=0;i<60;i++)step(f,0);
 tap(f,2);assert(f->selection==5);tap(f,128);ready(f);assert(w(f->ram+0x16)==1);assert(bzt_frontend_step(f,128)==1&&f->phase==BZT_MENU_PARENT&&f->next_pc==0x2245a&&w(f->ram+0x874)==1&&w(f->ram+0x2c5c)==1);
 printf("PASS actual July: native dispatcher, six ROM labels, cursor, player/music/voice toggles, sound ID wrap, valid sound test, return to main menu and parent boundary; frames=%u commands=%u sample_frames=%llu nonzero=%llu faults=%d\n",f->frames,f->commands,(unsigned long long)f->audio.frames_out,(unsigned long long)f->audio.nonzero_frames,f->z80.fault);
 bzt_frontend_close(f);free(f);return 0;}
