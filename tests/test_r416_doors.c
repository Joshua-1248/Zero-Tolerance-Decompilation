#include "../new/multiplayer/zt_mp_gameplay.h"
#include "../src/native_m68k_rt_r158.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
extern void module_dispatch(ZTCpu *,uint32_t,uint32_t);
static uint8_t a[65536],b[65536],rom[2097152];
static ZtMpActorLife life;
static ZtMpActorPeer peers[36];
static ZtMpCombatResult result;
static void put(uint8_t*r,unsigned p,unsigned v){r[p]=v>>8;r[p+1]=v;}
static unsigned get(const uint8_t*r,unsigned p){return 256u*r[p]+r[p+1];}
static void lng(uint8_t*r,unsigned p,unsigned v){put(r,p,v>>16);put(r,p+2,v);}
static unsigned readlong(const uint8_t*r,unsigned p){return get(r,p)*65536u+get(r,p+2);}
static unsigned addr(unsigned floor,unsigned cell){return 0xff7cd6u+1024u*floor+cell;}
static void reset(void){memset(a,0,sizeof a);memset(&life,0,sizeof life);memset(peers,0,sizeof peers);lng(a,0xec2,0xff0ec6);a[0x28fc]=16;}
static void record(unsigned n,unsigned floor,unsigned cell,unsigned kind,unsigned timer){unsigned p=0xec6+14*n;lng(a,p,addr(floor,cell));put(a,p+4,timer);put(a,p+6,0x45);put(a,p+8,(cell%32)*256);put(a,p+10,(cell/32)*256);a[p+12]=kind;a[p+13]=n;a[addr(floor,cell)&65535u]=0x22;lng(a,0xec2,0xff0ec6+14*(n+1));}
static uint32_t rd(ZTCpu*c,uint32_t p,unsigned n){(void)c;(void)p;(void)n;return 0;}
static void wr(ZTCpu*c,uint32_t p,uint32_t v,unsigned n){(void)c;(void)p;(void)v;(void)n;}
int main(int argc,char**argv){assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom);fclose(f);
 unsigned checks=0;for(unsigned kind=0;kind<3;kind++)for(unsigned timer=32;timer<=128;timer+=32)for(unsigned x=0;x<4;x++)for(unsigned y=0;y<4;y++){
 reset();record(0,0,528,kind,timer);unsigned px[]={4096,4097,4351,4352},py[]={4096,4097,4351,4352};peers[0]=(ZtMpActorPeer){1,1,16,0,px[x],py[y]};put(a,0xdec,px[x]);put(a,0xdee,py[y]);memcpy(b,a,sizeof a);
 ZTCpu c={0};c.ram=b;c.rom=rom;c.rom_len=sizeof rom;c.a[6]=0xff8000;c.a[7]=0xffeffc;c.irq_at=INT64_MAX;c.step_limit=200000;c.io_read=rd;c.io_write=wr;module_dispatch(&c,0xb35c,0);assert(!c.fault&&c.a[7]==0xfff000);
 assert(zt_mp_world_doors_rom(a,&life,peers,&result,rom,sizeof rom));if(readlong(a,0xec2)!=readlong(b,0xec2))fprintf(stderr,"mismatch kind=%u timer=%u x=%u y=%u queue=%x expected=%x\n",kind,timer,px[x],py[y],readlong(a,0xec2),readlong(b,0xec2));assert(readlong(a,0xec2)==readlong(b,0xec2));assert(!memcmp(a+0xec6,b+0xec6,readlong(a,0xec2)-0xff0ec6));assert(a[addr(0,528)&65535u]==b[addr(0,528)&65535u]&&get(a,0xeb8)==get(b,0xeb8));checks++;
 }
 printf("PASS %u original B35C timer/boundary comparisons\n",checks);
 reset();for(unsigned i=0;i<16;i++)record(i,i%2,528+i,0,32);peers[35]=(ZtMpActorPeer){1,1,16,1,17*256+128,16*256+128};assert(zt_mp_world_doors_rom(a,&life,peers,&result,rom,sizeof rom));assert(result.door_close_count==15&&readlong(a,0xec2)==0xff0ed4&&get(a,0xeca)==64);assert(a[addr(1,529)&65535u]==0x22&&a[addr(0,528)&65535u]==0x45);
 peers[35].floor=0;for(unsigned i=0;i<2;i++)assert(zt_mp_world_doors_rom(a,&life,peers,&result,rom,sizeof rom));assert(readlong(a,0xec2)==0xff0ec6&&a[addr(1,529)&65535u]==0x45);
 reset();record(0,2,528,0,32);life.snapshot.count=1;life.snapshot.order[0]=0;life.snapshot.record[0][50]=2;put(life.snapshot.record[0],4,16);put(life.snapshot.record[0],32,4224);put(life.snapshot.record[0],34,4224);assert(zt_mp_world_doors_rom(a,&life,peers,&result,rom,sizeof rom)&&get(a,0xeca)==64);life.snapshot.record[0][50]=3;assert(zt_mp_world_doors_rom(a,&life,peers,&result,rom,sizeof rom)&&get(a,0xeca)==32);assert(zt_mp_world_doors_rom(a,&life,peers,&result,rom,sizeof rom)&&readlong(a,0xec2)==0xff0ec6);
 puts("PASS full 16-record queue, slot 35 occupancy, cross-floor release, NPC occupancy");return 0;}
