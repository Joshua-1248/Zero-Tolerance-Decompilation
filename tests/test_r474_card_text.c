#include "native_dedither_r298.h"
#include <assert.h>
#include <png.h>
#include <stdio.h>
static uint32_t frame[320*224],before[320*224],after[320*224];
static uint16_t layers[320*224],oldlayers[320*224];
static unsigned char pixels[128*96*4];
int main(void){
 const char *names[]={"00_satoe_ishii","01_scott_haile","02_justin_wolf","03_tony_ramos","04_thomas_gjoerup"};
 unsigned total=0,retained=0,portrait=0;
 for(unsigned c=0;c<5;c++){
  char path[512];snprintf(path,sizeof path,"hi_res_textures/hud/whole/reference/cards/%s.png",names[c]);png_image im={.version=PNG_IMAGE_VERSION};assert(png_image_begin_read_from_file(&im,path));assert(im.width==128&&im.height==96);im.format=PNG_FORMAT_RGBA;assert(png_image_finish_read(&im,NULL,pixels,0,NULL));png_image_free(&im);
  memset(frame,0,sizeof frame);memset(layers,0,sizeof layers);
  for(unsigned y=0;y<96;y++)for(unsigned x=0;x<128;x++){unsigned i=(y+128)*320+x+192;const unsigned char*p=pixels+4*(y*128+x);frame[i]=0xff000000u|((unsigned)p[0]<<16)|((unsigned)p[1]<<8)|p[2];if(p[3])layers[i]=0x200;}
  memcpy(oldlayers,layers,sizeof layers);assert(zt_r301_card_ink_guard(frame,oldlayers));size_t old=zt_r298_dither_map(frame,oldlayers,320,224,before);
  assert(zt_r474_card_text_guard(frame,layers));size_t now=zt_r298_dither_map(frame,layers,320,224,after);unsigned prevented=0,face=0;
  for(unsigned y=146;y<212;y++)for(unsigned x=244;x<319;x++){unsigned i=y*320+x;uint32_t rgb=frame[i]&0xffffff; if(!rgb||rgb==0xb6b6da){assert(!after[i]);prevented+=before[i]!=0;}}
  for(unsigned y=128;y<145;y++)for(unsigned x=253;x<319;x++)assert(!after[y*320+x]);
  for(unsigned y=133;y<193;y++)for(unsigned x=197;x<242;x++)face+=after[y*320+x]!=0;
  assert(now>0&&now<=old&&face);printf("card %u: %u text pixels previously altered, %zu/%zu reconstructed, %u portrait pixels\n",c,prevented,now,old,face);total+=prevented;retained+=(unsigned)now;portrait+=face;
 }
 assert(total&&portrait);printf("PASS 5 cards, %u prior text modifications prevented, %u retained mapped pixels (%u portrait)\n",total,retained,portrait);
 memset(frame,0,sizeof frame);memset(layers,0,sizeof layers);layers[150*320+250]=0x200;assert(!zt_r474_card_text_guard(frame,layers)&&layers[150*320+250]==0x200);return 0;
}
