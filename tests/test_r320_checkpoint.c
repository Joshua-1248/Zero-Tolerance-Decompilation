#define main r319_off_main
#include "test_r311_off_parity.c"
#undef main
#include "native_quicksave_r320.h"
#include "zt_inventory_hooks_r308.h"
extern const struct zt_r305_hooks *zt_r311_current(ZTCpu*);
static ZTR320Snapshot *save;
static unsigned phase, heads, rejected, changed;
static uint64_t start_digest;
static uint64_t expected[8];
static uint64_t digest(ZTR158Game *p){
 hash=UINT64_C(14695981039346656037);
 add(p->ram,sizeof p->ram);ZTNativeMenuVDP v=p->vdp;v.dma_68k_reader=NULL;v.dma_68k_reader_user=NULL;add(&v,sizeof v);add(p->vdp.vram,sizeof p->vdp.vram);add(p->vdp.cram,sizeof p->vdp.cram);add(p->vdp.vsram,sizeof p->vdp.vsram);add(p->vdp.reg,sizeof p->vdp.reg);add(p->cpu.d,sizeof p->cpu.d);add(p->cpu.a,sizeof p->cpu.a);add(&p->cpu.cycles,sizeof p->cpu.cycles);add(&p->cpu.steps,sizeof p->cpu.steps);add(&p->cpu.x,sizeof p->cpu.x);add(&p->cpu.n,sizeof p->cpu.n);add(&p->cpu.z,sizeof p->cpu.z);add(&p->cpu.v,sizeof p->cpu.v);add(&p->cpu.cf,sizeof p->cpu.cf);add(&p->cpu.irq_at,sizeof p->cpu.irq_at);add(&p->cpu.raster_at,sizeof p->cpu.raster_at);add(&p->vblanks,sizeof p->vblanks);add(&p->ticks,sizeof p->ticks);add(p->z80_ram,sizeof p->z80_ram);add(&p->z80.pc,sizeof p->z80.pc);add(&p->z80.t,sizeof p->z80.t);add(&p->audio.ym,sizeof p->audio.ym);add(&p->audio.psg,sizeof p->audio.psg);add(&p->audio.rendered_mclk,sizeof p->audio.rendered_mclk);add(&p->audio.rs_pos,sizeof p->audio.rs_pos);add(&p->audio.ev_n,sizeof p->audio.ev_n);for(size_t i=0;i<p->audio.ev_n;i++){add(&p->audio.ev[i].t,8);add(&p->audio.ev[i].kind,1);add(&p->audio.ev[i].port,1);add(&p->audio.ev[i].value,1);}
 const struct zt_r305_hooks*b=zt_r311_current(&p->cpu);if(b){for(unsigned i=0;i<15;i++){add(&b->bank.bank.items[i].kind,2);add(&b->bank.bank.items[i].amount,2);add(&b->bank.bank.items[i].status,1);}add(&b->bank.bank.cursor,sizeof b->bank.bank.cursor);add(&b->bank.active_mask,1);}return hash;
}
static void observe(ZTR158Game*p){
 if(phase==0){save=zt_r320_capture(p);if(save){phase=1;heads=0;start_digest=digest(p);}else rejected++;return;}
 if(phase==1){expected[heads++]=digest(p);if(expected[heads-1]!=start_digest)changed++;if(heads==8){phase=2;heads=0;}return;}
 if(phase==2){unsigned opt=p->r319_mute_player_pain;p->r319_mute_player_pain=!opt;uint64_t before=digest(p);assert(zt_r320_restore(p,save)==-1);assert(before==digest(p));p->r319_mute_player_pain=opt;assert(!zt_r320_restore(p,save));assert(digest(p)==start_digest);phase=3;return;}
 if(phase==3){uint64_t h=digest(p);if(h!=expected[heads])fprintf(stderr,"replay mismatch head=%u expected=%016llx got=%016llx\n",heads,(unsigned long long)expected[heads],(unsigned long long)h);assert(h==expected[heads]);if(++heads==8)phase=4;}
}
int main(int argc,char**argv){assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom&&fgetc(f)==EOF);fclose(f);assert(zt_test_is_exact_retail_rom(rom,sizeof rom));
 for(unsigned mode=0;mode<2;mode++){
  if(!mode)boot(0);else { /* repeat exact boot sequence with expansion enabled before startup */
   assert(!zt_r164_game_init_boot(&g,rom,sizeof rom));g.skip_intro_parts=1;g.r311_inventory_requested=1;assert(zt_r158_game_start(&g)==ZT_R158_AT_VBLANK);for(int i=0;i<1800&&zt_r165_game_intro_stage(&g)!=5;i++)step(0);assert(zt_r165_game_intro_stage(&g)==5);for(int i=0;i<2600&&!roster();i++)step(i%68<8?128:0);assert(roster());for(int i=0;i<30;i++)step(0);for(int i=0;i<2600&&!zt_r164_in_gameplay(&g);i++)step(i%68<8?128:0);assert(zt_r164_in_gameplay(&g));for(int i=0;i<90;i++)step(0);
  }
  assert(!zt_r320_capture(&g)); /* host/IRQ boundary must not capture */
  phase=heads=rejected=changed=0;g.tick_hook=observe;for(unsigned i=0;i<3000&&phase!=4;i++)step(17);fprintf(stderr,"mode %u phase %u rejected %u\n",mode,phase,rejected);assert(phase==4&&changed==8);g.tick_hook=NULL;zt_r320_free(save);save=NULL;zt_r158_game_stop(&g);printf("PASS mode=%u 8 exact replay heads (movement/fire input; mismatch rejected)\n",mode);
 }
}
