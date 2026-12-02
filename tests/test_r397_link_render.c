#include "../new/multiplayer/zt_mp_hud.h"
#include "../new/multiplayer/zt_mp_boot.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static uint8_t rom[2097152],a[65536],b[65536],wram[65536],before[65536],scratch[65536];
static uint32_t baseline[320*224],with[320*224],other[320*224];
static void put(uint8_t*r,unsigned a,unsigned v){r[a]=v>>8;r[a+1]=v;}
static unsigned word(const uint8_t*r,unsigned a){return 256u*r[a]+r[a+1];}
int main(int argc,char**argv){
 assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom);fclose(f);
 ZTR158Game*g=calloc(1,sizeof*g);assert(g&&zt_mp_boot_match(g,rom,sizeof rom,0,0));
 memcpy(wram,g->head_ram,65536);memcpy(a,wram,65536);memcpy(b,wram,65536);memcpy(before,wram,65536);
 ZtMpCombatWorld w={.ram=wram};assert(zt_mp_pool_refresh(wram,&w.life));ZtMpCombatMember ma={a,NULL,1},mb={b,NULL,1};const ZtMpCombatMember*roster[36]={&ma,&mb};ZtMpFrame out;
 unsigned grid=0x7cd6+1024*a[0x1029],n=0;
 for(unsigned y=2;y<30&&!n;y++)for(unsigned x=2;x<28&&!n;x++){
  if(wram[0x7bc6+wram[grid+32*y+x]]||wram[0x7bc6+wram[grid+32*y+x+1]]||wram[0x7bc6+wram[grid+32*y+x+2]])continue;
  put(a,0xdec,x*256+128);put(a,0xdee,y*256+128);put(a,0xe04,128);put(b,0xdec,(x+2)*256+128);put(b,0xdee,y*256+128);put(b,0xe04,384);
  put(a,0xe1a,0);put(b,0xe1a,0);put(b,0x116e,0);put(b,0x1170,0);put(b,0xde2,0);put(b,0xdf0,0);put(b,0xdf2,0);put(b,0x105a,0);
  assert(zt_mp_hud_frame(g,&w,&ma,0,baseline,&out));assert(zt_mp_hud_frame_roster(g,&w,&ma,0,0,NULL,roster,3,with,&out));
  unsigned changed=0;for(unsigned i=0;i<320*224;i++)changed+=baseline[i]!=with[i];if(changed){printf("visible peer x=%u y=%u changed=%u\n",x,y,changed);n=changed;}
 }
 assert(n);put(a,0x116e,0);put(a,0x1170,0);put(a,0xde2,0);put(a,0xdf0,0);put(a,0xdf2,0);put(a,0x105a,0);
 assert(zt_mp_hud_frame(g,&w,&mb,0,other,&out));assert(zt_mp_hud_frame_roster(g,&w,&mb,0,0,NULL,roster,3,with,&out));assert(memcmp(other,with,sizeof other));puts("PASS reciprocal visibility");
 mb.alive=0;assert(zt_mp_hud_frame_roster(g,&w,&ma,0,0,NULL,roster,3,other,&out)&&!memcmp(other,baseline,sizeof other));mb.alive=1;
 b[0x1029]=(b[0x1029]+1)%16;assert(zt_mp_hud_frame_roster(g,&w,&ma,0,0,NULL,roster,3,other,&out)&&!memcmp(other,baseline,sizeof other));b[0x1029]=a[0x1029];
 b[0x28fc]=(b[0x28fc]+1)%48;assert(zt_mp_hud_frame_roster(g,&w,&ma,0,0,NULL,roster,3,other,&out)&&!memcmp(other,baseline,sizeof other));b[0x28fc]=a[0x28fc];
 assert(!memcmp(wram,before,65536));memcpy(scratch,wram,65536);assert(zt_mp_link_render_peers(scratch,&ma,roster,3));ZtMpActorLife l={0};assert(zt_mp_pool_refresh(scratch,&l));assert(l.snapshot.count==w.life.snapshot.count+1);unsigned slot=0;while(!(l.snapshot.occupied&~w.life.snapshot.occupied&(UINT64_C(1)<<slot)))slot++;assert(l.snapshot.record[slot][63]==31&&word(l.snapshot.record[slot],32)==word(b,0xdec));
 puts("PASS native raster changes with link peer, dead/cross-floor/cross-map exclusion, private allocation and unchanged shared RAM");zt_r158_game_stop(g);free(g);return 0;
}
