#ifndef ZT_NATIVE_SHARED_CARDINAL_R529_H
#define ZT_NATIVE_SHARED_CARDINAL_R529_H
#include "native_m68k_rt_r158.h"
/* The four axis-aligned ray paths have the same origin tests, scan and
 * hit bookkeeping. Layout describes the original instruction addresses,
 * not an alternative renderer. Direction order: north,east,south,west. */
typedef struct {uint32_t pc; int cell,bound,hit,cx,cy,texture,record,extra; unsigned dir; uint32_t face[3];} ZTCardinalLayout;
static inline ZTCardinalLayout zt_cardinal_layout(unsigned dir){
 static const uint32_t pc[]={0xbcd6,0xbdfe,0xbd6a,0xbe8e};
 static const int bound[]={-29132,-29128,-29130,-29126};
 static const uint32_t faces[4][3]={{0xc8a8,0xc910,0xc748},{0xc8a8,0xc97c,0xc788},{0xc97c,0xc842,0xc70e},{0xc842,0xc910,0xc7c4}};
 return (ZTCardinalLayout){pc[dir],-29166,bound[dir],-29064,-29178,-29176,-3130,-29076,0,dir,{faces[dir][0],faces[dir][1],faces[dir][2]}};
}
static inline void zt_cardinal_word(ZTCpu*c,unsigned reg,uint32_t v){c->d[reg]=(c->d[reg]&0xffff0000u)|(v&65535u);FLAGS_NZ(c,v,2);c->v=c->cf=0;}
static inline void zt_cardinal_byte(ZTCpu*c,unsigned reg,uint32_t v){c->d[reg]=(c->d[reg]&0xffffff00u)|(v&255u);FLAGS_NZ(c,v,1);c->v=c->cf=0;}
static inline void zt_cardinal_step(ZTCpu*c,uint32_t pc,unsigned dir,int bound){
 unsigned reg=(dir&1)?0:1;int neg=dir==0||dir==3;
 uint32_t amount=(dir&1)?1u:(uint32_t)(int32_t)(int16_t)c->d[2];
 STEP(c,pc,8);c->a[0]+=neg?0u-amount:amount;
 STEP(c,pc+2,4);uint32_t v=neg?SUB_FLAGS(c,c->d[reg]&65535u,1,2,1):ADD_FLAGS(c,c->d[reg]&65535u,1,2);c->d[reg]=(c->d[reg]&0xffff0000u)|(v&65535u);
 STEP(c,pc+4,12);(void)SUB_FLAGS(c,c->d[reg]&65535u,RD16(c,c->a[6]+(uint32_t)bound),2,0);
}
/* Entry at MOVE.L A0, last-hit field, following the duplicate test. */
static inline void zt_cardinal_record(ZTCpu*c,uint32_t pc,ZTCardinalLayout l){
 STEP(c,pc,16);WR32(c,c->a[6]+(uint32_t)l.hit,c->a[0]);FLAGS_NZ(c,c->a[0],4);c->v=c->cf=0;
 for(unsigned i=0;i<2;i++){
  STEP(c,pc+4+6*i,12);uint32_t v=ADD_FLAGS(c,c->d[i]&65535u,RD16(c,c->a[6]+(uint32_t)(i?l.cy:l.cx)),2);c->d[i]=(c->d[i]&0xffff0000u)|(v&65535u);
  STEP(c,pc+8+6*i,6);v=SHIFT_LSL(c,c->d[i]&65535u,8,2);c->d[i]=(c->d[i]&0xffff0000u)|(v&65535u);
 }
 STEP(c,pc+16,4);zt_cardinal_word(c,4,0);
 STEP(c,pc+18,8);zt_cardinal_byte(c,4,RD8(c,c->a[0]));
 STEP(c,pc+20,6);uint32_t v=SHIFT_LSL(c,c->d[4]&65535u,3,2);c->d[4]=(c->d[4]&0xffff0000u)|(v&65535u);
 STEP(c,pc+22,8);c->a[2]=c->a[6]+(uint32_t)l.texture;
 STEP(c,pc+26,8);c->a[2]+=(uint32_t)(int32_t)(int16_t)c->d[4];
 STEP(c,pc+28,16);WR32(c,c->a[6]+(uint32_t)l.record,c->a[2]);FLAGS_NZ(c,c->a[2],4);c->v=c->cf=0;
 if(l.extra){STEP(c,pc+32,16);WR32(c,c->a[6]+(uint32_t)l.extra,c->a[0]);FLAGS_NZ(c,c->a[0],4);c->v=c->cf=0;}
}
/* Scan from original cardinal entry to the original face tail or RTS.
 * Special tile processing is an existing cartridge-specific callback.
 * Return PC is the tail target or the RTS opcode; caller owns the RTS. */
static inline void zt_cardinal_run(ZTCpu*c,ZTCardinalLayout l,void(*special)(ZTCpu*),uint32_t*next,unsigned*visited,unsigned*steps){
 const unsigned d=l.dir,vertical=!(d&1),neg=d==0||d==3;
 const unsigned first=vertical?0x2e:0x2a,scan=first+10,hit=scan+22,record=hit+6;
 const unsigned tail=record+32+(l.extra?4:0),advance=tail+(l.extra?24:20),exit=advance+10;
 static const unsigned shapes[4][2]={{2,5},{2,3},{3,4},{4,5}};
 uint32_t p=l.pc;*next=0;*visited=*steps=0;
 STEP(c,p,4);zt_cardinal_word(c,0,0);STEP(c,p+2,4);zt_cardinal_word(c,1,0);
 STEP(c,p+4,16);c->a[0]=RD32(c,c->a[6]+(uint32_t)l.cell);
 STEP(c,p+8,8);zt_cardinal_byte(c,3,RD8(c,c->a[0]));
 STEP(c,p+10,10);if(CC_EQ(c))goto start;c->cycles-=2;
 STEP(c,p+12,14);zt_cardinal_byte(c,3,RD8(c,c->a[5]+(uint32_t)(int32_t)(int16_t)c->d[3]));
 STEP(c,p+16,10);if(CC_EQ(c))goto start;c->cycles-=2;
origin:
 STEP(c,p+18,8);(void)SUB_FLAGS(c,c->d[3]&255u,shapes[d][0],1,0);
 STEP(c,p+22,10);if(CC_EQ(c))goto found;c->cycles-=2;
 STEP(c,p+24,8);(void)SUB_FLAGS(c,c->d[3]&255u,shapes[d][1],1,0);
 STEP(c,p+28,10);if(CC_EQ(c))goto found;c->cycles-=2;
 STEP(c,p+30,8);(void)SUB_FLAGS(c,c->d[3]&255u,6,1,0);
 STEP(c,p+34,10);if(CC_CS(c))goto start;c->cycles-=2;
 STEP(c,p+36,18);PUSH32(c,p+40);special(c);if(c->fault)return;
 STEP(c,p+40,10);if(CC_NE(c))goto origin;c->cycles-=2;
start:
 if(vertical){STEP(c,p+42,8);zt_cardinal_word(c,2,32);}
 zt_cardinal_step(c,p+first,d,l.bound);if(c->fault)return;(*steps)++;
 STEP(c,p+first+8,10);if(neg?CC_LT(c):CC_GT(c))goto done;c->cycles-=2;
loop:
 (*visited)++;
 STEP(c,p+scan,8);zt_cardinal_byte(c,3,RD8(c,c->a[0]));
 STEP(c,p+scan+2,10);if(CC_EQ(c))goto more;c->cycles-=2;
 STEP(c,p+scan+4,14);zt_cardinal_byte(c,3,RD8(c,c->a[5]+(uint32_t)(int32_t)(int16_t)c->d[3]));
 STEP(c,p+scan+8,10);if(CC_EQ(c))goto more;c->cycles-=2;
 STEP(c,p+scan+10,8);(void)SUB_FLAGS(c,c->d[3]&255u,6,1,0);
 STEP(c,p+scan+14,10);if(CC_CS(c))goto found;c->cycles-=2;
 STEP(c,p+scan+16,18);PUSH32(c,p+scan+20);special(c);if(c->fault)return;
 STEP(c,p+scan+20,10);if(CC_EQ(c))goto more;c->cycles-=2;
found:
 STEP(c,p+hit,18);(void)SUB_FLAGS(c,c->a[0],RD32(c,c->a[6]+(uint32_t)l.hit),4,0);
 STEP(c,p+hit+4,10);if(CC_EQ(c))goto done;c->cycles-=2;
 zt_cardinal_record(c,p+record,l);if(c->fault)return;
 for(unsigned i=0;i<2;i++){
  unsigned at=tail+i*(l.extra?10:8);
  STEP(c,p+at,8);(void)SUB_FLAGS(c,c->d[3]&255u,shapes[d][i],1,0);
  STEP(c,p+at+4,10);
  if(CC_EQ(c)){if(l.extra){c->cycles-=2;STEP(c,p+at+6,10);}*next=l.face[i];return;}
  if(!l.extra)c->cycles+=2;
 }
 STEP(c,p+tail+(l.extra?20:16),10);*next=l.face[2];return;
more:
 zt_cardinal_step(c,p+advance,d,l.bound);if(c->fault)return;(*steps)++;
 STEP(c,p+advance+8,10);if(neg?CC_GE(c):CC_LE(c))goto loop;c->cycles-=2;
done:
 *next=p+exit;
}
#endif
