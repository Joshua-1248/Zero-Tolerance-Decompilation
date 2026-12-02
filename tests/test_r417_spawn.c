#include "../src/multiplayer/zt_multiplayer.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static uint8_t ram[65536],rom[2097152],used[1024];
#define GRID 0x7cd6u
static void reset(void){memset(ram,0,sizeof ram);memset(used,0,sizeof used);for(unsigned i=0;i<256;i++)ram[0x7bc6+i]=i;memset(ram+GRID,1,16*1024);}
int main(int argc,char **argv){assert(argc==2);FILE *f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom);fclose(f);unsigned best=0,seed=330;
assert(rom[0xe23e + 119]==0&&rom[0xa20a+119]==0);
reset();ram[GRID+seed]=119;ram[GRID+seed+1]=119;ram[GRID+seed+2]=0;
assert(zt_mp_spawn_native(ram,rom,sizeof rom,0,used,seed,0,1,&best)&&best==seed);used[seed]=1;
assert(zt_mp_spawn_native(ram,rom,sizeof rom,0,used,seed,0,1,&best)&&best==seed+2);
assert(zt_mp_spawn_native(ram,rom,sizeof rom,0,used,seed,1,1,&best)&&best==seed+2);
used[seed+2]=2;assert(!zt_mp_spawn_native(ram,rom,sizeof rom,0,used,seed,0,1,&best));
reset();ram[GRID+seed]=119;ram[GRID+seed+1]=2;ram[GRID+seed+1+32]=0;ram[GRID+seed+2]=0;used[seed]=1;
assert(zt_mp_spawn_native(ram,rom,sizeof rom,0,used,seed,0,1,&best)&&best==seed+33);used[seed+33]=1;
assert(!zt_mp_spawn_native(ram,rom,sizeof rom,0,used,seed,0,1,&best));
reset();ram[GRID+seed]=119;ram[GRID+seed+1]=6;ram[GRID+seed+2]=0;used[seed]=1;
assert(zt_mp_spawn_native(ram,rom,sizeof rom,0,used,seed,0,1,&best)&&best==seed+2);
ram[GRID+seed+1]=23;assert(!zt_mp_spawn_native(ram,rom,sizeof rom,0,used,seed,0,1,&best));
ram[GRID+seed+1]=1;assert(!zt_mp_spawn_native(ram,rom,sizeof rom,0,used,seed,0,1,&best));
reset();ram[GRID+1024+seed]=119;ram[GRID+1024+seed+1]=0;assert(zt_mp_spawn_native(ram,rom,sizeof rom,1,used,seed,0,0,&best)&&best==seed+1);assert(!zt_mp_spawn_native(ram,rom,sizeof rom,0,used,seed,0,1,&best));
puts("PASS authored property 119, occupied seeds, neutral traversal, diagonal sides, doors, floor triggers, solid walls and floor isolation");return 0;}
