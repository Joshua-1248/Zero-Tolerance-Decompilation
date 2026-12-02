/* R472: replay the exact pre-raster multiplayer scene; no live-state mutation. */
#define main previous_shared_tick_test
#include "test_r420_shared_tick.c"
#include "../src/native_window3d_r176.h"
#undef main
static unsigned long raster_bytes,viewport_pixels,trace_checks;
static int replay(const uint8_t *rom,const ZtMpRenderView *v){
 ZTR158Game *g=calloc(1,sizeof *g);ZTR206WallTrace *wall=malloc(sizeof *wall);
 uint8_t raster[10240],protect[10240];uint32_t *rgb=malloc(320*224*sizeof *rgb);uint16_t *owner=malloc(320*224*sizeof *owner);uint8_t *layers=malloc(2*320*224);assert(g&&wall&&rgb&&owner&&layers);
 g->cpu.rom=rom;g->cpu.rom_len=2097152;g->head_valid=1;memcpy(g->head_ram,v->scene_ram,65536);
 assert(!zt_r158_render_view_scratch(g,&v->pose,raster));assert(!memcmp(raster,v->raster,sizeof raster));raster_bytes+=sizeof raster;
 if(v->trace_valid){assert(!zt_r206_render_view_trace(g,&v->pose,raster,protect,wall));assert(!memcmp(raster,v->raster,sizeof raster));assert(!memcmp(protect,v->protect,sizeof protect));assert(!memcmp(wall,&v->walls,sizeof *wall));trace_checks++;}
 assert(!memcmp(v->vdp.vram+0x20,v->raster,sizeof raster));
 assert(!zt_r225_vdp_frame_owner(&v->vdp,rgb,owner,layers,layers+320*224,320,320,224));unsigned vx,vy;assert(!zt_r209_find_view(&v->vdp,owner,&vx,&vy));
 for(unsigned y=vy;y<vy+80;y++)for(unsigned x=vx;x<vx+256;x++){unsigned i=y*320+x;assert(rgb[i]==v->raw[i]&&owner[i]==v->owner[i]&&layers[i]==v->palette[i]&&layers[320*224+i]==v->under[i]);viewport_pixels++;}
 free(layers);free(owner);free(rgb);free(wall);free(g);return 1;
}
static void read_blob(const char *dir,unsigned id,const char *name,void *data,size_t size){char path[4096];int n=snprintf(path,sizeof path,"%s/viewer%u-%s",dir,id,name);assert(n>0&&(size_t)n<sizeof path);FILE *f=fopen(path,"rb");assert(f&&fread(data,1,size,f)==size&&fgetc(f)==EOF);fclose(f);}
static void disk_replay(const uint8_t *rom,const char *dir,unsigned id){
 ZtMpRenderView *v=calloc(1,sizeof *v);assert(v);char path[4096],line[512];int n=snprintf(path,sizeof path,"%s/info.txt",dir);assert(n>0&&(size_t)n<sizeof path);FILE *f=fopen(path,"r");assert(f);unsigned found=0,format=0,abi=0,order=0;const uint16_t endian=1;
 while(fgets(line,sizeof line,f)){unsigned j,sub,level,floor,x,y,a,t;int pitch;unsigned long long tick;size_t trace_bytes;
 if(sscanf(line,"capture_format=%u",&j)==1)format=j;
 if(sscanf(line,"trace_bytes=%zu",&trace_bytes)==1)abi=trace_bytes==sizeof v->walls;
 if(!strcmp(line,*(const uint8_t*)&endian?"word_order=little\n":"word_order=big\n"))order=1;
 if(sscanf(line,"viewer=%u subject=%u level=%u floor=%u tick=%llu pose=%u,%u,%u,%d traced=%u",&j,&sub,&level,&floor,&tick,&x,&y,&a,&pitch,&t)==10&&j==id){assert(x<8192&&y<8192&&a<512&&pitch>=-32768&&pitch<=32767&&t<2);v->pose=(ZTR158Pose){x,y,a,pitch,tick};v->trace_valid=t;found=1;}}
 fclose(f);assert(found&&format==2&&abi&&order);
 read_blob(dir,id,"scene-ram.bin",v->scene_ram,sizeof v->scene_ram);read_blob(dir,id,"raster.bin",v->raster,sizeof v->raster);read_blob(dir,id,"vram.bin",v->vdp.vram,sizeof v->vdp.vram);read_blob(dir,id,"cram.bin",v->vdp.cram,sizeof v->vdp.cram);read_blob(dir,id,"vsram.bin",v->vdp.vsram,sizeof v->vdp.vsram);read_blob(dir,id,"vdp-reg.bin",v->vdp.reg,sizeof v->vdp.reg);read_blob(dir,id,"sat-cache.bin",v->vdp.sat_cache,sizeof v->vdp.sat_cache);read_blob(dir,id,"sat-live.bin",&v->vdp.sat_cache_live,1);read_blob(dir,id,"owner.bin",v->owner,sizeof v->owner);read_blob(dir,id,"palette.bin",v->palette,sizeof v->palette);read_blob(dir,id,"under.bin",v->under,sizeof v->under);
 if(v->trace_valid){read_blob(dir,id,"protect.bin",v->protect,sizeof v->protect);read_blob(dir,id,"walls.bin",&v->walls,sizeof v->walls);}
 unsigned char *ppm=malloc(320*224*3+32);assert(ppm);const char header[]="P6\n320 224\n255\n";size_t hs=sizeof header-1;read_blob(dir,id,"raw.ppm",ppm,hs+320*224*3);assert(!memcmp(ppm,header,hs));for(unsigned i=0;i<320*224;i++)v->raw[i]=0xff000000u|(uint32_t)ppm[hs+3*i]<<16|(uint32_t)ppm[hs+3*i+1]<<8|ppm[hs+3*i+2];free(ppm);assert(replay(rom,v));free(v);
}
int main(int argc,char **argv){assert(argc==2||argc==4);uint8_t *rom=malloc(2097152);FILE *f=fopen(argv[1],"rb");assert(rom&&f&&fread(rom,1,2097152,f)==2097152&&fgetc(f)==EOF);fclose(f);unsigned frames=0,views=0;
 if(argc==4){unsigned id=(unsigned)strtoul(argv[3],NULL,10);assert(id<4);disk_replay(rom,argv[2],id);views=1;}
 else for(unsigned env=0;env<3;env++)for(unsigned humans=1;humans<=2;humans++){
 ZtMpSetup s;zt_mp_defaults(&s);s.enabled=1;s.humans=humans;s.bots=2;s.level=env*16;s.deathmatch=0;s.score_limit=s.time_limit=0;memset(s.character,0,sizeof s.character);
 ZtMpMode *m=zt_mp_mode_start(rom,2097152,&s,0,0,100,1);assert(m);ZtMpCommand cmd[36]={0};for(unsigned i=0;i<humans+2;i++)assert(zt_mp_mode_cheat_toggle(m,i,ZT_MP_CHEAT_INVINCIBLE));
 for(unsigned t=0;t<12;t++){cmd[0].pad=(t%6<4?1:2)|(t%8<4?4:8)|(t%2?16:0);cmd[1].pad=1|8;assert(zt_mp_mode_tick(m,cmd)==1);ZTR160Enhancements opt={0};opt.window_resolution_3d=t%2;opt.remove_vertical_striping=t%3==0;zt_mp_mode_options(m,&opt,100,1);
 for(unsigned a=0;a<3;a++){const uint32_t *pixels;unsigned w,h;zt_mp_mode_interpolate(m,t%4!=0,a/2.0);assert(zt_mp_mode_frame(m,&pixels,&w,&h));for(unsigned i=0;i<humans;i++){const ZtMpRenderView *v=zt_mp_mode_view(m,i);assert(v&&replay(rom,v));views++;}frames++;}}
 printf("PASS region=%u humans=%u bots=2 frames=36\n",env,humans);fflush(stdout);zt_mp_mode_stop(m);}
 printf("PASS frames=%u views=%u raster_bytes=%lu viewport_pixels=%lu traced_replays=%lu\n",frames,views,raster_bytes,viewport_pixels,trace_checks);free(rom);return 0;}
