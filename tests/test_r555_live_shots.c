#define main r547_historical_main
#include "test_r547_kind8.c"
#undef main
int main(int argc,char**argv){assert(argc==2);setbuf(stdout,NULL);
 for(unsigned ch=0;ch<3;ch++){
  BZTFrontend*f=cold(argv[1],ch);complete(f,0);for(unsigned i=0;i<32;i++)complete(f,0);
  for(unsigned n=0;n<3;n++){
   ZTCpu c={0};c.ram=f->ram;c.rom=f->rom;c.rom_len=f->size;uint32_t pc=0x14620;BZTShot555 plan;
   int rc=bzt_r555_shot_plan(&c,&pc,&plan);printf("char=%u shot=%u preflight rc=%d pc=%x hit=%d pos=%x,%x\n",ch,n,rc,pc,plan.allocate,plan.impact.x,plan.impact.y);printf("cell=%x map=%x pool=%d x=%x y=%x\n",l(f->ram+0xe20),l(f->ram+0x104e),bzt_r552_pool_valid(&c),w(f->ram+0xdfa),w(f->ram+0xdfc));assert(!rc&&plan.allocate);
   unsigned ammo=w(f->ram+0x1062);complete(f,16);assert(w(f->ram+0x1062)==ammo-0x100&&w(f->ram+0x1090)==2&&w(f->ram+0x283a)==1);
   uint32_t a=l(f->ram+0x283c);assert(a==BZT_R552_POOL&&w(f->ram+(a&65535)+0x24)==(unsigned)plan.impact.x&&w(f->ram+(a&65535)+0x26)==(unsigned)plan.impact.y);
   for(unsigned i=0;i<4;i++){complete(f,i<2?16:0);assert(w(f->ram+0x283a)==(i<3));assert(w(f->ram+0x1062)==ammo-0x100);}
   for(unsigned i=0;i<4;i++)complete(f,0);
   assert(!w(f->ram+0x1090)&&!l(f->ram+0x283c));
  }
  printf("PASS char=%u three live original-map shots, held input, ammo, impact expiry and recoil\n",ch);close_f(f);
 }
 return 0;
}
