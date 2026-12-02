#include "../new/multiplayer/zt_multiplayer.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static uint8_t ram[65536],rom[2097152];
int main(int argc,char **argv){
 assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom);fclose(f);
 const unsigned bases[]={0x15a10a,0x160424,0x16602c};uint8_t used[1024];unsigned best;
 for(unsigned env=0;env<3;env++){
  memcpy(ram+0x7bc6,rom+bases[env]+6144,256);memcpy(ram+0x7cd6,rom+bases[env]+6400,16384);
  unsigned seed=0;while(seed<1024&&ram[0x7bc6+ram[0x7cd6+seed]]!=119)seed++;assert(seed<1024);
  for(unsigned dm=0;dm<2;dm++){
   memset(used,0,sizeof used);for(unsigned i=0;i<36;i++){assert(zt_mp_spawn_native(ram,rom,sizeof rom,0,used,seed,dm,1,&best));assert(!used[best]);assert(best==seed||!ram[0x7bc6+ram[0x7cd6+best]]);if(!dm&&!i)assert(best==seed);used[best]=1;}
   printf("PASS retail env=%u mode=%s 36 distinct spawn cells seed=(%u,%u)\n",env,dm?"DM":"coop",seed%32,seed/32);
  }
 }
 return 0;
}
