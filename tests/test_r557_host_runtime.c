#define main r547_historical_main
#include "test_r547_kind8.c"
#undef main
int main(int argc,char**argv){assert(argc==2);setbuf(stdout,NULL);
 BZTFrontend*f=cold(argv[1],0);complete(f,0);for(unsigned i=0;i<32;i++)complete(f,0);
 unsigned ammo=w(f->ram+0x1062),n=f->gameplay_ticks,frames=f->frames,audio=f->audio_ticks;
 for(unsigned i=0;i<12;i++)assert(!bzt_frontend_wait_vblank(f));
 assert(f->gameplay_ticks==n&&f->frames==frames+12&&f->audio_ticks==audio+12&&w(f->ram+0x1062)==ammo);
 f->cheats.infinite_ammo=1;for(unsigned i=0;i<4;i++){complete(f,16);complete(f,0);assert(w(f->ram+0x1062)==ammo);}
 for(unsigned i=0;i<8;i++){complete(f,0);}
 f->cheats.infinite_ammo=0;complete(f,16);assert(w(f->ram+0x1062)==ammo-0x100);complete(f,0);
 puts("PASS idle VBlank advances audio without gameplay; infinite ammo preserves quantity through rapid fire; disabling restores debit");
 ZTR156ScenePose prev;unsigned heading;assert(bzt_frontend_pose(f,&prev,&heading));complete(f,4);complete(f,4);complete(f,4);
 BZTFrontend*scratch=calloc(1,sizeof *scratch),*before=malloc(sizeof *before);assert(scratch&&before);memcpy(before,f,sizeof *f);
 uint32_t *p=malloc(320*224*sizeof *p),*q=malloc(320*224*sizeof *q);assert(p&&q);assert(!bzt_frontend_present_pose(f,scratch,&prev,heading,1,p));assert(!bzt_frontend_present_pose(f,scratch,&prev,heading,.5,q));assert(!memcmp(before,f,sizeof *f));
 unsigned changed=0;for(unsigned i=0;i<320*224;i++)changed+=p[i]!=q[i];printf("PASS detached interpolation leaves all live state unchanged; changed pixels=%u\n",changed);assert(changed);
 free(scratch);free(before);free(p);free(q);
 unsigned options=bzt_frontend_host_options_get(f);f->audio.volume=37;f->audio.muted=1;
 assert(!bzt_frontend_restart(f,argv[1],0));wait(f,BZT_MENU_READY);assert(!f->gameplay_ticks&&f->audio.volume==37&&f->audio.muted==1&&bzt_frontend_host_options_get(f)==options);puts("PASS native restart returns to menu and retains audio settings");close_f(f);
 return 0;}
