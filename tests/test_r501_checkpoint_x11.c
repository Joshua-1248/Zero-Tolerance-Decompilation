/* Exercise the production X11 fullscreen checkpoint composition, with the
 * original sequence in a host-clocked worker rather than synthetic RGB. */
#include "../new/multiplayer/zt_mp_mode.c"
#include "../src/gui_x11.c"
#include <assert.h>
int main(int argc,char **argv){
 assert(argc==2);uint8_t *rom=malloc(2097152);FILE*f=fopen(argv[1],"rb");assert(rom&&f&&fread(rom,1,2097152,f)==2097152);fclose(f);
 ZTR147CharacterView *v=calloc(1,sizeof *v);assert(v);v->display=XOpenDisplay(NULL);assert(v->display);int scr=DefaultScreen(v->display);unsigned ww=800,wh=560;
 v->window=XCreateSimpleWindow(v->display,RootWindow(v->display,scr),0,0,ww,wh,0,0,0);v->gc=XCreateGC(v->display,v->window,0,NULL);v->open=1;XMapWindow(v->display,v->window);XSync(v->display,False);
 ZtMpSetup s;zt_mp_defaults(&s);s.enabled=1;s.humans=4;s.deathmatch=0;s.level=0;s.score_limit=s.time_limit=0;v->multiplayer=s;
 v->match=zt_mp_mode_start(rom,2097152,&s,1,0,100,1);assert(v->match);v->enhancements.window_resolution_3d=1;v->enhancements.remove_checkerboarding=1;v->enhancements.smooth_gradients=1;
 ZtMpCommand cmd[36]={0};ZtMpCombatWorld*w=v->match->session.worlds[0].context;w->pending_transition.countdown=1;assert(zt_mp_mode_tick(v->match,cmd)==1&&zt_mp_mode_cutscene(v->match)&&v->match->region_sequence);
 unsigned checked=0;for(unsigned i=0;i<150;i++){
  assert(zt_mp_mode_vblank(v->match,cmd)==1&&v->match->region_sequence);if(i%10)continue;
  const uint32_t *p;unsigned x,y;assert(zt_mp_mode_frame(v->match,&p,&x,&y)&&x==320&&y==224);
  assert(r401_mp_present(v,p,x,y,zt_mp_mode_cutscene(v->match)?1:s.humans));XSync(v->display,False);XImage *im=XGetImage(v->display,v->window,0,0,ww,wh,AllPlanes,ZPixmap);assert(im);ZTR159Viewport fit;assert(!zt_r159_viewport(ww,wh,&fit));
  for(unsigned yy=0;yy<wh;yy++)for(unsigned xx=0;xx<ww;xx++){
   unsigned expected=0;if(xx>=fit.x&&yy>=fit.y&&xx<fit.x+fit.width&&yy<fit.y+fit.height)expected=p[(size_t)((yy-fit.y)*224/fit.height)*320+(xx-fit.x)*320/fit.width]&0xffffffu;
   assert((XGetPixel(im,xx,yy)&0xffffffu)==expected);
  }
  XDestroyImage(im);checked++;
 }
 printf("PASS %u four-human checkpoint frames, %llu X11 drawable pixels exact; original screen not split or enhanced\n",checked,(unsigned long long)checked*ww*wh);
 zt_mp_mode_stop(v->match);XDestroyImage(v->window_image);free(v->r216_sent);XFreeGC(v->display,v->gc);XDestroyWindow(v->display,v->window);XCloseDisplay(v->display);free(v);free(rom);return 0;
}
