#include "bzt/bzt_frontend_runtime.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static unsigned w(const uint8_t*p){return ((unsigned)p[0]<<8)|p[1];}
static unsigned l(const uint8_t*p){return (w(p)<<16)|w(p+2);}
static int tick(BZTFrontend*f,unsigned b){int rc=bzt_frontend_step(f,(uint8_t)b);if(rc<0)fprintf(stderr,"FAULT phase=%d pc=$%x error=%d io=%u\n",f->phase,f->next_pc,f->error,f->unknown_io);assert(rc>=0);return rc;}
static void wait(BZTFrontend*f,BZTMenuPhase p){for(unsigned i=0;i<150&&f->phase!=p;i++)assert(!tick(f,0));assert(f->phase==p);}
static BZTFrontend*cold(const char*rom,unsigned ch){BZTFrontend*f=calloc(1,sizeof *f);assert(f&&!bzt_frontend_open(f,rom,0));wait(f,BZT_MENU_READY);tick(f,0);tick(f,128);wait(f,BZT_CHARACTER_READY);tick(f,0);for(unsigned i=0;i<ch;i++){tick(f,1);wait(f,BZT_CHARACTER_READY);tick(f,0);}assert(f->selection==ch);tick(f,128);wait(f,BZT_GAME_FIRST_VBLANK_WAIT);return f;}
static unsigned complete(BZTFrontend*f,unsigned buttons){unsigned n=f->gameplay_ticks;tick(f,buttons);for(unsigned i=0;i<4&&(f->phase==BZT_GAME_FRAME_AUTOMAP_WAIT||f->phase==BZT_GAME_FRAME_RENDER_WAIT);i++)tick(f,0);if(f->next_pc!=0x13e0||f->gameplay_ticks!=n+1){printf("STOP tick=%u PC=$%x phase=%d flag=%u q=$%x type=%u timer=%u\n",n,f->next_pc,f->phase,w(f->ram+2),l(f->ram+0x36),f->ram[0x1086],w(f->ram+0x108e));return 0;}return 1;}
static void check_digits(BZTFrontend*f,unsigned slot,unsigned qty){
 unsigned n=(qty+255)/256,one=n%10,ten=n/10;
 unsigned a=0x164148+24*(one/2)+2*(one&1),t=0x164148+24*(ten/2)+2*(ten&1);
 for(unsigned i=0;i<6;i++){
  assert(w(f->vdp.vram+0x9448+512*slot+4*i)==(n<10?0:w(f->rom+t+4*i)));
  assert(w(f->vdp.vram+0x944a+512*slot+4*i)==w(f->rom+a+4*i));
 }
}
int main(int argc,char**argv){assert(argc==2);setbuf(stdout,NULL);unsigned ticks=0,pickups=0,messages=0;
 for(unsigned ch=0;ch<5;ch++)for(unsigned mode=0;mode<6;mode++){
  BZTFrontend*f=cold(argv[1],ch);assert(complete(f,0));unsigned collected=0,shown=0;
  for(unsigned i=0;i<350;i++){
   unsigned b=mode==0?4:mode==1?8:mode==2?(i<25?1:4):mode==3?(i<25?1:8):mode==4?(i%60<30?5:8):(i%60<30?9:4);
   unsigned count=w(f->ram+0xe34),old[5],oldkind[5];
   for(unsigned k=0;k<5;k++){oldkind[k]=w(f->ram+0x1060+4*k);old[k]=w(f->ram+0x1062+4*k);}
   assert(complete(f,b)&&!f->unknown_io&&!f->z80.fault);ticks++;
   if(w(f->ram+0xe34)!=count){
    assert(w(f->ram+0xe34)==count+1);unsigned slot=5;
    for(unsigned k=0;k<5;k++)if(w(f->ram+0x1060+4*k)==8&&(oldkind[k]!=8||w(f->ram+0x1062+4*k)!=old[k])){assert(slot==5);slot=k;}
    assert(slot<5);unsigned qty=w(f->ram+0x1062+4*slot);assert(qty==old[slot]+0x600);
    check_digits(f,slot,qty);
    unsigned p=l(f->ram+0xe20),x=w(f->ram+0xdfa)>>8,y=w(f->ram+0xdfc)>>8;
    assert(p>=0xffb9fc&&p<0xfff9fc&&!f->ram[p&65535]&&!f->ram[0xa5fa+x+32*y]);
    assert(w(f->ram+0x910)>0&&l(f->ram+0x8d0)==0x20e06);collected++;pickups++;
    printf("PICKUP ch=%u mode=%u tick=%u slot=%u old=%u new=%u persistent=$%x\n",ch,mode,i,slot,old[slot],qty,p);
   }
   if(collected&&!shown&&w(f->ram+0x912)){
    assert(w(f->vdp.vram+0xca04)==w(f->rom+0x20a3c+2*('B'-32)));shown=1;messages++;
   }
  }
  if(mode>=4){assert(collected>=1&&shown);assert(!w(f->ram+0x910)&&!w(f->ram+0x912));}
  printf("PASS ch=%u mode=%u 350 ticks\n",ch,mode);bzt_frontend_close(f);free(f);
 }
 assert(ticks==10500&&pickups>=10&&messages==10);printf("PASS %u stress ticks, %u verified acquisitions, %u rendered pickup messages\n",ticks,pickups,messages);return 0;}
