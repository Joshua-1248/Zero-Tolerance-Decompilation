#define main r550_previous_main
#include "test_r550_bzt_kick.c"
#undef main
int main(int argc,char**argv){assert(argc==2);for(unsigned ch=0;ch<3;ch++){
 BZTFrontend*f=cold(argv[1],ch);ZTR160Motion m={.enabled=1};for(unsigned i=0;i<40;i++)complete(f,0,&m);
 unsigned ammo=w(f->ram+0x1062);m.quick_kick=1;complete(f,16,&m);assert(f->modern.kick_phase==1&&w(f->ram+0x283a)==1&&w(f->ram+0x1062)==ammo-256);
 m.quick_kick=0;complete(f,0,&m);assert(f->modern.kick_phase==2&&w(f->ram+0x283a)==1);
 complete(f,16,&m);assert(f->modern.kick_phase==3&&w(f->ram+0x283a)==2&&w(f->ram+0x1062)==ammo-512);
 complete(f,0,&m);assert(f->modern.kick_phase==4);for(unsigned i=0;i<6;i++)complete(f,0,&m);assert(!f->modern.kick_phase&&!w(f->ram+0x283a)&&w(f->ram+0x1062)==ammo-512);done(f);
 }puts("PASS 3 live BULIGUN characters: concurrent Quick Kick and rapid firing, overlapping impacts, complete animation, exact ammo debit");return 0;}
