#include "../src/bzt/bzt_renderer_setup.h"
#include "../src/bzt/bzt_render_leaves.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static unsigned w(const uint8_t*r,unsigned a){return r[a]*256u+r[a+1];}
static void sw(uint8_t*r,unsigned a,unsigned v){r[a]=v>>8;r[a+1]=v;}
static void sl(uint8_t*r,unsigned a,unsigned v){sw(r,a,v>>16);sw(r,a+2,v);}
static unsigned l(const uint8_t*r,unsigned a){return w(r,a)<<16|w(r,a+2);}
/* Independent closed-form candidates: stepping k times accumulates the
 * entire reciprocal product, rather than repeatedly carrying fractions. */
static void candidate(unsigned k,unsigned initial,unsigned slope,int sign,int other,int *x,int *y,unsigned *frac){unsigned sum=initial+k*slope;*x=sign*(int)(k+1);*y=other*(int)(sum/256);*frac=sum%256;}
int main(int argc,char**argv){assert(argc==3);const BZTProfile*p=bzt_identify_file(argv[1]);assert(p==bzt_profile(BZT_PROTOTYPE_3M));uint8_t*rom=malloc(p->size),*retail=malloc(2097152),*r=calloc(1,65536),*e=malloc(65536);FILE*f=fopen(argv[1],"rb"),*g=fopen(argv[2],"rb");assert(rom&&retail&&r&&e&&f&&g&&fread(rom,1,p->size,f)==p->size&&fread(retail,1,2097152,g)==2097152);fclose(f);fclose(g);
 unsigned leaves=0,empty=0,solid=0,shapes=0,clear=0,unknown=0,hitcases=0,guards=0;
 for(size_t i=0;i<bzt_render_leaf_count();i++){const BZTRenderLeaf*m=bzt_render_leaf_at(i);if(m->retail>=0xbfe2&&m->retail<=0xc5ee){assert(!memcmp(retail+m->retail,rom+m->beyond[0],m->bytes));leaves++;}}assert(leaves==8);
 static const unsigned angles[]={0,1,31,64,96,127,129,160,192,224,255,257,288,320,352,383,385,416,448,480,511};
 static const unsigned fractions[]={0,1,64,127,128,192,254,255};
 static const unsigned loop[]={0xc8e0,0xc6dc,0xcce8,0xcae4};
 static const unsigned hit[][2]={{0xc9c6,0xca28},{0xc7c2,0xc7f2},{0xcdce,0xce30},{0xcbca,0xcbfa}};
 static const unsigned shape[][2]={{3,5},{2,4},{5,3},{4,2}};
 const unsigned base=0xa5fa;
 for(unsigned angle=1;angle<512;angle++)if(angle%128)for(unsigned i=0;i<8;i++)for(unsigned j=0;j<8;j++){
  unsigned q=angle/128,fx=fractions[i],fy=fractions[j],a=0x824e + 4*angle;int sx=q<2?1:-1,sy=(q==1||q==2)?1:-1;unsigned dx0=(sx>0?255-fx:fx)*w(rom,a)/256+(sy>0?fy:255-fy),dy0=(sy>0?255-fy:fy)*w(rom,a+2)/256+(sx>0?fx:255-fx);
  /* Four fixtures: empty, solid boundary, corner-shape pass/hit,
   * transparent special property. The test oracle orders the two
   * complete candidate streams and checks every terminal register. */
  for(unsigned kind=0;kind<4;kind++){
   memset(r,0,65536);sl(r,0x104e,0xff0000+base);sw(r,0xdfa,16*256+fx);sw(r,0xdfc,16*256+fy);sw(r,0xede,12);uint32_t pc;assert(!bzt_july_render_prefix(p,r,&pc));
   for(unsigned y=0;y<32;y++)for(unsigned x=0;x<32;x++)if(x==4||x==28||y==4||y==28)r[base+32*y+x]=(uint8_t)(kind?1:0);
   r[0xa4eb]=kind==1?1:kind==2?shape[q][(i+j)&1]:0x77;
   BZTRaySeed seed;assert(!bzt_july_ray_seed(p,rom,p->size,r,angle,&seed));assert(seed.next_pc==loop[q]);
   unsigned k0=0,k1=0,count=0,steps=0,expected_pc=0,expected_hit=0,expected_axis=0,expected_prop=0;int x0=0,y0=0,x1=0,y1=0;unsigned f0=0,f1=0;
   for(unsigned k=0;k<128;k++){
    candidate(k0,dx0,w(rom,a),sx,sy,&x0,&y0,&f0);candidate(k1,dy0,w(rom,a+2),sy,sx,&y1,&x1,&f1);
    /* Compare in the original signed lexicographic candidate order. */
    unsigned axis=(abs(x0)>abs(x1)|| (abs(x0)==abs(x1)&&abs(y0)>=abs(y1)));int x=axis?x1:x0,y=axis?y1:y0;
    if(abs(x)>12||abs(y)>12){expected_pc=loop[q]+0x3e;break;}
    count++;unsigned at=base+(16+y)*32+16+x;unsigned prop=r[at]?r[0xa4ea+r[at]]:0;
    if(prop==0x77)prop=0;
    if(prop==shape[q][axis]&&(axis?f1:f0)+w(rom,a+2*axis)>255)prop=0;
    if(prop){expected_pc=hit[q][axis];expected_hit=0xff0000+at;expected_axis=axis;expected_prop=prop;break;}
    if(axis)k1++;else k0++;steps++;
   }
   memcpy(e,r,65536);BZTRayTrace t;int rc=bzt_july_ray_walk(p,rom,p->size,r,&seed,&t);if(rc||t.next_pc!=expected_pc||t.steps!=steps){fprintf(stderr,"angle=%u fx=%u fy=%u kind=%u rc=%d actual=%x/%u expected=%x/%u\n",angle,fx,fy,kind,rc,t.next_pc,t.steps,expected_pc,steps);abort();}
   assert(t.candidates==count&&t.hit==expected_hit&&t.property==expected_prop&&t.axis==expected_axis&&!memcmp(r,e,65536));assert(seed.d[0]==(uint16_t)x0&&seed.d[1]==(uint16_t)y0&&seed.d[2]==f0&&seed.d[4]==(uint16_t)x1&&seed.d[5]==(uint16_t)y1&&seed.d[6]==f1);
   if(kind==0)empty++;else if(kind==1)solid++;else if(kind==2)shapes++;else clear++;
   if(t.hit){unsigned x=(unsigned)((t.hit-0xff0000-base)%32),y=(unsigned)((t.hit-0xff0000-base)/32),tile=r[t.hit&65535];assert(!bzt_july_ray_hit_prefix(p,r,&seed,&t));assert(l(r,0xea2)==t.hit&&l(r,0x3d5e)==t.hit&&l(r,0xe96)==0xff9cea+8*tile&&seed.d[0]==x*256&&seed.d[1]==y*256);hitcases++;}
  }
 }
 /* Explicit unsupported special property, invalid seed and cardinal guard. */
 for(unsigned i=0;i<sizeof angles/sizeof *angles;i++){unsigned angle=angles[i];memset(r,0,65536);sl(r,0x104e,0xff0000+base);sw(r,0xdfa,0x1080);sw(r,0xdfc,0x1080);sw(r,0xede,12);uint32_t pc;assert(!bzt_july_render_prefix(p,r,&pc));BZTRaySeed s;if(!(angle%128)){assert(!bzt_july_ray_seed(p,rom,p->size,r,angle,&s));assert(s.next_pc==0xc3f0);continue;}assert(!bzt_july_ray_seed(p,rom,p->size,r,angle,&s));memset(r+base,1,1024);r[0xa4eb]=6;BZTRayTrace t;assert(!bzt_july_ray_walk(p,rom,p->size,r,&s,&t)&&t.next_pc==0x8b50&&t.property==6);unknown++;s.next_pc=0;memcpy(e,r,65536);assert(bzt_july_ray_walk(p,rom,p->size,r,&s,&t)<0&&!memcmp(r,e,65536));guards++;}
 printf("PASS %u exact retail leaf spans, %u empty, %u solid, %u shape, %u transparent ray fixtures, %u hit prefixes, %u unsupported handler boundaries, %u guards\n",leaves,empty,solid,shapes,clear,hitcases,unknown,guards);free(e);free(r);free(retail);free(rom);return 0;}
