#include "native_automap_zoom_r342.h"
#include "native_present_r158.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static uint8_t rom[0xeb5a];
static uint32_t frame[320*224];
static void w(uint8_t *p,unsigned a,unsigned x){p[a]=(uint8_t)(x>>8);p[a+1]=(uint8_t)x;}
static void service(unsigned retail){
 ZTR158Game *g=calloc(1,sizeof *g);assert(g);
 g->cpu.rom=rom;g->cpu.rom_len=sizeof rom;g->head_valid=1;g->smooth_enabled=1;
 g->vdp.reg[1]=0x40;g->vdp.reg[2]=retail?0x38:0x30;g->vdp.reg[4]=retail?6:7;g->vdp.reg[12]=1;g->vdp.reg[16]=1;
 w(g->ram,0x1024,0xff);w(g->ram,0x1026,0x7000);
 for(unsigned y=0;y<32;y++)for(unsigned x=0;x<32;x++)g->ram[0x7000+y*32+x]=(uint8_t)((x+y)%23u);
 for(unsigned i=0;i<256;i++){g->ram[0x7bc6+i]=(uint8_t)i;rom[0xe23e + i]=(uint8_t)i;}
 for(unsigned j=0;j<8;j++)w(rom,0xeb4a+j*2,0xe350+j);
 for(unsigned y=0;y<10;y++)for(unsigned x=0;x<10;x++)w(g->vdp.vram,0xc89a+y*128+x*2,0xe347);
 ZTNativeMenuVDP *scratch=malloc(sizeof *scratch);assert(scratch);
 for(unsigned i=0;i<60;i++){
  g->vblanks=g->head_seen_vblank=i;w(g->ram,0xdec,3600+i*32);w(g->ram,0xdee,4000);
  zt_r209_map_service(g);assert(g->map_valid&&g->map_ticks==i/2+1&&g->map_slot==i/2&&g->marker_count==1);
  assert(g->map_marker[0][1]==0xe350+(i/4)%8);
  if(!(i%2)){uint16_t tiles[100];assert(!zt_r209_map_tiles(g->ram,rom,sizeof rom,tiles));assert(!memcmp(tiles,g->map_tiles,sizeof tiles));}
  for(unsigned j=0;j<8;j++)zt_r209_map_service(g);
  assert(g->map_ticks==i/2+1);
  *scratch=g->vdp;assert(zt_r209_map_apply(g,scratch));assert(r342_word(scratch->vram,0xc89a)==g->map_tiles[0]);assert(r342_word(g->vdp.vram,0xc89a)==0xe347);
 }
 g->ram[0x28fc]=1;zt_r209_map_service(g);assert(g->map_ticks==31&&g->map_level==1);
 g->vdp.reg[1]=0;zt_r209_map_service(g);assert(!g->map_valid);
 g->vdp.reg[1]=0x40;zt_r209_map_service(g);assert(g->map_ticks==32);
 g->smooth_enabled=0;zt_r209_map_service(g);assert(!g->map_valid&&!zt_r209_map_apply(g,scratch));
 free(scratch);free(g);
 printf("PASS %s layout: 30 samples/60 VBlanks, same-slot suppression, floor/layout reset, marker phase, original VDP untouched, smooth-off bypass\n",retail?"retail plane B":"legacy plane A");
}
static void clock_test(unsigned hz){
 for(int zoom=-1;zoom<=1;zoom+=2){ZTR345MapClock c={0};unsigned n=0;
  for(unsigned i=0;i<hz;i++){uint64_t vblank=(uint64_t)i*60/hz;if(zt_r345_zoom_due(&c,vblank,1,zoom)){zt_r345_zoom_commit(&c,vblank,1,zoom,1);n++;}}
  assert(n==30);assert(zt_r345_zoom_due(&c,59,2,zoom));assert(zt_r345_zoom_due(&c,59,1,-zoom));
  zt_r345_zoom_commit(&c,59,1,zoom,0);assert(zt_r345_zoom_due(&c,59,1,zoom));
  zt_r345_zoom_commit(&c,59,1,zoom,1);assert(zt_r345_zoom_due(&c,0,1,zoom));
 }
 printf("PASS %u Hz presentation: both zoom levels 30 samples/sec, invalidation, rewind\n",hz);
}
static void pixel_cache(void){ZTR208MapCache c={0};unsigned a=136*320+104;
 for(unsigned i=0;i<60;i++){frame[a]=i+1;frame[a-1]=i+1;zt_r208_automap_present(&c,frame,320,i,1,1);assert(frame[a]==i/2*2+1&&frame[a-1]==i+1);}
 puts("PASS native pixel cache 30 Hz; outside map pixels unchanged");}
int main(void){service(0);service(1);clock_test(60);clock_test(120);clock_test(144);clock_test(240);pixel_cache();return 0;}
