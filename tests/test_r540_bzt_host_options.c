#include "bzt/bzt_frontend_runtime.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
static void tick(BZTFrontend*f,unsigned b){assert(bzt_frontend_step(f,(uint8_t)b)>=0&&!f->z80.fault&&!f->unknown_io);}
static void wait_phase(BZTFrontend*f,BZTMenuPhase p){for(unsigned i=0;i<256&&f->phase!=p;i++)tick(f,0);assert(f->phase==p);}
static void idle(BZTFrontend*f,unsigned n){unsigned frames=f->frames,pc=f->next_pc;while(n--)assert(!bzt_frontend_audio_host_tick(f));assert(frames==f->frames&&pc==f->next_pc);}
static void check(BZTFrontend*f){unsigned old=f->ram[0x15];assert((old&3u)==bzt_frontend_host_options_get(f));assert(bzt_frontend_host_options_set(f,old&2u));assert(f->ram[0x15]==(old&~1u));idle(f,120);uint64_t nz=f->audio.nonzero_frames;idle(f,60);assert(f->audio.nonzero_frames==nz);assert(bzt_frontend_host_options_set(f,old&3u));idle(f,120);assert(f->audio.nonzero_frames>nz+40000);assert(bzt_frontend_host_options_set(f,(old&3u)^2u));assert(f->ram[0x15]==(old^2u));assert(bzt_frontend_host_options_set(f,old&3u));assert(f->ram[0x15]==old);assert(!bzt_frontend_host_options_set(f,4));}
int main(int argc,char**argv){assert(argc==2);BZTFrontend*f=calloc(1,sizeof *f);assert(f&&!bzt_frontend_open(f,argv[1],0));wait_phase(f,BZT_MENU_READY);idle(f,120);check(f);puts("PASS live host Music/Voice settings, menu: PCM silence/resume, flag preservation, unchanged gameplay frame/PC");tick(f,0);tick(f,128);wait_phase(f,BZT_CHARACTER_READY);tick(f,0);tick(f,128);wait_phase(f,BZT_GAME_BOUNDARY);printf("game pc=%x\n",f->next_pc);assert(f->next_pc==0x1744);idle(f,120);check(f);puts("PASS live host Music/Voice settings, gameplay boundary: PCM silence/resume, flag preservation, unchanged gameplay frame/PC");bzt_frontend_close(f);free(f);return 0;}
