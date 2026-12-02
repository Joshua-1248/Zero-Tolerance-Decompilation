#include "../src/multiplayer/zt_mp_gameplay.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static unsigned w(const uint8_t*r,unsigned a){return 256u*r[a]+r[a+1];}
static void put(uint8_t*r,unsigned a,unsigned v){r[a]=v>>8;r[a+1]=v;}
static void queue(uint8_t*r,unsigned addr,unsigned n){put(r,0x90e,n);put(r,0x910,0);for(unsigned i=0;i<n;i++){put(r,0x8ce +4*i,addr>>16);put(r,0x8d0+4*i,addr);}}
int main(int argc,char**argv){assert(argc==2);uint8_t*rom=malloc(2097152);FILE*f=fopen(argv[1],"rb");assert(rom&&f&&fread(rom,1,2097152,f)==2097152);fclose(f);uint8_t*r=calloc(2,65536);assert(r);uint16_t panel[2][36]={{0}};unsigned valid[2]={0};
 for(unsigned n=1;n<=16;n++){
  memset(r,0,2*65536);memset(valid,0,sizeof valid);queue(r,0x1e5c2,n);queue(r+65536,0x1e64c,1);
  assert(zt_mp_radio_tick(r,rom,2097152,panel[0],valid)&&w(r,0x90e)==n-1&&w(r,0x910)==20&&valid[0]&&!valid[1]);
  assert(w(r+65536,0x90e)==1&&!w(r+65536,0x910));
  assert(zt_mp_radio_tick(r+65536,rom,2097152,panel[1],valid+1)&&valid[1]);
  for(unsigned i=0;i<36;i++){assert(panel[0][i]==w(rom,0x1e04c+2u*(uint8_t)(rom[0x1e5c2+i]-32)));assert(panel[1][i]==w(rom,0x1e04c+2u*(uint8_t)(rom[0x1e64c+i]-32)));}
  unsigned duration=(20+n-1)/n;
  for(unsigned j=1;j<=duration;j++){assert(zt_mp_radio_tick(r,rom,2097152,panel[0],valid));assert(w(r,0x910)==(j==duration?0:20-j*n));}
  for(unsigned i=0;i<36;i++)assert(panel[0][i]==0xe573);
  assert(w(r+65536,0x910)==20&&w(r+65536,0x90e)==0);
 }
 free(r);free(rom);puts("PASS 16 native radio queue lengths, exact glyphs, duration, clear, independent participants");return 0;}
