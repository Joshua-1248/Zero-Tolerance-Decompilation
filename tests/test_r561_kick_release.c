#define main r550_previous_main
#include "test_r550_bzt_kick.c"
#undef main
int main(int argc,char**argv){assert(argc==2);for(unsigned ch=0;ch<5;ch++){
 BZTFrontend*f=cold(argv[1],ch);ZTR160Motion m={.enabled=1};for(unsigned i=0;i<40;i++)complete(f,0,&m);
 m.quick_kick=1;complete(f,0,&m);assert(f->modern.kick_phase==1);
 unsigned ticks=f->gameplay_ticks;bzt_modern_sample(&f->modern,NULL);assert(f->modern.kick_phase==1&&!f->modern.motion.enabled&&!f->modern.kick_pending);
 assert(!bzt_frontend_audio_host_tick(f)&&f->gameplay_ticks==ticks&&f->modern.kick_phase==1);
 for(unsigned i=2;i<=4;i++){complete(f,0,NULL);assert(f->modern.kick_phase==i);}
 complete(f,0,NULL);assert(!f->modern.kick_phase);done(f);
 }puts("PASS 5 characters: active kick survives input release and paused audio tick; remaining phases complete with no input");return 0;}
