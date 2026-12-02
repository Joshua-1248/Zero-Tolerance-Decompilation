#define main r547_historical_main
#include "test_r547_kind8.c"
#undef main
#include "bzt/bzt_wall_queue_r561.h"
int main(int argc,char **argv){assert(argc==2);BZTFrontend*f=cold(argv[1],0);complete(f,0);
 uint8_t *ram=malloc(65536),*before=malloc(65536);assert(ram&&before);ZTCpu c={0};c.ram=ram;c.rom=f->rom;c.rom_len=f->size;
 unsigned count=0;for(unsigned k=0;k<8;k++)for(unsigned slot=0;slot<30;slot++){
 memcpy(ram,f->ram,65536);for(unsigned i=0;i<30;i++)WR8(&c,BZT_R561_WALL_QUEUE+i*8+4,255);WR8(&c,0xff5da2,slot);
 unsigned cell=32*(4+k)+5+slot%12,packed,meta;assert(!bzt_july_window_cell(ram,cell,&packed,&meta));
 WR8(&c,BZT_R561_WALL_MAP+cell,f->rom[0x149f0+k]);ram[packed]=ram[0xa5fa+cell];assert(bzt_r561_wall_enqueue(&c,cell)==1);
 for(unsigned t=1;t<=24;t++){BZTWallPlan561 p;assert(!bzt_r562_wall_tick_publish(&c,&p));assert(p.count==(t%8==0));assert(ram[packed]==ram[0xa5fa+cell]&&ram[packed]==f->rom[0x149f0+8*(t/8)+k]);if(p.count){count++;assert(p.change[0].spawn==(t==24));}}
 }
 memcpy(ram,f->ram,65536);for(unsigned i=0;i<9;i++){unsigned cell=(10+i/3)*32+10+i%3;ram[0xa5fa+cell]=f->rom[0x149f0+i%8];}
 BZTSpecialScan562 scan;assert(bzt_r562_special_scan_all(&c,11*256+128,11*256+128,&scan)==9);for(unsigned i=0;i<9;i++)assert(scan.hit[i].cell==(10+i/3)*32+10+i%3&&scan.hit[i].tile==f->rom[0x149f0+i%8]);
 WR16(&c,0xff3c70,1);assert(bzt_r562_special_scan_all(&c,11*256,11*256,&scan)==0&&scan.count==0);WR16(&c,0xff3c70,0);assert(bzt_r562_special_scan_all(&c,0,0,&scan)==-1);
 memcpy(ram,f->ram,65536);for(unsigned i=0;i<30;i++)WR8(&c,BZT_R561_WALL_QUEUE+i*8+4,255);WR8(&c,0xff5da2,0);ram[0xa5fa+100]=f->rom[0x149f0];assert(bzt_r561_wall_enqueue(&c,100)==1);WR8(&c,BZT_R561_WALL_QUEUE+4,7);WR16(&c,0xff3c7c,0);memcpy(before,ram,65536);BZTWallPlan561 p;assert(bzt_r562_wall_tick_publish(&c,&p)==-2&&!memcmp(before,ram,65536));WR16(&c,0xff2c5c,1);memcpy(before,ram,65536);assert(bzt_r562_wall_tick_publish(&c,&p)==-2&&!memcmp(before,ram,65536));
 assert(count==720);printf("PASS %u persistent tile updates, all 240 wall/slot fixtures on original starting map layout, nine-hit scan, region/edge/linked/map guards\n",count);free(ram);free(before);close_f(f);return 0;}
