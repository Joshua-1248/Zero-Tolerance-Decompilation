#define main r547_historical_main
#include "test_r547_kind8.c"
#undef main
int main(int argc,char**argv){assert(argc==2);setbuf(stdout,NULL);
 for(unsigned ch=0;ch<3;ch++){
  BZTFrontend*f=cold(argv[1],ch);complete(f,0);for(unsigned i=0;i<32;i++)complete(f,0);
  unsigned ammo=w(f->ram+0x1062),peak=0;
  assert(ammo>=0x600);
  for(unsigned n=0;n<4;n++){
   complete(f,16);assert(w(f->ram+0x1062)==ammo-(n+1)*0x100);unsigned count=w(f->ram+0x283a);if(count>peak)peak=count;
   assert(count==(n?2:1)&&w(f->ram+0x1090)==2);
   complete(f,0);assert(w(f->ram+0x1062)==ammo-(n+1)*0x100);
  }
  for(unsigned i=0;i<6;i++)complete(f,0);
  assert(peak==2&&!w(f->ram+0x283a)&&!l(f->ram+0x283c)&&!w(f->ram+0x1090));
  printf("PASS char=%u four shots at two-tick intervals, peak=%u, all impacts expired, ammo=%x\n",ch,peak,w(f->ram+0x1062));close_f(f);
 }
 return 0;
}
