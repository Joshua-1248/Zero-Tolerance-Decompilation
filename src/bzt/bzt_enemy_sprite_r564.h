#ifndef ZT_BZT_ENEMY_SPRITE_R564_H
#define ZT_BZT_ENEMY_SPRITE_R564_H
#include "bzt_actor_projection_r553.h"
#include "native_shared_direct_sprite_r548.h"
/* July $15962/$164D8 are identical animation dispatchers. $1F982
 * resolves the selected animation/direction and $1FC28 draws a grid of
 * 16x32 source tiles from a 54-byte frame. Only the two wall enemy
 * descriptor banks and their 1/4-direction layouts are admitted here. */
typedef struct {uint32_t frame,tiles;uint16_t phase;uint8_t animation,direction;} BZTEnemyFrame564;
typedef struct {uint32_t source;int16_t x,y;uint16_t width,height;uint8_t flip;} BZTEnemyPart564;
typedef struct {BZTEnemyFrame564 frame;unsigned count;BZTEnemyPart564 part[16];} BZTEnemySprite564;
static inline int bzt_r564_enemy_dispatch(unsigned state,unsigned timer,int16_t health,unsigned*anim,int*phase){
 if(!anim||!phase)return -1;
 switch(state){
 case 2:*anim=health<0?5:7;*phase=1;break;
 case 5:if(timer<1||timer>7)return 0;if(timer>=6){*anim=7;*phase=1;}else{*anim=6;*phase=timer>=4?1:5-(int)timer;}break;
 case 6:if(timer<1||timer>5)return 0;*anim=3;*phase=6-(int)timer;break;
 case 1:if(timer<1||timer>9)return 0;*anim=2;*phase=timer<=2||timer>=8?1:timer==5?3:2;break;
 default:*anim=0;*phase=-1;break;
 }
 return 1;
}
static inline int bzt_r564_span(const ZTCpu*c,uint32_t addr,unsigned n){return c&&c->rom&&addr<=c->rom_len&&n<=c->rom_len-addr;}
static inline int bzt_r564_frame_lookup(ZTCpu*c,uint32_t bank,unsigned anim,unsigned dir,int phase,BZTEnemyFrame564*out){
 if(!out||(bank!=0x164820u&&bank!=0x1848e2u)||!bzt_r564_span(c,bank,20)||anim>=RD16(c,bank))return -1;
 uint32_t root=bank+2, tiles=root+(int16_t)RD16(c,root), group=root+(int16_t)RD16(c,root+2+2*anim);
 if(!bzt_r564_span(c,group,2))return -1;
 unsigned directions=RD16(c,group);if((directions!=1&&directions!=4)||dir>=directions||!bzt_r564_span(c,group,2+2*directions))return -1;
 uint32_t seq=group+(int16_t)RD16(c,group+2+2*dir);if(!bzt_r564_span(c,seq,2))return -1;
 unsigned last=RD16(c,seq);if(last>7||phase<0||phase>(int)last)return -1;
 uint32_t frame=seq+2+54u*(unsigned)phase;if(!bzt_r564_span(c,frame,54)||frame+54>tiles)return -1;
 *out=(BZTEnemyFrame564){frame,tiles,(uint16_t)phase,(uint8_t)anim,(uint8_t)dir};return 0;
}
/* Geometry is the $1FC32..$1FCBA arithmetic. Tile flags are stored
 * separately from the 16 big-endian tile indices; rows have stride 4. */
static inline int bzt_r564_sprite_plan(ZTCpu*c,uint32_t a,BZTActorProjection553 p,BZTEnemyFrame564 f,BZTEnemySprite564*out){
 if(!c||!c->ram||!out||p.scale>300||bzt_r552_slot(a,BZT_R552_POOL,BZT_R552_STRIDE)<0||!bzt_r564_span(c,f.frame,54))return -1;
 const uint8_t*r=c->rom+f.frame;unsigned cols=r[4],rows=r[5];if(!cols||cols>4||!rows||rows>4||r[0]>2||r[1]>2)return -1;
 unsigned w=r[2]*p.scale/32,h=r[3]*p.scale/16;if(h>93)return -1; /* Both audited banks: max 5*300/16. */
 int16_t rel=(int16_t)(RD16(c,0xff0e28)-RD16(c,0xff11b4)-RD16(c,a+0x28));
 int x=p.center,y=40+((int32_t)rel*p.scale>>6);
 if(r[0])x-=r[0]==1?(int)(cols*w/2):(int)(cols*w);
 if(r[1])y-=r[1]==1?(int)(rows*h/2):(int)(rows*h);
 BZTEnemySprite564 s={0};s.frame=f;
 for(unsigned j=0;j<rows;j++)for(unsigned i=0;i<cols;i++){
  unsigned k=j*4+i;uint32_t src=f.tiles+512u*RD16(c,f.frame+22+2*k);if(r[6+k]>1||!bzt_r564_span(c,src,512))return -1;
  s.part[s.count++]=(BZTEnemyPart564){src,(int16_t)(x+i*w),(int16_t)(y+j*h),(uint16_t)w,(uint16_t)h,r[6+k]};
 }
 *out=s;return 0;
}
static inline int bzt_r564_distance(int16_t x,int16_t y){ZTCpu n={0};n.d[0]=(uint16_t)x;n.d[1]=(uint16_t)y;n.step_limit=64;zt_shared_00D7C0(&n,0xdfe4u);return n.fault?-1:(int)(uint16_t)n.d[0];}
/* Resolve the original direction and explicit/walking animation frame.
 * Returns 0 for an original no-draw branch, -1 for unsupported/corrupt
 * state, 1 for a planned sprite. Walking changes accumulator +$40 only
 * after successful planning, just as the original draw callback does. */
static inline int bzt_r564_enemy_plan(ZTCpu*c,uint32_t a,BZTActorProjection553 p,BZTEnemySprite564*out){
 if(!c||!c->ram||!out||bzt_r552_slot(a,BZT_R552_POOL,BZT_R552_STRIDE)<0||RD16(c,a+4)!=0xdd)return -1;
 uint32_t callback=RD32(c,a+0x12),bank=RD32(c,a+0x46);if(!((callback==0x15962&&bank==0x164820)||(callback==0x164d8&&bank==0x1848e2)))return -1;
 unsigned anim;int phase;int rc=bzt_r564_enemy_dispatch(RD8(c,a+0x38),RD8(c,a+0x39),(int16_t)RD16(c,a+0x3a),&anim,&phase);if(rc<=0)return rc;
 uint32_t root=bank+2,group=root+(int16_t)RD16(c,root+2+2*anim);unsigned dirs=RD16(c,group),dir=0;
 int16_t vx=(int16_t)RD16(c,a+0x2e),vy=(int16_t)RD16(c,a+0x30);
 int speed=bzt_r564_distance(vx,vy);if(speed<0)return -1;
 if(dirs==4){
  int16_t dx=(int16_t)(RD16(c,a+0x24)-RD16(c,0xff0dfa)),dy=(int16_t)(RD16(c,a+0x26)-RD16(c,0xff0dfc));
  int dist=bzt_r564_distance(dx,dy);if(dist<0||dist>=32767||speed>=32767)return -1;
  int32_t dot=(int32_t)((uint32_t)((int32_t)dx*vx)+(uint32_t)((int32_t)dy*vy));
  int32_t cross=(int32_t)((uint32_t)((int32_t)dy*vx)-(uint32_t)((int32_t)dx*vy));
  int32_t q=dot/(dist+1);if(q<-32768||q>32767)return -1;q=q*256/(speed+1);if(q<-32768||q>32767)return -1;
  dir=q>=155?1:q<=-155?0:cross<0?2:3;
 }else if(dirs!=1)return -1;
 uint32_t seq=group+(int16_t)RD16(c,group+2+2*dir);unsigned last=RD16(c,seq);if(last>7)return -1;
 uint16_t accumulator=RD16(c,a+0x40);int advance=0;
 if(phase<0){phase=0;if(last&&speed>=4){accumulator=(uint16_t)(accumulator+speed);phase=RD8(c,0x1fb28+32*(last-1)+((accumulator>>3)&31));advance=1;}}
 else if((unsigned)phase>last)phase=0;
 BZTEnemyFrame564 f;if(bzt_r564_frame_lookup(c,bank,anim,dir,phase,&f)||bzt_r564_sprite_plan(c,a,p,f,out))return -1;
 if(advance)WR16(c,a+0x40,accumulator);
 return 1;
}
#endif
