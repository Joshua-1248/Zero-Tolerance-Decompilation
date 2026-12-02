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
static char path[256];
static unsigned fill_request;
static struct zt_native_bank initial_bank;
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
 if(phase==2)return;
 if(fill_request==1){ZTCpu*c=&p->cpu;const struct zt_r305_hooks*h=zt_r311_current(c);assert(h&&!h->retired&&!h->suspended);initial_bank=h->fresh;
  for(unsigned k=1;k<=14;k++){uint32_t d[8],a[8];memcpy(d,c->d,sizeof d);memcpy(a,c->a,sizeof a);unsigned x=c->x,n=c->n,z=c->z,v=c->v,cf=c->cf;uint32_t pc=c->last_pc;unsigned in=RD16(c,0xff1034);WR16(c,0xff1034,0);c->d[0]=k;PUSH32(c,pc);zt_r305_test_pickup(c);assert(!c->fault&&c->a[7]==a[7]);WR16(c,0xff1034,in);memcpy(c->d,d,sizeof d);memcpy(c->a,a,sizeof a);c->x=x;c->n=n;c->z=z;c->v=v;c->cf=cf;c->last_pc=pc;}
  unsigned mask=0;for(unsigned i=0;i<15;i++)mask|=1u<<h->bank.bank.items[i].kind;assert(mask==0x7fff);fill_request=2;return;}

 if(phase==0){save=zt_r320_capture(p);if(save){phase=1;heads=0;start_digest=digest(p);assert(!zt_r324_save(p,path));}else rejected++;return;}
 if(phase==1){expected[heads++]=digest(p);if(expected[heads-1]!=start_digest)changed++;if(heads==8){phase=2;heads=0;}return;}

}
static void boot_exp(unsigned ch){
 assert(!zt_r164_game_init_boot(&g,rom,sizeof rom));g.skip_intro_parts=1;g.r311_inventory_requested=1;assert(zt_r158_game_start(&g)==ZT_R158_AT_VBLANK);for(int i=0;i<1800&&zt_r165_game_intro_stage(&g)!=5;i++)step(0);assert(zt_r165_game_intro_stage(&g)==5);for(int i=0;i<2600&&!roster();i++)step(i%68<8?128:0);assert(roster());for(int i=0;i<30;i++)step(0);for(unsigned j=0;j<ch;j++){for(int i=0;i<8;i++)step(1);for(int i=0;i<45;i++)step(0);}assert(RD16(&g.cpu,0xff1030)==ch);for(int i=0;i<2600&&!zt_r164_in_gameplay(&g);i++)step(i%68<8?128:0);assert(zt_r164_in_gameplay(&g));for(int i=0;i<90;i++)step(0);
}
/* Snapshot from original gameplay, then load into a different, freshly
 * constructed thread from the original startup and roster contexts. */
static unsigned resume_heads;
static void resumed(ZTR158Game*p){
 if(resume_heads<8){uint64_t h=digest(p);if(h!=expected[resume_heads])fprintf(stderr,"fresh replay mismatch head %u expected %016llx got %016llx\n",resume_heads,(unsigned long long)expected[resume_heads],(unsigned long long)h);assert(h==expected[resume_heads]);resume_heads++;}
}

static ZTR158Game *loaded;
static unsigned op,finished,expanded=1;
static struct zt_native_bank floor_bank;
static void check_transfer(const struct zt_r305_hooks*h){
 assert(h->restored.bank.cursor.selected==h->saved.bank.cursor.selected);
 assert(h->restored.bank.cursor.first==h->saved.bank.cursor.first);
 for(unsigned i=0;i<15;i++){
  assert(h->restored.bank.items[i].kind==h->saved.bank.items[i].kind);
  assert(h->restored.bank.items[i].amount==h->saved.bank.items[i].amount);
 }
 assert(h->restored.active_mask==31);
}
static void life(ZTR158Game*p){
 ZTCpu*c=&p->cpu;const struct zt_r305_hooks*h=zt_r311_current(c);
 if(op==1){if(expanded){assert(h&&!h->retired&&!h->suspended);floor_bank=h->bank;}else assert(!h);
 unsigned map=RD32(c,0xff1024)&65535u,found=1024;
 for(unsigned i=0;i<1024;i++)if(c->ram[0x7bc6+c->ram[map+i]]==86){found=i;break;}
 assert(found<1024);WR16(c,0xff0dec,(found%32)*256+128);WR16(c,0xff0dee,(found/32)*256+128);WR16(c,0xff116e,64);WR16(c,0xff1170,(uint16_t)-1);op=2;
 }else if(op==2&&RD16(c,0xff1028)==1){if(expanded){assert(h&&!h->retired&&!h->suspended);for(unsigned i=0;i<15;i++){assert(h->bank.bank.items[i].kind==floor_bank.bank.items[i].kind);assert(h->bank.bank.items[i].amount==floor_bank.bank.items[i].amount);}assert(h->bank.bank.cursor.selected==floor_bank.bank.cursor.selected);assert(h->bank.active_mask==floor_bank.active_mask);}else assert(!h);op=0;finished=1;
 }else if(op==3||op==5){if(op==5){for(unsigned i=0;i<5;i++)if(i!=RD16(c,0xff1030))WR8(c,0xff28ec+i,0);}WR16(c,0xff0de4,0);op=0;finished=1;
 }else if(op==4){if(expanded){assert(h&&!h->retired&&!h->suspended&&h->deaths==1&&h->restores==1);assert(RD16(c,0xff1030)==1);check_transfer(h);unsigned mask=0;for(unsigned i=0;i<15;i++)mask|=1u<<h->bank.bank.items[i].kind;assert(mask==0x7fff&&h->bank.active_mask==31);}else assert(!h&&RD16(c,0xff1030)==1);op=0;finished=1;
 }else if(op==6&&p->r315_real_campaign){if(expanded){assert(h&&!h->retired&&!h->suspended&&h->gameovers==1);assert(RD16(c,0xff1030)==0);for(unsigned i=0;i<15;i++){assert(h->fresh.bank.items[i].kind==initial_bank.bank.items[i].kind);assert(h->fresh.bank.items[i].amount==initial_bank.bank.items[i].amount);}}else assert(!h);for(unsigned i=0;i<5;i++)assert(RD8(c,0xff28ec+i));op=0;finished=1;}
 else if(op==7){WR16(c,0xff2722,1);op=8;}
 else if(op==8&&RD16(c,0xff271c)==1){if(expanded){assert(h&&!h->retired&&!h->suspended&&h->restores==2);check_transfer(h);unsigned mask=0;for(unsigned i=0;i<15;i++)mask|=1u<<h->bank.bank.items[i].kind;assert(mask==0x7fff&&h->bank.active_mask==31);}else assert(!h);op=0;finished=1;}
 else if(op==9){if(!zt_r324_save(p,path)){op=0;finished=1;}}
}
static void advance(unsigned b){int st=zt_r158_game_vblank(loaded,(uint8_t)b,0);if(st!=ZT_R158_AT_VBLANK||loaded->cpu.fault)fprintf(stderr,"FAULT %d pc=%x info=%x op=%u\n",st,loaded->cpu.fault_pc,loaded->cpu.fault_info,op);assert(st==ZT_R158_AT_VBLANK&&!loaded->cpu.fault);}
static int roster2(void){if(loaded->irq_pc>=0xc63f4&&loaded->irq_pc<0xc650c)return 1;unsigned sp=loaded->cpu.a[7]&65535;for(unsigned a=sp;a<65532&&a<sp+160;a+=2){unsigned v=RD32(&loaded->cpu,0xff0000u+a);if(v>=0xc63f4&&v<0xc650c)return 1;}return 0;}
static void request(unsigned n,unsigned start){op=n;finished=0;for(unsigned i=0;i<6000&&!finished;i++)advance(start&&i%68<8?128:0);assert(finished);}
static void choose(unsigned ch){for(unsigned i=0;i<30;i++)advance(0);for(unsigned j=0;j<5&&RD16(&loaded->cpu,0xff1030)!=ch;j++){for(unsigned i=0;i<8;i++)advance(1);for(unsigned i=0;i<45;i++)advance(0);}assert(RD16(&loaded->cpu,0xff1030)==ch);}
#ifdef ZT_R331_EMBED
#define main r331_lifecycle_main
#endif
int main(int argc,char**argv){setvbuf(stdout,NULL,_IONBF,0);assert(argc==2);snprintf(path,sizeof path,"/tmp/zt-r331-%ld.dat",(long)getpid());FILE*f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom&&fgetc(f)==EOF);fclose(f);assert(zt_test_is_exact_retail_rom(rom,sizeof rom));

 for(expanded=0;expanded<=1;expanded++){
 phase=0;if(expanded){boot_exp(0);fill_request=1;g.tick_hook=observe;for(unsigned i=0;i<600&&fill_request!=2;i++)step(0);assert(fill_request==2);fill_request=0;}else boot(0);
 phase=heads=rejected=changed=resume_heads=0;g.tick_hook=observe;for(unsigned i=0;i<3000&&phase!=2;i++)step(17);assert(phase==2&&changed==8);g.tick_hook=NULL;zt_r320_free(save);save=NULL;
 loaded=calloc(1,sizeof *loaded);assert(loaded&&!zt_r325_prepare(&g,loaded,path));loaded->tick_hook=resumed;assert(zt_r158_game_start(loaded)==ZT_R158_AT_VBLANK);zt_r158_game_stop(&g);for(unsigned i=0;i<3000&&resume_heads<8;i++)advance(17);assert(resume_heads==8);printf("PASS mode %u: 8 deterministic replay heads\n",expanded);loaded->tick_hook=life;request(1,0);printf("PASS mode %u: floor 0 -> 1\n",expanded);
 request(3,0);for(unsigned i=0;i<6000&&!roster2();i++)advance(0);assert(roster2());choose(1);request(4,1);printf("PASS mode %u: death -> successor\n",expanded);
 request(7,1);printf("PASS mode %u: world 0 -> 1 after Quickload\n",expanded);request(9,0);ZTR158Game*next=calloc(1,sizeof *next);assert(next&&!zt_r325_prepare(loaded,next,path));assert(zt_r158_game_start(next)==ZT_R158_AT_VBLANK);zt_r158_game_stop(loaded);free(loaded);loaded=next;loaded->tick_hook=life;assert(RD16(&loaded->cpu,0xff271c)==1);printf("PASS mode %u: second Quicksave/Quickload after world transition\n",expanded);
 request(5,0);for(unsigned i=0;i<6000&&!roster2();i++)advance(i%68<8?128:0);assert(roster2());choose(0);request(6,1);request(9,0);printf("PASS mode %u: final death -> original menu -> fresh campaign -> Quicksave\n",expanded);loaded->tick_hook=NULL;zt_r158_game_stop(loaded);free(loaded);unlink(path);
 }return 0;}
