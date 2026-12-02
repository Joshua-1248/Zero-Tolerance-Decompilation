/* Independent native context prerequisite, not a shared multiplayer backend. */
#include "native_game_r158.h"
#include "retail_rom_check.h"
#include "../src/multiplayer/zt_multiplayer.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static uint8_t rom[2097152];
static void step(ZTR158Game*g,unsigned pad){assert(zt_r158_game_vblank(g,(uint8_t)pad,0)==ZT_R158_AT_VBLANK&&!g->cpu.fault);}
static ZTR158Game*boot(unsigned slot){ZTR158Game*g=calloc(1,sizeof *g);assert(g);assert(!zt_r164_game_init_boot(g,rom,sizeof rom));g->skip_intro_parts=1;assert(zt_r158_game_start(g)==ZT_R158_AT_VBLANK);for(unsigned i=0;i<1800&&zt_r165_game_intro_stage(g)!=5;i++)step(g,0);assert(zt_r165_game_intro_stage(g)==5);unsigned selected=0;for(unsigned i=0;i<2600&&!zt_r164_in_gameplay(g);i++){unsigned sp=g->cpu.a[7]&65535u;for(unsigned j=sp;j<65532u&&j<sp+160u;j+=2)if(RD32(&g->cpu,0xff0000u+j)==0xe10){g->ram[0x28fc]=(uint8_t)slot;selected=1;break;}step(g,i%68<8?128:0);}assert(selected&&zt_r164_in_gameplay(g)&&g->ram[0x28fc]==slot&&!g->cheats.no_clip);return g;}
static uint64_t digest(ZTR158Game*g){uint64_t h=UINT64_C(14695981039346656037);const void*p[]={g->ram,g->vdp.vram,g->vdp.cram,g->cpu.d,g->cpu.a,&g->cpu.cycles,&g->cpu.steps,&g->irq_pc,&g->vblanks};size_t n[]={sizeof g->ram,sizeof g->vdp.vram,sizeof g->vdp.cram,sizeof g->cpu.d,sizeof g->cpu.a,sizeof g->cpu.cycles,sizeof g->cpu.steps,sizeof g->irq_pc,sizeof g->vblanks};for(unsigned i=0;i<9;i++)for(size_t j=0;j<n[i];j++){h^=((const uint8_t*)p[i])[j];h*=UINT64_C(1099511628211);}return h;}
static unsigned input(unsigned i,unsigned t){static const unsigned pad[]={0,1,4,17,8,16,2,32,0};return pad[(i+t/15)%9];}
static void stop(ZTR158Game*g){zt_r158_game_stop(g);free(g);}
typedef struct { uint32_t frames[4][320*224]; } SpyFrames;
static int native_spy_render(void *user,void *world,unsigned actor,void *context,unsigned viewer,ZtMpFrame *out){
 (void)actor;ZTR158Game*g=world;SpyFrames *f=user;
 if(g!=context||viewer>=4||g->state!=ZT_R158_AT_VBLANK)return 0;
 if(zt_native_menu_vdp_frame(&g->vdp,f->frames[viewer],320,320,224))return 0;
 *out=(ZtMpFrame){f->frames[viewer],320,224,320};return 1;
}
static void check_spy(ZTR158Game **g,const unsigned *slots,uint32_t **pixels,uint32_t *out,const uint64_t *expected){
 ZtMpSession s={0};zt_mp_defaults(&s.setup);s.setup.enabled=1;s.setup.humans=4;s.running=1;s.ops.render=native_spy_render;
 SpyFrames *f=calloc(1,sizeof *f);assert(f);s.user=f;
 for(unsigned i=0;i<4;i++){s.actors[i]=g[i];s.worlds[slots[i]].context=g[i];s.worlds[slots[i]].members=UINT64_C(1)<<i;s.level[i]=slots[i];s.spy[i]=i;}
 /* Four independent world instances are already booted. Only the actual
  * coordinator render/spy input path is exercised: no mock actor sharing. */
 ZtMpSpyLatch latch[4]={{0}};
 for(unsigned i=0;i<4;i++)assert(zt_mp_spy_input(&s,i,&latch[i],1,0,0,1));
 assert(zt_mp_render(&s,out,640,448,640));
 for(unsigned i=0;i<4;i++)for(unsigned y=0;y<224;y++)assert(!memcmp(out+(size_t)(y+(i/2)*224)*640+(i%2)*320,pixels[(i+1)%4]+y*320,320*sizeof(uint32_t)));
 for(unsigned i=0;i<4;i++)assert(zt_mp_spy(&s,i,3));
 assert(zt_mp_render(&s,out,640,448,640));
 for(unsigned i=0;i<4;i++){for(unsigned y=0;y<224;y++)assert(!memcmp(out+(size_t)(y+(i/2)*224)*640+(i%2)*320,pixels[3]+y*320,320*sizeof(uint32_t)));assert(digest(g[i])==expected[i]&&s.level[i]==slots[i]);}
 free(f);puts("PASS cross-level Spycam from real parked VDP frames, four independent viewer buffers, same subject in four panes, no game-state changes");
}
int main(int argc,char**argv){assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom&&fgetc(f)==EOF);fclose(f);assert(zt_test_is_exact_retail_rom(rom,sizeof rom));unsigned slots[]={0,0x15,0x20,0x22};uint64_t expected[4];ZTR158Game*g[4];for(unsigned i=0;i<4;i++){ZTR158Game*r=boot(slots[i]);for(unsigned t=0;t<120;t++)step(r,input(i,t));expected[i]=digest(r);stop(r);}for(unsigned i=0;i<4;i++)g[i]=boot(slots[i]);for(unsigned t=0;t<120;t++)for(unsigned i=0;i<4;i++)step(g[i],input(i,t));uint32_t*pixels[4],*out=calloc(640u*448u,sizeof *out);ZtMpFrame frames[4];assert(out);for(unsigned i=0;i<4;i++){assert(g[i]->ram[0x28fc]==slots[i]&&digest(g[i])==expected[i]);pixels[i]=calloc(320u*224u,sizeof *pixels[i]);assert(pixels[i]);assert(!zt_native_menu_vdp_frame(&g[i]->vdp,pixels[i],320,320,224));frames[i]=(ZtMpFrame){pixels[i],320,224,320};printf("PASS native slot %02x isolated digest %016llx\n",slots[i],(unsigned long long)expected[i]);}assert(zt_mp_compose(4,frames,out,640,448,640));for(unsigned i=0;i<4;i++)for(unsigned y=0;y<224;y++)assert(!memcmp(out+(size_t)(y+(i/2)*224)*640+(i%2)*320,pixels[i]+y*320,320*sizeof(uint32_t)));check_spy(g,slots,pixels,out,expected);for(unsigned i=0;i<4;i++){free(pixels[i]);stop(g[i]);}free(out);puts("PASS four independent native worlds interleaved vs serial, complete native frame compositor; not shared-world multiplayer");return 0;}
