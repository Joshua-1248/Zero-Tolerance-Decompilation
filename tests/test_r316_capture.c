#define _POSIX_C_SOURCE 200809L
#define main old_carousel_main
#include "test_r312_carousel.c"
#undef main
#include "zt_inventory_capture_r316.h"
#include "zt_inventory_persist_r309.h"
#include <dirent.h>
#include <stdlib.h>
#include <unistd.h>
extern void f_057EC4(ZTCpu*),f_058A74(ZTCpu*);
static char directory[]="/tmp/zt316-capture-XXXXXX";
static struct zt_native_bank captured;
static uint8_t key[9];static unsigned request,done;
static void capture_hook(ZTR158Game *game){
 hook(game);
 if(!filled||!request||done)return;
 ZTCpu *c=&game->cpu;const struct zt_r305_hooks *p=zt_r311_current(c);assert(p&&!p->retired&&!p->suspended);
 /* Use the real floor-password construction path with controlled eligibility. */
 uint32_t d[8],a[8];memcpy(d,c->d,sizeof d);memcpy(a,c->a,sizeof a);
 unsigned x=c->x,n=c->n,z=c->z,v=c->v,cf=c->cf,pc=c->last_pc;
 WR16(c,0xff0000u+0x8000u-22742u,0);WR16(c,0xff0000u+0x8000u-22740u,225);
 assert(!setenv("ZT_INVENTORY_CONTINUATION_DIR",directory,1));
 PUSH32(c,pc);f_057EC4(c);assert(!c->fault&&c->a[7]==a[7]);
 assert(!unsetenv("ZT_INVENTORY_CONTINUATION_DIR"));
 memcpy(key,c->ram+0x8000u-22724u,9);captured=p->bank;assert(!zt_native_sync(&captured,c->ram,65536));
 assert(zt_r316_capture(p,c,0x57f88,0xff0000u+0x8000u-22724u,directory)==1); /* existing */
 assert(zt_r316_capture(p,c,0x58044,0xff0000u+0x8000u-22724u,directory)==1);
 assert(zt_r316_capture(p,c,0x57f88,0xff0000u+0x8000u-22723u,directory)==1);
 memcpy(c->d,d,sizeof d);memcpy(c->a,a,sizeof a);c->x=x;c->n=n;c->z=z;c->v=v;c->cf=cf;c->last_pc=pc;done=1;
}
int main(int argc,char **argv){
 assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom&&fgetc(f)==EOF);fclose(f);assert(zt_test_is_exact_retail_rom(rom,sizeof rom));
 assert(mkdtemp(directory));assert(!unsetenv("ZT_INVENTORY_CONTINUATION_DIR"));
 for(unsigned ch=0;ch<5;ch++){
  boot(ch);attached=fill_requested=filled=request=done=0;g.tick_hook=capture_hook;fill_requested=1;
  for(unsigned i=0;i<600&&!filled;i++){step(0);}
  assert(filled);request=1;for(unsigned i=0;i<600&&!done;i++){step(0);}
  assert(done);
  DIR *dir=opendir(directory);assert(dir);struct dirent *e;unsigned count=0;
  while((e=readdir(dir)))if(strstr(e->d_name,".zti")){
   char path[4096];int r=snprintf(path,sizeof path,"%s/%s",directory,e->d_name);assert(r>0&&(size_t)r<sizeof path);
   struct zt_native_bank b;assert(!zt_r309_load(&b,path,key,rom,sizeof rom));
   uint8_t got[160],want[160];assert(!zt_r309_encode(got,&b,key,rom,sizeof rom));assert(!zt_r309_encode(want,&captured,key,rom,sizeof rom));assert(!memcmp(got,want,160));
   assert(!unlink(path));count++;
  }
  closedir(dir);assert(count==1);
  /* Validate the emitted nine-character password with the unmodified decoder. */
  static uint8_t r[65536];memset(r,0,sizeof r);memcpy(r+0x5000,key,9);ZTCpu c={0};c.ram=r;c.rom=rom;c.rom_len=sizeof rom;c.a[6]=0xff8000;c.a[7]=0xfff000;c.a[0]=0xff5000;c.step_limit=1000000;PUSH32(&c,0xdead);f_058A74(&c);assert(!c.fault&&(uint16_t)c.d[7]==0&&c.a[7]==0xfff000);
  printf("PASS character %u: live floor encoder, exact 15-slot companion, no overwrite, wrong-call rejection, original decoder accepted\n",ch);fflush(stdout);g.tick_hook=NULL;zt_r158_game_stop(&g);
 }
 assert(!rmdir(directory));return 0;
}
