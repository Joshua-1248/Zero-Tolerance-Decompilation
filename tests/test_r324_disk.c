#define _POSIX_C_SOURCE 200809L
#define main r319_off_main
#include "test_r311_off_parity.c"
#undef main
#include "native_quicksave_r320.h"
#include <unistd.h>
#include <stdlib.h>
#include "zt_inventory_hooks_r308.h"
extern const struct zt_r305_hooks *zt_r311_current(ZTCpu*);
static ZTR320Snapshot *save;
static char path[256],badpath[256];
static unsigned restart_phase, floor_request, fill_request;
extern void zt_r305_test_pickup(ZTCpu*);
static unsigned phase, heads, rejected, changed;
static uint64_t start_digest;
static uint64_t expected[8];
static uint64_t digest(ZTR158Game *p){
 hash=UINT64_C(14695981039346656037);
 add(p->ram,sizeof p->ram);ZTNativeMenuVDP v=p->vdp;v.dma_68k_reader=NULL;v.dma_68k_reader_user=NULL;add(&v,sizeof v);add(p->vdp.vram,sizeof p->vdp.vram);add(p->vdp.cram,sizeof p->vdp.cram);add(p->vdp.vsram,sizeof p->vdp.vsram);add(p->vdp.reg,sizeof p->vdp.reg);add(p->cpu.d,sizeof p->cpu.d);add(p->cpu.a,sizeof p->cpu.a);add(&p->cpu.cycles,sizeof p->cpu.cycles);add(&p->cpu.steps,sizeof p->cpu.steps);add(&p->cpu.x,sizeof p->cpu.x);add(&p->cpu.n,sizeof p->cpu.n);add(&p->cpu.z,sizeof p->cpu.z);add(&p->cpu.v,sizeof p->cpu.v);add(&p->cpu.cf,sizeof p->cpu.cf);add(&p->cpu.irq_at,sizeof p->cpu.irq_at);add(&p->cpu.raster_at,sizeof p->cpu.raster_at);add(&p->vblanks,sizeof p->vblanks);add(&p->ticks,sizeof p->ticks);add(p->z80_ram,sizeof p->z80_ram);add(&p->z80.pc,sizeof p->z80.pc);add(&p->z80.t,sizeof p->z80.t);add(&p->audio.ym,sizeof p->audio.ym);add(&p->audio.psg,sizeof p->audio.psg);add(&p->audio.rendered_mclk,sizeof p->audio.rendered_mclk);add(&p->audio.rs_pos,sizeof p->audio.rs_pos);add(&p->audio.ev_n,sizeof p->audio.ev_n);for(size_t i=0;i<p->audio.ev_n;i++){add(&p->audio.ev[i].t,8);add(&p->audio.ev[i].kind,1);add(&p->audio.ev[i].port,1);add(&p->audio.ev[i].value,1);}
 const struct zt_r305_hooks*b=zt_r311_current(&p->cpu);if(b){for(unsigned i=0;i<15;i++){add(&b->bank.bank.items[i].kind,2);add(&b->bank.bank.items[i].amount,2);add(&b->bank.bank.items[i].status,1);}add(&b->bank.bank.cursor,sizeof b->bank.bank.cursor);add(&b->bank.active_mask,1);}return hash;
}
static void observe(ZTR158Game*p){
 if(fill_request==1){ZTCpu*c=&p->cpu;const struct zt_r305_hooks*h=zt_r311_current(c);assert(h&&!h->retired&&!h->suspended);
  for(unsigned k=1;k<=14;k++){uint32_t d[8],a[8];memcpy(d,c->d,sizeof d);memcpy(a,c->a,sizeof a);unsigned x=c->x,n=c->n,z=c->z,v=c->v,cf=c->cf;uint32_t pc=c->last_pc;unsigned in=RD16(c,0xff1034);WR16(c,0xff1034,0);c->d[0]=k;PUSH32(c,pc);zt_r305_test_pickup(c);assert(!c->fault&&c->a[7]==a[7]);WR16(c,0xff1034,in);memcpy(c->d,d,sizeof d);memcpy(c->a,a,sizeof a);c->x=x;c->n=n;c->z=z;c->v=v;c->cf=cf;c->last_pc=pc;}
  unsigned mask=0;for(unsigned i=0;i<15;i++)mask|=1u<<h->bank.bank.items[i].kind;assert(mask==0x7fff);fill_request=2;return;}

 if(floor_request==1){ZTCpu*c=&p->cpu;unsigned map=RD32(c,0xff1024)&65535u,found=1024;
  for(unsigned i=0;i<1024;i++)if(c->ram[0x7bc6+c->ram[map+i]]==86){found=i;break;}
  assert(found<1024);WR16(c,0xff0dec,(found%32)*256+128);WR16(c,0xff0dee,(found/32)*256+128);WR16(c,0xff116e,64);WR16(c,0xff1170,(uint16_t)-1);floor_request=2;return;}
 if(floor_request==2){if(RD16(&p->cpu,0xff1028)==1)floor_request=3;return;}

 if(restart_phase==1){assert(!zt_r324_load(p,path));assert(digest(p)==start_digest);assert(RD16(&p->cpu,0xff1028)==1&&RD16(&p->cpu,0xff1030)==0);restart_phase=2;return;}

 if(phase==0){save=zt_r320_capture(p);if(save){phase=1;heads=0;start_digest=digest(p);assert(!zt_r324_save(p,path));}else rejected++;return;}
 if(phase==1){expected[heads++]=digest(p);if(expected[heads-1]!=start_digest)changed++;if(heads==8){phase=2;heads=0;}return;}
 if(phase==2){unsigned opt=p->r319_mute_player_pain;p->r319_mute_player_pain=!opt;uint64_t before=digest(p);assert(zt_r320_restore(p,save)==-1);assert(before==digest(p));p->r319_mute_player_pain=opt;FILE*f=fopen(path,"rb"),*bad=fopen(badpath,"wb");assert(f&&bad);int ch;size_t n=0;while((ch=fgetc(f))!=EOF){if(n++==400)ch^=1;assert(fputc(ch,bad)!=EOF);}assert(!fclose(f)&&!fclose(bad));assert(zt_r324_load(p,badpath)==-1);assert(digest(p)==before);assert(!zt_r324_load(p,path));assert(digest(p)==start_digest);phase=3;return;}
 if(phase==3){uint64_t h=digest(p);if(h!=expected[heads])fprintf(stderr,"replay mismatch head=%u expected=%016llx got=%016llx\n",heads,(unsigned long long)expected[heads],(unsigned long long)h);assert(h==expected[heads]);if(++heads==8)phase=4;}
}
static void boot_exp(unsigned ch){
 assert(!zt_r164_game_init_boot(&g,rom,sizeof rom));g.skip_intro_parts=1;g.r311_inventory_requested=1;assert(zt_r158_game_start(&g)==ZT_R158_AT_VBLANK);for(int i=0;i<1800&&zt_r165_game_intro_stage(&g)!=5;i++)step(0);assert(zt_r165_game_intro_stage(&g)==5);for(int i=0;i<2600&&!roster();i++)step(i%68<8?128:0);assert(roster());for(int i=0;i<30;i++)step(0);for(unsigned j=0;j<ch;j++){for(int i=0;i<8;i++)step(1);for(int i=0;i<45;i++)step(0);}assert(RD16(&g.cpu,0xff1030)==ch);for(int i=0;i<2600&&!zt_r164_in_gameplay(&g);i++)step(i%68<8?128:0);assert(zt_r164_in_gameplay(&g));for(int i=0;i<90;i++)step(0);
}
int main(int argc,char**argv){assert(argc==2);snprintf(path,sizeof path,"/tmp/zt-r324-%ld.dat",(long)getpid());snprintf(badpath,sizeof badpath,"/tmp/zt-r324-%ld.bad",(long)getpid());FILE*f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom&&fgetc(f)==EOF);fclose(f);assert(zt_test_is_exact_retail_rom(rom,sizeof rom));
 for(unsigned mode=0;mode<4;mode++){
  if(!(mode&1))boot(0);else boot_exp(0);
  if(mode>=2){assert(!zt_r208_game_options(&g,1,1));zt_r161_frame_set(&g.stability,1);for(int i=0;i<90;i++)step(0);}
  assert(!zt_r320_capture(&g)); /* host/IRQ boundary must not capture */
  if(mode<2){floor_request=1;g.tick_hook=observe;for(unsigned i=0;i<600&&floor_request!=3;i++)step(0);assert(floor_request==3);g.tick_hook=NULL;floor_request=0;for(int i=0;i<90;i++)step(0);assert(RD16(&g.cpu,0xff1028)==1);}
  if(mode&1){fill_request=1;g.tick_hook=observe;for(unsigned i=0;i<600&&fill_request!=2;i++)step(0);assert(fill_request==2);g.tick_hook=NULL;fill_request=0;puts("PASS injected original pickup routines for all 14 kinds");}
  phase=heads=rejected=changed=0;g.tick_hook=observe;for(unsigned i=0;i<3000&&phase!=4;i++)step(17);fprintf(stderr,"mode %u phase %u rejected %u\n",mode,phase,rejected);assert(phase==4&&changed==8);g.tick_hook=NULL;zt_r320_free(save);save=NULL;zt_r158_game_stop(&g);printf("PASS mode=%u disk 8 exact replay heads (movement/fire input; corrupt and mismatch rejected)\n",mode);fflush(stdout);
  if(mode<2){if(mode&1)boot_exp(1);else boot(1);restart_phase=1;g.tick_hook=observe;for(unsigned i=0;i<3000&&restart_phase==1;i++)step(0);assert(restart_phase==2);g.tick_hook=NULL;for(int i=0;i<90;i++)step(0);assert(RD16(&g.cpu,0xff1028)==1&&RD16(&g.cpu,0xff1030)==0);zt_r158_game_stop(&g);restart_phase=0;puts("PASS disk reload after fresh game instance (different floor and character)");}
  unlink(path);unlink(badpath);
 }
}
