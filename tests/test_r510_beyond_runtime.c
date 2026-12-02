#include "../src/bzt/bzt_frontend_runtime.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static unsigned word(const uint8_t *p){return p[0]*256u+p[1];}
static void check(const char*path,int options){
 BZTFrontend*f=calloc(1,sizeof*f);assert(f);assert(!bzt_frontend_open(f,path,0));assert(f->phase==BZT_MENU_FADE);unsigned fade=0;
 while(f->phase==BZT_MENU_FADE){assert(++fade<=40);assert(!bzt_frontend_step(f,128));}assert(f->phase==BZT_MENU_READY&&f->release_gate);
 for(unsigned i=0;i<8;i++){assert(!bzt_frontend_step(f,128));}assert(f->phase==BZT_MENU_READY&&f->release_gate);
 assert(!bzt_frontend_step(f,0)&&!f->release_gate);
 uint32_t frame[320*224],after[320*224];assert(!zt_native_menu_vdp_frame(&f->vdp,frame,320,320,224));unsigned visible=0;for(unsigned i=0;i<320*224;i++)visible+=!!(frame[i]&0xffffffu);assert(visible>20000);
 assert(!bzt_frontend_step(f,2)&&f->selection==1&&f->moves==1);assert(word(f->vdp.vram+0xb800)==0x104);assert(!zt_native_menu_vdp_frame(&f->vdp,after,320,320,224));unsigned diff=0;for(unsigned i=0;i<320*224;i++)diff+=frame[i]!=after[i];assert(diff>0&&diff<1000);
 for(unsigned i=1;i<=45;i++){unsigned before=f->moves;assert(!bzt_frontend_step(f,2));assert(f->moves-before==(unsigned)(i>=21&&(i-21)%8==0));}
 assert(!bzt_frontend_step(f,0));if(f->selection!=(unsigned)options){assert(!bzt_frontend_step(f,1));assert(!bzt_frontend_step(f,0));}assert(f->selection==(unsigned)options);
 for(unsigned i=0;i<90;i++){assert(!bzt_frontend_step(f,0));}assert(f->zram[0x36]==f->zram[0x37]);assert(!f->z80.fault&&!f->unknown_io&&f->audio.frames_out>100000&&f->commands>0);
 if(f->profile->revision==BZT_PROTOTYPE_3M){assert(!bzt_frontend_step(f,128));assert(f->phase==(options?BZT_MENU_CONFIG:BZT_CHARACTER_FADE));assert(word(f->ram+0x874)==(options?2:1));}else{assert(bzt_frontend_step(f,128)==1);assert(f->phase==(options?BZT_MENU_OPTIONS:BZT_MENU_START));assert(word(f->ram+0x874)==(options?1:2));unsigned ticks=f->frames;assert(bzt_frontend_step(f,0)==1&&f->frames==ticks);}
 printf("PASS profile=%d target=%s fade=%u frames=%u cursor_moves=%u changed_pixels=%u visible_pixels=%u sound_bytes=%u sample_frames=%llu nonzero=%llu Z80_fault=%d\n",f->profile->revision,options?"Options":"Start",fade,f->frames,f->moves,diff,visible,f->commands,(unsigned long long)f->audio.frames_out,(unsigned long long)f->audio.nonzero_frames,f->z80.fault);
 bzt_frontend_close(f);free(f);
}
int main(int argc,char**argv){assert(argc==2||argc==3);for(int i=1;i<argc;i++)for(int o=0;o<2;o++)check(argv[i],o);return 0;}
