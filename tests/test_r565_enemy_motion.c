#include "bzt/bzt_enemy_motion_r565.h"
#include "native_shared_leaves_r520.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
/* Independent reconstruction of the original axis fallback, corner
 * clearance and player-distance repulsion. Uses shared distance only. */
static int blocked(ZTCpu*c,int x,int y){unsigned t=RD8(c,0xffa5fa+32*(y/256)+x/256),p=RD8(c,0xffa4ea+t);return c->rom[0x1d5d0+p]!=0;}
static void reference(ZTCpu*c,int*x,int*y,int dx,int dy){int nx=*x,ny=*y;
 if(!blocked(c,nx+dx,ny+dy)){nx+=dx;ny+=dy;}
 else if(!blocked(c,nx,ny+dy))ny+=dy;
 else if(!blocked(c,nx+dx,ny))nx+=dx;
 if((nx&255)<32&&blocked(c,nx-256,ny))nx=(nx&~255)+32;
 else if((nx&255)>223&&blocked(c,nx+256,ny))nx=(nx&~255)+223;
 if((ny&255)<32&&blocked(c,nx,ny-256))ny=(ny&~255)+32;
 else if((ny&255)>223&&blocked(c,nx,ny+256))ny=(ny&~255)+223;
 int px=RD16(c,0xff0dfa),py=RD16(c,0xff0dfc),rx=nx-px,ry=ny-py;
 ZTCpu n={0};n.d[0]=(uint16_t)rx;n.d[1]=(uint16_t)ry;n.step_limit=64;zt_shared_00D7C0(&n,0xdfe4);assert(!n.fault);unsigned dist=(uint16_t)(n.d[0]+1);
 if(dist&&dist<32){nx=px+rx*32/(int)dist;ny=py+ry*32/(int)dist;}*x=nx;*y=ny;
}
int main(int argc,char**argv){assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f);uint8_t*rom=malloc(3145728),*ram=calloc(65536,1),*before=malloc(65536);assert(rom&&ram&&before&&fread(rom,1,3145728,f)==3145728);fclose(f);ZTCpu c={0};c.rom=rom;c.rom_len=3145728;c.ram=ram;
 uint32_t a;assert(bzt_r552_actor_allocate(&c,&a)==1);WR16(&c,a+4,0xdd);WR32(&c,a+0x16,0x15624);WR32(&c,a+0x12,0x15962);WR32(&c,a+0x46,0x164820);
 for(unsigned i=0;i<256;i++)WR8(&c,0xffa4ea+i,i);
 unsigned cases=0,stopped=0,slide=0,repelled=0;
 int frac[]={8,31,64,128,223,248};int delta[]={-25,0,25};
 for(unsigned pattern=0;pattern<16;pattern++)for(unsigned xi=0;xi<6;xi++)for(unsigned yi=0;yi<6;yi++)for(unsigned di=0;di<3;di++)for(unsigned dj=0;dj<3;dj++){
  memset(ram+0xa5fa,0,1024);int base=10*32+10;for(int oy=-1;oy<=1;oy++)for(int ox=-1;ox<=1;ox++)if(ox||oy)ram[0xa5fa+base+32*oy+ox]=(uint8_t)((pattern>>((ox+1+3*(oy+1))%4))&1);
  int x=2560+frac[xi],y=2560+frac[yi],nx=x,ny=y,dx=delta[di],dy=delta[dj];WR16(&c,a+0x24,x);WR16(&c,a+0x26,y);WR16(&c,0xff0dfa,1280);WR16(&c,0xff0dfc,1280);reference(&c,&nx,&ny,dx,dy);memcpy(before,ram,65536);BZTEnemyMotion565 m;assert(!bzt_r565_enemy_move(&c,a,dx,dy,&m));if(RD16(&c,a+0x24)!=(unsigned)nx||RD16(&c,a+0x26)!=(unsigned)ny){fprintf(stderr,"mismatch pattern %u x=%d y=%d dx=%d dy=%d got %u,%u expected %d,%d\n",pattern,x,y,dx,dy,RD16(&c,a+0x24),RD16(&c,a+0x26),nx,ny);return 1;}assert(m.dx==nx-x&&m.dy==ny-y);before[(a+0x24)&65535]=nx>>8;before[(a+0x25)&65535]=nx;before[(a+0x26)&65535]=ny>>8;before[(a+0x27)&65535]=ny;assert(!memcmp(ram,before,65536));cases++;if((dx||dy)&&!m.dx&&!m.dy)stopped++;if(dx&&dy&&(!m.dx||!m.dy)&&(m.dx||m.dy))slide++;
 }
 memset(ram+0xa5fa,0,1024);for(int dx=-30;dx<=30;dx+=5)for(int dy=-30;dy<=30;dy+=5){int x=2560+128+dx,y=2560+128+dy,nx=x,ny=y;WR16(&c,a+0x24,x);WR16(&c,a+0x26,y);WR16(&c,0xff0dfa,2688);WR16(&c,0xff0dfc,2688);reference(&c,&nx,&ny,0,0);BZTEnemyMotion565 m;assert(!bzt_r565_enemy_move(&c,a,0,0,&m)&&m.dx==nx-x&&m.dy==ny-y);repelled+=(m.dx||m.dy);cases++;}
 /* All 65536 wrapped differences for each audited speed cap. */
 for(int lim=18;lim<=25;lim+=7)for(unsigned d=0;d<65536;d++){int v=(int16_t)d;int q=v>=0?v/8:-((-v+7)/8);if(q>lim)q=lim;if(q< -lim)q=-lim;assert(bzt_r565_goal_axis((uint16_t)(0x8a00+d),0x8a00,lim)==q);}
 WR8(&c,a+0x53,1);memcpy(before,ram,65536);BZTEnemyMotion565 m;assert(bzt_r565_enemy_move(&c,a,1,1,&m)<0&&!memcmp(before,ram,65536));assert(stopped&&slide&&repelled);printf("PASS %u collision/movement fixtures, %u stopped, %u axis slides, %u player repulsions, 131072 signed goal-axis cases; optional callback guarded\n",cases,stopped,slide,repelled);free(rom);free(ram);free(before);return 0;}
