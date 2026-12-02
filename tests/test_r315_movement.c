/* Retail input-driven translational momentum comparison, original vs optional.
 * No-clip is deliberately enabled in this diagnostic to isolate acceleration
 * from map-specific wall collisions. No changes to original CPU translation. */
#define main r311_off_main
#include "test_r311_off_parity.c"
#undef main
static int s16(const uint8_t*p,unsigned a){return (int16_t)(256u*p[a]+p[a+1]);}
static unsigned n;
static struct {int f,l,ft,lt,height;} samples[64];
static void observe(ZTR158Game *p){if(n<64){samples[n].f=s16(p->head_ram,0xe82);samples[n].l=s16(p->head_ram,0xe86);samples[n].ft=s16(p->head_ram,0xe84);samples[n].lt=s16(p->head_ram,0xe88);samples[n].height=s16(p->head_ram,0xe1a);n++;}}
static void sample(ZTR160Motion m,unsigned b,unsigned count){
 assert(!zt_r158_game_modern_set(&g,&m)); n=0;
 for(unsigned i=0;i<600&&n<count;i++)step(b);
 assert(n>=count);
}
static int first_target(int target,unsigned axis){for(unsigned i=0;i<n;i++)if((axis?samples[i].lt:samples[i].ft)==target&&samples[i].height<=0)return axis?samples[i].l:samples[i].f;assert(0);return 0;}
static void test(unsigned ch,int enabled,int modern,int *start,int *stop,int *reverse,int *strafe){
 assert(!zt_r315_movement_set(&g,enabled));
 ZTR160Motion m={.enabled=modern};
 sample(m,0,18);
 assert(!samples[n-1].f&&!samples[n-1].l);
 int speed=ch==3?45:40,back=ch==3?-35:-20;
 m.forward=32767;sample(m,modern?0:1,6);*start=first_target(speed,0);
 assert(*start>0&&*start<=speed);
 for(unsigned i=0;i<n;i++)assert(samples[i].f<=speed);
 /* Same time at full input until reverse, no artificial velocity writes. */
 sample(m,modern?0:1,64);assert(samples[n-1].f==speed);
 m.forward=-32767;sample(m,modern?0:2,1);*reverse=first_target(back,0);
 sample(m,modern?0:2,64);assert(samples[n-1].f==back);
 m.forward=0;sample(m,0,1);*stop=first_target(0,0);
 sample(m,0,18);assert(!samples[n-1].f);
 if(modern){m.lateral=32767;sample(m,0,6);*strafe=first_target(40,1);assert(*strafe>0&&*strafe<=40);sample(m,0,64);assert(samples[n-1].l==40);m.lateral=0;sample(m,0,18);assert(!samples[n-1].l);}
 printf("ch=%u modern=%d enabled=%d start=%d reverse=%d release=%d strafe=%d\n",ch,modern,enabled,*start,*reverse,*stop,*strafe);
}
int main(int argc,char**argv){setvbuf(stdout,NULL,_IONBF,0);assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom&&fgetc(f)==EOF);fclose(f);assert(zt_test_is_exact_retail_rom(rom,sizeof rom));
 for(unsigned ch=0;ch<5;ch++){
  boot(ch);assert(!zt_r245_set_noclip(&g,1));assert(!zt_r165_game_set_options(&g,0,0,1,1,0));g.tick_hook=observe;
  for(int modern=0;modern<=1;modern++){int a[4]={0},b[4]={0};test(ch,0,modern,a,a+1,a+2,a+3);test(ch,1,modern,b,b+1,b+2,b+3);assert(b[0]>a[0]&&b[1]>a[1]&&b[2]<a[2]&&(!modern||b[3]>a[3]));}
  g.tick_hook=NULL;zt_r158_game_stop(&g);
 }
 puts("PASS all five characters, original and modern control forward, reverse, release, modern strafe");
}
