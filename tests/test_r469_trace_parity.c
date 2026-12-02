/* Real cartridge: compare traced and untraced native composite pixels
 * at identical interpolated poses with gameplay frozen between captures. */
#define main previous_shared_tick_test
#include "test_r420_shared_tick.c"
#undef main
static void marker_ref(const uint8_t *rom,const ZtMpRenderView *v,const ZtMpCombatMember *m,unsigned phase){
 uint8_t pose[65536];memcpy(pose,m->ram,sizeof pose);put(pose,0xdec,v->pose.x);put(pose,0xdee,v->pose.y);put(pose,0xe04,v->pose.angle);put(pose,0xe00,word(rom,0x8124+4*v->pose.angle));put(pose,0xe02,word(rom,0x8126+4*v->pose.angle));put(pose,0xeb6,phase);
 uint16_t group[4][3];int n=zt_r210_map_marker(pose,rom,2097152,phase,group);assert(n==1||n==4);assert(v->map_valid&&v->map_markers.count>=(unsigned)n);
 for(int i=0;i<n;i++){int dx=((int)group[i][2]-(int)group[0][2]-2)*32,dy=((int)group[i][0]-(int)group[0][0]-2)*32;if(v->map_markers.marker[i].dx!=dx||v->map_markers.marker[i].dy!=dy){fprintf(stderr,"heading mismatch: pose=%u committed=%u phase=%u glyph=%d actual=%d,%d expected=%d,%d\n",v->pose.angle,word(m->ram,0xe04),phase,i,v->map_markers.marker[i].dx,v->map_markers.marker[i].dy,dx,dy);abort();}}
}
int main(int argc,char**argv){assert(argc==2);uint8_t*rom=malloc(2097152);FILE*f=fopen(argv[1],"rb");assert(rom&&f&&fread(rom,1,2097152,f)==2097152);fclose(f);uint32_t*copy=malloc(640*224*sizeof *copy);uint8_t*before=malloc(3*65536);assert(copy&&before);unsigned frames=0,markers=0,traces=0,diverge=0,parity=0;
 for(unsigned env=0;env<3;env++){
 ZtMpSetup s;zt_mp_defaults(&s);s.enabled=1;s.humans=2;s.bots=0;s.level=env*16;s.deathmatch=0;s.score_limit=s.time_limit=0;memset(s.character,0,sizeof s.character);ZtMpMode*m=zt_mp_mode_start(rom,2097152,&s,0,0,100,1);assert(m);ZtMpCombatWorld*w=m->session.worlds[s.level].context;ZtMpCombatMember*a=m->session.actors[0],*b=m->session.actors[1];ZtMpCommand cmd[36]={0};
 for(unsigned t=0;t<16;t++){
  cmd[0].pad=(t%2?1:8)|4;cmd[1].pad=(t%2?4:8)|1;assert(zt_mp_mode_tick(m,cmd)==1);memcpy(before,w->ram,65536);memcpy(before+65536,a->ram,65536);memcpy(before+2*65536,b->ram,65536);
  for(unsigned j=0;j<5;j++){
   const uint32_t*p;unsigned x,y;ZTR160Enhancements opt={0};opt.window_resolution_3d=(t&1);zt_mp_mode_options(m,&opt,100,1);zt_mp_mode_interpolate(m,1,j/4.0);assert(zt_mp_mode_frame(m,&p,&x,&y)&&x==640&&y==224);memcpy(copy,p,640*224*sizeof *p);
   for(unsigned v=0;v<2;v++){const ZtMpRenderView*rv=zt_mp_mode_view(m,v);const ZtMpCombatMember*subject=m->session.actors[v];assert(rv);marker_ref(rom,rv,subject,word(w->ram,0xeb6));markers++;traces+=!!rv->trace_valid;diverge+=rv->pose.angle!=word(subject->ram,0xe04);}
   assert(zt_mp_mode_frame(m,&p,&x,&y)&&!memcmp(copy,p,640*224*sizeof *p));frames++;
   opt.window_resolution_3d=!opt.window_resolution_3d;zt_mp_mode_options(m,&opt,100,1);
   assert(zt_mp_mode_frame(m,&p,&x,&y));
   if(memcmp(copy,p,640*224*sizeof *p)){unsigned k=0;while(k<640*224&&copy[k]==p[k])k++;fprintf(stderr,"trace/native pixel mismatch region=%u tick=%u phase=%u x=%u y=%u old=%06x new=%06x\n",env,t,j,k%640,k/640,copy[k],p[k]);abort();}parity++;
   for(unsigned v=0;v<2;v++){const ZtMpRenderView*rv=zt_mp_mode_view(m,v);assert(rv&&rv->trace_valid==!!opt.window_resolution_3d);}
   assert(!memcmp(before,w->ram,65536)&&!memcmp(before+65536,a->ram,65536)&&!memcmp(before+2*65536,b->ram,65536));
  }
 }
 printf("PASS region %u: 80 same-pose composite repeats, native marker headings and unchanged gameplay RAM\n",env);fflush(stdout);zt_mp_mode_stop(m);
 }
 assert(diverge&&traces&&parity==240);printf("PASS %u traced/untraced full-frame pixel comparisons (%u pixels)\n",parity,parity*640*224);printf("PASS %u composite repeat comparisons, %u viewer marker checks, %u traced views, %u displaced/interpolated headings\n",frames,markers,traces,diverge);free(copy);free(before);free(rom);return 0;
}
