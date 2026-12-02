#include "bzt/bzt_enemy_sprite_r564.h"
#include "bzt/bzt_renderer_setup.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static unsigned w(const uint8_t*r,unsigned a){return ((unsigned)r[a]<<8)|r[a+1];}
static void reference(const uint8_t*rom,uint8_t*r,BZTEnemyPart564 t,unsigned depth,unsigned shade){
 unsigned rows=(unsigned)w(rom,0x101fc+4*t.height)*65536u+w(rom,0x101fe +4*t.height),off=0;
 for(unsigned i=0;i<t.width;i++){
  if(t.width<16)off+=w(rom,0x10fea +32*t.width+2*i);else off=32*(i*16/t.width);
  int x=t.x+(int)i;if(x<0||x>=128||depth<w(r,0x8a4a+2*x))continue;
  unsigned src=t.source+(t.flip?480-off:off);
  for(unsigned j=0;j<t.height;j++){int y=t.y+(int)j;if(y<0||y>=80)continue;unsigned v=rom[src+rom[rows+j]];if(v)r[0x624a+80*((unsigned)x&~3u)+(x&3)+4*(unsigned)y]=rom[shade+v];}
 }
}
/* Independently walk the ROM dispatcher using just the instruction forms
 * present there. This checks every state/timer byte and sign of health. */
static int dispatch_ref(const uint8_t*r,unsigned pc,unsigned state,unsigned timer,int16_t health,unsigned*anim,int*phase){
 unsigned d7=0,d0=0,d2=0;int eq=0,mi=0;
 for(unsigned steps=0;steps<60;steps++){
  unsigned op=w(r,pc);pc+=2;
  if(op==0x1e28){unsigned a=w(r,pc);pc+=2;assert(a==0x38||a==0x39);d7=a==0x38?state:timer;}
  else if(op==0x0c07){eq=d7==w(r,pc);pc+=2;}
  else if((op&0xff00)==0x6700||(op&0xff00)==0x6b00){int take=(op&0xff00)==0x6700?eq:mi;int disp=(int8_t)op;if(!disp){disp=(int16_t)w(r,pc);if(!take)pc+=2;}if(take)pc=(unsigned)((int)pc+disp);}
  else if(op==0x4a68){assert(w(r,pc)==0x3a);pc+=2;mi=health<0;}
  else if(op==0x303c){d0=w(r,pc);pc+=2;}
  else if(op==0x343c){d2=w(r,pc);pc+=2;}
  else if(op==0x4ef9){assert(w(r,pc)==1&&w(r,pc+2)==0xf982);*anim=d0;*phase=(int16_t)d2;return 1;}
  else if(op==0x4e75)return 0;
  else assert(!"unexpected opcode");
 }
 assert(!"dispatcher did not finish");return -1;
}
int main(int argc,char**argv){assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f);uint8_t*rom=malloc(3145728),*ram=calloc(65536,1),*expected=malloc(65536),*before=malloc(65536);assert(rom&&ram&&expected&&before&&fread(rom,1,3145728,f)==3145728);fclose(f);
 ZTCpu c={0};c.ram=ram;c.rom=rom;c.rom_len=3145728;unsigned a=BZT_R552_POOL,dispatch=0,frames=0,plans=0,draws=0,flipped=0;const BZTProfile*p=bzt_profile(BZT_PROTOTYPE_3M);
 for(unsigned s=0;s<256;s++)for(unsigned t=0;t<256;t++)for(int h=-1;h<=1;h++){
  unsigned aa=0,ba=0;int ap=0,bp=0;int x=bzt_r564_enemy_dispatch(s,t,h,&aa,&ap),y=dispatch_ref(rom,0x15962,s,t,h,&ba,&bp);assert(x==y&&(!x||(aa==ba&&ap==bp)));dispatch++;
 }
 for(unsigned k=0;k<2;k++){
  unsigned bank=k?0x1848e2:0x164820,root=bank+2,tiles=root+w(rom,root);WR16(&c,a+4,0xdd);WR32(&c,a+0x12,k?0x164d8:0x15962);WR32(&c,a+0x46,bank);
  for(unsigned anim=0;anim<w(rom,bank);anim++){
   unsigned group=root+w(rom,root+2+2*anim);
   for(unsigned dir=0;dir<w(rom,group);dir++){
    unsigned seq=group+w(rom,group+2+2*dir);
    for(unsigned phase=0;phase<=w(rom,seq);phase++){
     BZTEnemyFrame564 fr;assert(!bzt_r564_frame_lookup(&c,bank,anim,dir,phase,&fr));assert(fr.frame==seq+2+54*phase&&fr.tiles==tiles&&fr.phase==phase);frames++;
     for(unsigned scale=16;scale<=256;scale*=2){
      WR16(&c,a+0x28,(uint16_t)-32);WR16(&c,0xff0e28,0);WR16(&c,0xff11b4,0);BZTEnemySprite564 s;assert(!bzt_r564_sprite_plan(&c,a,(BZTActorProjection553){scale,64},fr,&s));const uint8_t*r=rom+fr.frame;assert(s.count==r[4]*r[5]);unsigned tw=r[2]*scale/32,th=r[3]*scale/16;int x=64-(int)(tw*r[4]/2),y=40+(int)(scale/2)-(int)(th*r[5]);
      for(unsigned i=0;i<s.count;i++){unsigned j=i/r[4],col=i%r[4],index=j*4+col;BZTEnemyPart564 z=s.part[i];assert(z.source==tiles+512*w(rom,fr.frame+22+2*index)&&z.flip==r[6+index]&&z.x==x+(int)(col*tw)&&z.y==y+(int)(j*th)&&z.width==tw&&z.height==th);flipped+=z.flip;}
      plans++;
     }
    }
   }
  }
  /* Every direction at three speeds and five states, with exact pixel
   * reference and guards for unsupported shade modes. */
  const int vx[]={-64,64,0,0},vy[]={0,0,64,-64};const unsigned states[]={0,1,2,5,6};
  for(unsigned d=0;d<4;d++)for(unsigned sp=1;sp<=3;sp++)for(unsigned s=0;s<5;s++)for(unsigned scale=16;scale<=128;scale*=2){
   memset(ram,0,65536);memcpy(ram+0x3d10,rom+0x97a40,56);WR32(&c,0xff3d48,RD32(&c,0xff3d1c));WR16(&c,0xff1094,0xffff);WR16(&c,0xff1096,0xffff);WR16(&c,a+4,0xdd);WR32(&c,a+0x12,k?0x164d8:0x15962);WR32(&c,a+0x46,bank);WR16(&c,a+0x24,0x1100);WR16(&c,a+0x26,0x1000);WR16(&c,0xff0dfa,0x1000);WR16(&c,0xff0dfc,0x1000);WR16(&c,a+0x28,(uint16_t)-32);WR16(&c,a+0x2e,vx[d]*sp);WR16(&c,a+0x30,vy[d]*sp);WR8(&c,a+0x38,states[s]);WR8(&c,a+0x39,3);WR16(&c,a+0x3a,600);WR16(&c,a+0x40,32);memset(ram+0x624a,0x5a,10240);for(unsigned i=0;i<128;i++)WR16(&c,0xff8a4a+2*i,i%3?0:300);memcpy(before,ram,65536);memcpy(expected,ram,65536);ZTCpu n=c;n.ram=expected;BZTEnemySprite564 z;assert(bzt_r564_enemy_plan(&n,a,(BZTActorProjection553){scale,64},&z)==1);if(!s){assert(z.frame.direction==d);assert(RD16(&n,a+0x40)==32+64*sp);}else assert(z.frame.direction==0&&RD16(&n,a+0x40)==32);
   for(unsigned j=0;j<z.count;j++)reference(rom,expected,z.part[j],scale,RD32(&n,0xff3d48));
   assert(bzt_july_draw_wall_enemy_r564(p,rom,3145728,ram,a,scale,64)==1);assert(!memcmp(ram,expected,65536));draws++;
   memcpy(ram,before,65536);WR16(&c,0xff1094,0);memcpy(before,ram,65536);assert(bzt_july_draw_wall_enemy_r564(p,rom,3145728,ram,a,scale,64)==-1&&!memcmp(ram,before,65536));
  }
 }
 printf("PASS %u opcode-dispatch cases; %u original frames, %u geometry plans, %u flipped tile instances, %u detached pixel draws and transactional shade guards\n",dispatch,frames,plans,flipped,draws);free(rom);free(ram);free(expected);free(before);return 0;}
