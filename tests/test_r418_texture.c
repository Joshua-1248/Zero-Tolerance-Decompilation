#include "../src/multiplayer/zt_mp_mode.c"
#include "../src/native_texture_clock_r209.h"
#include <assert.h>
extern void module_dispatch(ZTCpu *,uint32_t);
static uint8_t a[65536],b[65536],cbuf[65536];
static void original(uint8_t *r,const uint8_t *rom){ZTCpu c={0};c.ram=r;c.rom=rom;c.rom_len=2097152;c.a[6]=0xff8000;c.a[7]=0xffeffc;c.irq_at=INT64_MAX;c.step_limit=100000;module_dispatch(&c,0x23c2);assert(!c.fault&&c.a[7]==0xfff000);}
int main(int argc,char **argv){assert(argc==2);uint8_t *rom=malloc(2097152);FILE*f=fopen(argv[1],"rb");assert(rom&&f&&fread(rom,1,2097152,f)==2097152);fclose(f);
 put(a,0xbcd6,14);a[0xbcd8]=a[0xbcd9]=1;put(a,0xbcda,6);put(a,0xbcdc,0x17fe);put(a,0xbcde,0x1234);put(a,0xbce0,0xffff);put(a,0xbce2,6);memcpy(b,a,sizeof a);memcpy(cbuf,a,sizeof a);original(b,rom);assert(zt_mp_world_phase_scratch(a)&&!memcmp(a,b,sizeof a));assert(!zt_r209_texture_apply(cbuf)&&word(cbuf,0x7bc4)==0x1234);assert(!memcmp(cbuf+0x63c6,b+0x63c6,0x1800));
 memset(a,0,sizeof a);put(a,0xbcd6,7);assert(zt_r209_texture_apply(a)<0);memset(a,0,sizeof a);put(a,0xbcd6,0x1000);assert(zt_r209_texture_apply(a)<0);
 unsigned checks=0;for(unsigned env=0;env<3;env++){
 ZtMpSetup s;zt_mp_defaults(&s);s.enabled=1;s.humans=2;s.bots=0;s.level=env*16;s.character[0]=s.character[1]=0;
 ZtMpMode*m=zt_mp_mode_start(rom,2097152,&s,0,0,100,1);assert(m);ZtMpCombatWorld*w=m->session.worlds[s.level].context;
 memcpy(a,w->ram,sizeof a);memcpy(b,a,sizeof a);unsigned changes=0;
 for(unsigned t=0;t<128;t++){memcpy(cbuf,a,sizeof a);original(b,rom);assert(zt_mp_world_phase_scratch(a));assert(!memcmp(a,b,sizeof a));assert(!zt_r209_texture_apply(cbuf));assert(!memcmp(a+0x63c6,cbuf+0x63c6,0x1800));assert(!memcmp(a+0xbcd6,cbuf+0xbcd6,0x1000));checks++;}
 ZtMpCommand cmd[36]={0};for(unsigned t=0;t<24;t++){memcpy(b,w->ram,sizeof b);original(b,rom);changes+=memcmp(b+0x63c6,w->ram+0x63c6,0x1800)!=0;assert(zt_mp_mode_tick(m,cmd)==1);assert(word(w->ram,0xeb6)==word(b,0xeb6));assert(!memcmp(b+0x63c6,w->ram+0x63c6,0x1800));assert(!memcmp(b+0xbcd6,w->ram+0xbcd6,0x1000));if(t%8==0){const uint32_t*p;unsigned x,y;memcpy(a,w->ram,sizeof a);assert(zt_mp_mode_frame(m,&p,&x,&y));assert(zt_mp_mode_frame(m,&p,&x,&y));assert(!memcmp(a,w->ram,sizeof a));}}
 printf("PASS env=%u 128 original comparisons, 24 committed ticks, %u texture changes, rendering read-only\n",env,changes);zt_mp_mode_stop(m);
 }printf("PASS %u retail native comparisons; full table boundary and invalid descriptor guards\n",checks);free(rom);return 0;}
