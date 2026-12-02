#include "../src/bzt/bzt_audio.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct {uint64_t writes,hash,reads;} Trace;
static void write_ym(void*user,int64_t t,unsigned port,uint8_t value){Trace*s=user;s->hash=(s->hash*1099511628211ull)^(uint64_t)t^((uint64_t)port<<8)^value;s->writes++;}
static void write_psg(void*user,int64_t t,uint8_t value){write_ym(user,t,4,value);}
static uint8_t read_ym(void*user,int64_t t,unsigned port){Trace*s=user;(void)t;(void)port;s->reads++;return 0;}
static uint8_t read_bus(void*user,uint32_t addr){Trace*s=user;(void)addr;s->reads++;return 0;}
static uint8_t*load(const char*path,size_t size){FILE*f=fopen(path,"rb");uint8_t*r=malloc(size);assert(f&&r&&fread(r,1,size,f)==size);fclose(f);return r;}
int main(int argc,char**argv){assert(argc==4);uint8_t*ret=load(argv[1],2097152);
 for(unsigned r=1;r<=2;r++){const BZTProfile*p=bzt_identify_file(argv[r+1]);assert(p&&p->revision==(BZTRevision)r);uint8_t*rom=load(argv[r+1],p->size);
 for(int prog=1;prog<=2;prog++){size_t off=prog==1?0x2c4:0x58f78,n=prog==1?0x26:0x188c;uint8_t a[8192]={0},b[8192]={0};Trace ta={0},tb={0};ZTZ80 x={0},y={0};x.ram=a;y.ram=b;x.bus=(ZTZ80Bus){.user=&ta,.ym_write=write_ym,.ym_read=read_ym,.psg_write=write_psg,.bus_read=read_bus};y.bus=x.bus;y.bus.user=&tb;memcpy(a,ret+off,n);x.program=prog;assert(!bzt_z80_load(p,rom,p->size,&y,prog));assert(!memcmp(a,b,8192));
 for(int k=1;k<=200;k++){x.until=y.until=k*100;if(prog==1)zt_z80_run_stub(&x);else zt_z80_run_driver(&x);assert(!bzt_z80_run(&y));assert(!x.fault&&!y.fault);assert(!memcmp(a,b,8192));assert(!memcmp(&ta,&tb,sizeof ta));ZTZ80 xx=x,yy=y;xx.ram=yy.ram=NULL;xx.bus.user=yy.bus.user=NULL;assert(!memcmp(&xx,&yy,sizeof xx));}
 size_t where=prog==1?0x2c4:r==1?0x2a470:0x5eb68;rom[where]^=1;assert(bzt_z80_load(p,rom,p->size,&y,prog)==-1);rom[where]^=1;
 printf("PASS profile %u program %d: 200 exact native time slices, %llu sound writes, %llu reads\n",r,prog,(unsigned long long)ta.writes,(unsigned long long)ta.reads);
 }free(rom);}free(ret);return 0;}
