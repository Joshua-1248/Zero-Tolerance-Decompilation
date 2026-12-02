#include "bzt_frontend_menu.h"
#include "bzt_frontend_graphics.h"
#define STAGE 0xff06f8u
#define DATA 0xc00000u
#define CTRL 0xc00004u
static int ok(const BZTProfile*p){return p&&p==bzt_profile(p->revision);}
static int bus_ok(const ZTBus*b){return b&&b->read16&&b->write16&&b->write32;}
static uint16_t rd(const ZTBus*b,uint32_t a){return b->read16(b->context,a);}
static void wr(const ZTBus*b,uint32_t a,uint16_t v){b->write16(b->context,a,v);}
static void group(const ZTBus*b,unsigned i,uint32_t source){b->write32(b->context,CTRL,(0xc000u+i*32u)<<16);for(unsigned j=0;j<16;j++)wr(b,DATA,rd(b,source+2*j));}
static void rom_group(const ZTBus*b,unsigned i,const uint8_t*r){b->write32(b->context,CTRL,(0xc000u+i*32u)<<16);for(unsigned j=0;j<16;j++)wr(b,DATA,(uint16_t)(r[2*j]*256u+r[2*j+1]));}
int bzt_fade_begin(const BZTProfile*p,const uint8_t*r,size_t n,const ZTBus*b,uint32_t source,unsigned colours,unsigned delay,int out,BZTFade*s){
 if(!ok(p)||!r||n!=p->size||!bus_ok(b)||!s||(colours!=16&&colours!=64)||!delay||delay>65535||source<0xff0000u||source>0x1000000u-128u||(source&1u)||(out!=0&&out!=1))return -1;
 *s=(BZTFade){.source=source,.colours=colours,.delay=delay,.remaining=delay,.fade_out=out};
 if(out)group(b,0,source);else rom_group(b,0,r+(p->revision==BZT_PROTOTYPE_3M?0x223b0:0x1c964));
 /* Both entry variants clear/copy the whole 128-byte staging bank. */
 for(unsigned j=0;j<64;j++)wr(b,STAGE+2*j,out?rd(b,source+2*j):0);
 return 0;
}
int bzt_fade_vblank(const ZTBus*b,BZTFade*s){
 if(!bus_ok(b)||!s||!s->delay||(s->colours!=16&&s->colours!=64))return -1;
 if(s->done)return 1;
 if(!s->remaining)return -1;
 s->frames++;if(--s->remaining)return 0;
 s->iterations++;int equal=1;
 for(unsigned j=0;j<s->colours;j++){
  uint32_t a=STAGE+2*j;uint16_t v=rd(b,a),target=s->fade_out?0:rd(b,s->source+2*j);
  static const uint16_t masks[]={0xe00,0xe0,0xe},steps[]={0x200,0x20,2};
  for(unsigned k=0;k<3;k++)if((v&masks[k])!=(target&masks[k])){v=(uint16_t)(v+(s->fade_out?-(int)steps[k]:(int)steps[k]));wr(b,a,v);}
  if(v!=target)equal=0;
 }
 if(equal){if(s->fade_out){b->write32(b->context,CTRL,0xc0000000u);for(unsigned j=0;j<64;j++)wr(b,DATA,0);}s->done=1;return 1;}
 for(unsigned j=0;j<s->colours/16;j++)group(b,j,STAGE+32*j);
 s->updates++;s->remaining=s->delay;
 /* Noncanonical colour bits can prevent native termination. */
 if(s->iterations>=32)return -2;
 return 0;
}
int bzt_menu_after_fade(const BZTProfile*p,const uint8_t*r,size_t n,const ZTBus*b){
 if(!ok(p)||!r||n!=p->size||!bus_ok(b))return -1;
 int big=p->revision==BZT_PROTOTYPE_3M;rom_group(b,1,r+(big?0x836dc:0xaa7c4));wr(b,big?0xff2a4e:0xff29c6,0);wr(b,big?0xff1056:0xff1050,0);return 0;
}
int bzt_menu_input_begin(const BZTProfile*p,const ZTBus*b){
 if(!ok(p)||!bus_ok(b))return -1;
 wr(b,p->revision==BZT_PROTOTYPE_3M?0xff2a4c:0xff29c4,0);wr(b,0xff06d8,900);return 0;
}
int bzt_menu_input_tick(const BZTProfile*p,const ZTBus*b,BZTMenuInput*out){
 if(!ok(p)||!bus_ok(b)||!b->read8||!b->write8||!out)return -1;
 int big=p->revision==BZT_PROTOTYPE_3M;uint32_t sel=big?0xff2a4c:0xff29c4,repeat=big?0xff1058:0xff1052;
 unsigned selected=rd(b,sel);if(selected>1)return -1;*out=(BZTMenuInput){.selection=selected};
 wr(b,0xff06d8,(uint16_t)(rd(b,0xff06d8)-1));
 if(rd(b,0xff002e)&0xff60)wr(b,0xff06d8,900);
 unsigned cur=b->read8(b->context,0xff002e),prev=b->read8(b->context,0xff0032);
 for(unsigned k=0;k<2;k++){
  unsigned move=0;
  if(cur&(1u<<k)){
   if(!(prev&(1u<<k)))move=1;
   else{uint8_t v=b->read8(b->context,repeat+k);if(v==0||v>=128)b->write8(b->context,repeat+k,20);else if(--v==0){b->write8(b->context,repeat+k,8);move=1;}else b->write8(b->context,repeat+k,v);}
  }else b->write8(b->context,repeat+k,0);
  if(move){selected^=1u;wr(b,sel,(uint16_t)selected);*out=(BZTMenuInput){.selection=selected,.moved=1,.sound_id=big?0x62:0x6b};return 0;}
 }
 /* A/B/C/Start edge, in native priority order. A move loops immediately. */
 if(cur&~prev&0xf0u){unsigned start=big?!selected:selected;wr(b,0xff0874,start?1:2);if(start)wr(b,0xff06dc,0);out->confirmed=1;}
 return 0;
}
/* $21FC2/$1C576: one four-word SAT record at the original command in
 * $FF06F4. $23CDC/$5576E computes Y from the menu selection. */
int bzt_menu_draw_cursor(const ZTBus*b,unsigned selection){
 if(!bus_ok(b)||!b->read32||selection>1)return -1;
 b->write32(b->context,CTRL,b->read32(b->context,0xff06f4));
 wr(b,DATA,(uint16_t)(0xf4+16*selection));wr(b,DATA,0x400);wr(b,DATA,0xa4ae);wr(b,DATA,0x128);return 0;
}
static uint32_t vram_cmd(unsigned a){return ((0x4000u|(a&0x3fffu))<<16)|(a>>14);}
/* $7B552/$64FAA, literal build/Start/Options text; two tile rows, 128-byte
 * pitch, ROM lookup uses four bytes per character. Bounds are host guards. */
static int text(const uint8_t*r,size_t n,const ZTBus*b,unsigned glyph,unsigned at,unsigned vram){
 for(unsigned row=0;row<2;row++){
  b->write32(b->context,CTRL,vram_cmd(vram+128*row));
  unsigned i;for(i=0;i<40&&at+i<n;i++){
   unsigned c=r[at+i];if(!c)break;if(c<32||c>127)return -2;
   unsigned a=glyph+4*(c-32)+2*row;if(a+2>n)return -2;wr(b,DATA,(uint16_t)(r[a]*256u+r[a+1]));
  }if(i==40||at+i>=n)return -2;
 }return 0;
}
int bzt_menu_draw_choices(const BZTProfile*p,const uint8_t*r,size_t n,const ZTBus*b,unsigned selection){
 if(!ok(p)||!r||n!=p->size||!bus_ok(b)||!b->read32||selection>1)return -1;
 int big=p->revision==BZT_PROTOTYPE_3M;unsigned glyph=big?0x7bc44:0x6569c,at=big?0x23cf6:0x5578a;
 if(bzt_menu_draw_cursor(b,selection))return -1;
 static const unsigned offsets[]={0,15,21},dest[]={0xc5aa,0xc730,0xc830};
 for(unsigned i=0;i<3;i++){int rc=text(r,n,b,glyph,at+offsets[i],dest[i]);if(rc)return rc;}
 return 0;
}
/* July configuration screen $81F06..$8220E. Only this authenticated
 * profile is enabled. All labels and glyphs come from its ROM. */
static int option_text(const uint8_t*r,size_t n,const ZTBus*b,const uint8_t*str,unsigned len,unsigned dest){
 for(unsigned row=0;row<2;row++){
  b->write32(b->context,CTRL,vram_cmd(dest+128*row));
  for(unsigned i=0;i<len&&str[i];i++){
   unsigned c=str[i];if(c<32||c>127)return -1;
   unsigned a=0x7bc44+4*(c-32)+2*row;if(a+2>n)return -1;
   wr(b,DATA,(uint16_t)(r[a]*256u+r[a+1]));
  }
 }return 0;
}
static int option_label(const uint8_t*r,size_t n,const ZTBus*b,unsigned off,unsigned dest){
 if(off+40>n)return -1;
 return option_text(r,n,b,r+off,40,dest);
}
int bzt_options_draw(const BZTProfile*p,const uint8_t*r,size_t n,const ZTBus*b){
 if(!ok(p)||p->revision!=BZT_PROTOTYPE_3M||!r||n!=p->size||!bus_ok(b)||!b->read32||!b->read8||!b->write8)return -1;
 unsigned sel=rd(b,0xff2a4c),sound=rd(b,0xff2a4e);if(sel>5||sound>153)return -1;
 b->write32(b->context,CTRL,b->read32(b->context,0xff06f4));
 wr(b,DATA,(uint16_t)(0xb4+16*(sel+(sel==5))));wr(b,DATA,0x0400);wr(b,DATA,0x84ae);wr(b,DATA,0xb8);
 static const unsigned labels[]={0x82210,0x8221a,0x82223,0x8222a,0x82231,0x82266};
 static const unsigned dest[]={0xc314,0xc414,0xc514,0xc614,0xc714,0xc914};
 for(unsigned i=0;i<6;i++)if(option_label(r,n,b,labels[i],dest[i]))return -1;
 uint8_t pass[9];for(unsigned i=0;i<9;i++)pass[i]=b->read8(b->context,0xff000a+i);
 if(option_text(r,n,b,pass,9,0xc328))return -1;
 if(option_label(r,n,b,rd(b,0xff0016)?0x8224e:0x8223d,0xc426))return -1;
 unsigned flags=rd(b,0xff0014);
 if(option_label(r,n,b,(flags&1)?0x82262:0x8225e,0xc522)||option_label(r,n,b,(flags&2)?0x82262:0x8225e,0xc622))return -1;
 uint8_t digits[]={r[0x8226c+(sound>>4)],r[0x8226c+(sound&15)],0};
 for(unsigned i=0;i<3;i++)b->write8(b->context,0xff1024+i,digits[i]);
 return option_text(r,n,b,digits,2,0xc72c);
}
int bzt_options_prepare(const BZTProfile*p,const uint8_t*r,size_t n,const ZTBus*b){
 if(!ok(p)||p->revision!=BZT_PROTOTYPE_3M||!r||n!=p->size||!bus_ok(b)||!b->read32||!b->read8||!b->write8)return -1;
 b->write32(b->context,CTRL,0xc0000000);for(unsigned i=0;i<64;i++)wr(b,DATA,0);
 b->write32(b->context,CTRL,0x40000000);for(unsigned i=0;i<32768;i++)wr(b,DATA,0);
 static const uint16_t mode[]={0x8004,0x8164,0x8230,0x8330,0x8407,0x855c,0x8700,0x8a00};
 for(unsigned i=0;i<sizeof mode/sizeof *mode;i++)wr(b,CTRL,mode[i]);
 wr(b,CTRL,rd(b,0xff2c66)==0x2100?0x8b08:0x8b00);
 static const uint16_t tail[]={0x8c81,0x8d2f,0x8f02,0x9011,0x9100,0x9200};
 for(unsigned i=0;i<sizeof tail/sizeof *tail;i++)wr(b,CTRL,tail[i]);
 b->write32(b->context,0xff06f4,0x78000002);rom_group(b,0,r+0x836dc);rom_group(b,3,r+0x227d2);
 b->write32(b->context,CTRL,0x55c00002);for(unsigned i=0;i<32;i++)wr(b,DATA,(uint16_t)(r[0x8367c+2*i]*256u+r[0x8367d+2*i]));
 BZTGraphicsResult g;if(bzt_frontend_font(p,r,n,b,1,&g))return -1;
 wr(b,0xff2a4c,5);wr(b,0xff2a4e,0);wr(b,0xff1056,0);
 return bzt_options_draw(p,r,n,b);
}
/* Original signed repeat bytes, movement immediately loops. */
static int option_repeat(const ZTBus*b,unsigned cur,unsigned prev,unsigned bit,unsigned address){
 if(!(cur&bit)){b->write8(b->context,address,0);return 0;}
 if(!(prev&bit))return 1;
 unsigned v=b->read8(b->context,address);
 if(!v||v>=128){b->write8(b->context,address,20);return 0;}
 if(!--v){b->write8(b->context,address,8);return 1;}
 b->write8(b->context,address,(uint8_t)v);return 0;
}
int bzt_options_tick(const BZTProfile*p,const ZTBus*b,BZTOptionsEvent*e){
 if(!ok(p)||p->revision!=BZT_PROTOTYPE_3M||!bus_ok(b)||!b->read8||!b->write8||!e)return -1;
 *e=(BZTOptionsEvent){0};unsigned sel=rd(b,0xff2a4c),sound=rd(b,0xff2a4e);if(sel>5||sound>153)return -1;
 unsigned cur=b->read8(b->context,0xff002e),prev=b->read8(b->context,0xff0032),edge=cur&~prev;
 if(option_repeat(b,cur,prev,1,0xff1058)){wr(b,0xff2a4c,(sel+5)%6);e->redraw=e->click=1;return 0;}
 if(option_repeat(b,cur,prev,2,0xff1059)){wr(b,0xff2a4c,(sel+1)%6);e->redraw=e->click=1;return 0;}
 if(edge&0x70){if(sel==4){e->test_sound=1;return 0;}if(sel==5){e->exit=1;return 0;}if(sel<4){e->click=1;e->redraw=1;if(!sel)e->password=1;else if(sel==1)wr(b,0xff0016,rd(b,0xff0016)==1?0:1);else {unsigned mask=1u<<(sel-2),v=rd(b,0xff0014);wr(b,0xff0014,v^mask);if(sel==2)e->music=(v&1)?-1:1;}return 0;}}
 if(sel==4){
  if(option_repeat(b,cur,prev,4,0xff1057)){wr(b,0xff2a4e,sound?sound-1:153);e->redraw=e->click=1;return 0;}
  if(option_repeat(b,cur,prev,8,0xff1056)){wr(b,0xff2a4e,sound==153?0:sound+1);e->redraw=e->click=1;return 0;}
 }
 if(sel==5&&(edge&0x80))e->exit=1;
 return 0;
}

/* July $29F62..$2A1E0: ordinary password unpacking and checksum.
 * Special strings and the successful decode suffix are explicit boundaries. */
int bzt_july_password_prefix(const BZTProfile*p,const uint8_t*r,size_t n,const ZTBus*b,uint32_t*next){
 if(!ok(p)||p->revision!=BZT_PROTOTYPE_3M||!r||n!=p->size||!bus_ok(b)||!b->read8||!b->write8||!next)return -1;
 uint8_t s[9];for(unsigned i=0;i<9;i++)s[i]=b->read8(b->context,0xff000a+i);
 static const char *special[]={"Highrise!","Basement!","Boxing!!!"};
 for(unsigned k=0;k<3;k++){unsigned i=0;while(i<9&&s[i]==(uint8_t)special[k][i])i++;if(i==9){*next=0x29f62;return 1;}}
 uint32_t packed=0xff2c52,decoded=0xff2c48;
 for(unsigned i=0;i<9;i++){
  unsigned v=45;for(unsigned j=0;j<64;j++)if(s[i]==r[0x29ad8+j]){v=j;break;}
  for(unsigned k=0;k<6;k++){unsigned bit=i*6+k,a=packed+bit/8,mask=1u<<(bit%8);uint8_t old=b->read8(b->context,a);b->write8(b->context,a,(uint8_t)((old&~mask)|(((v>>k)&1u)?mask:0)));}
 }
 uint32_t key=0x56ca2d69u;
 for(unsigned i=0;i<7;i++){b->write8(b->context,packed+i,(uint8_t)(b->read8(b->context,packed+i)^key));key=(key>>7)|(key<<25);key=(key>>16)|(key<<16);}
 /* The 56-iteration original table runs two bytes into the next opcode.
  * Keep the resulting adjacent RAM reads rather than inventing padding. */
 for(unsigned i=0;i<56;i++){unsigned bit=r[0x29b18+i],v=(b->read8(b->context,packed+bit/8)>>(bit%8))&1u,a=decoded+i/8,mask=1u<<(i%8);b->write8(b->context,a,(uint8_t)((b->read8(b->context,a)&~mask)|(v?mask:0)));}
 unsigned sum=0;for(unsigned i=0;i<5;i++)sum+=b->read8(b->context,decoded+i);
 unsigned v=b->read8(b->context,decoded+5);sum+=v&63u;unsigned expected=(v>>6)|((b->read8(b->context,decoded+6)&63u)<<2);
 *next=(sum&255u)==expected?0x2a1e2:0x2a1dc;return (sum&255u)==expected?1:0;
}
static unsigned rom16(const uint8_t*r,unsigned a){return r[a]*256u+r[a+1];}
static unsigned rom32(const uint8_t*r,unsigned a){return (rom16(r,a)<<16)|rom16(r,a+2);}
static void copy_words(const ZTBus*b,const uint8_t*r,unsigned src,unsigned dest,unsigned words){b->write32(b->context,CTRL,vram_cmd(dest));for(unsigned i=0;i<words;i++)wr(b,DATA,(uint16_t)rom16(r,src+2*i));}
/* $7B216, $21E4A/$21E5C: the two 256-line panels share six SAT entries. */
int bzt_july_character_scroll(const ZTBus*b,unsigned scroll){
 if(!bus_ok(b))return -1;
 wr(b,0xff2a4e,(uint16_t)scroll);
 b->write32(b->context,CTRL,0x40020010);wr(b,DATA,(uint16_t)scroll);
 b->write32(b->context,CTRL,0x40000010);wr(b,DATA,(uint16_t)scroll);
 static const unsigned y[]={0xa8,0x110,0x1a8,0x210,0xdc,0x1dc},sl[]={0xb01,0xb02,0xb03,0xb04,0xf05,0xf00},tile[]={0xa546,0xb546,0xa546,0xb546,0xa552,0xa552};
 b->write32(b->context,CTRL,vram_cmd(0xb800));for(unsigned i=0;i<6;i++){wr(b,DATA,(uint16_t)((y[i]+511-scroll)&511));wr(b,DATA,(uint16_t)sl[i]);wr(b,DATA,(uint16_t)tile[i]);wr(b,DATA,i<4?0x1a0:0x19c);}
 return 0;
}
/* $7AF40/$7B390 and $7B3E2: native portrait map and text, fixed records. */
int bzt_july_character_panel(const BZTProfile*p,const uint8_t*r,size_t n,const ZTBus*b,unsigned sel,unsigned panel){
 if(!ok(p)||p->revision!=BZT_PROTOTYPE_3M||!r||n!=p->size||!bus_ok(b)||sel>=5||panel>=2)return -1;
 unsigned off=panel*0x1000,src=rom32(r,0x7aef0+sel*4)+32,base=rom16(r,0x7af04+sel*2),record=0x7b5e4+318*sel;
 if(src+352>n)return -1;
 wr(b,0xff105a,(uint16_t)sel);wr(b,0xff2a4c,(uint16_t)(0xe102+off));
 for(unsigned y=0;y<11;y++){b->write32(b->context,CTRL,vram_cmd(0xe102+off+128*y));for(unsigned x=0;x<16;x++)wr(b,DATA,(uint16_t)(rom16(r,src+2*(16*y+x))+base));}
 for(unsigned i=0;i<6;i++)if(option_text(r,n,b,r+record+18*i,18,0xe0a4+off+256*i))return -1;
 for(unsigned i=0;i<6;i++)if(option_text(r,n,b,r+record+108+35*i,35,0xe682+off+256*i))return -1;
 return 0;
}
int bzt_july_character_prepare(const BZTProfile*p,const uint8_t*r,size_t n,const ZTBus*b){
 if(!ok(p)||p->revision!=BZT_PROTOTYPE_3M||!r||n!=p->size||!bus_ok(b)||!b->write8)return -1;
 b->write32(b->context,CTRL,0xc0000000);for(unsigned i=0;i<64;i++)wr(b,DATA,0);
 b->write32(b->context,CTRL,0x40000000);for(unsigned i=0;i<32768;i++)wr(b,DATA,0);
 static const uint16_t mode[]={0x8004,0x8164,0x8230,0x8330,0x8407,0x855c,0x8700,0x8a00};for(unsigned i=0;i<sizeof mode/sizeof *mode;i++)wr(b,CTRL,mode[i]);
 wr(b,CTRL,rd(b,0xff2c66)==0x2100?0x8b08:0x8b00);
 static const uint16_t tail[]={0x8c81,0x8d2f,0x8f02,0x9011,0x9100,0x9200};for(unsigned i=0;i<sizeof tail/sizeof *tail;i++)wr(b,CTRL,tail[i]);
 b->write32(b->context,0xff06f4,0x78000002);
 static const unsigned pal[]={0x7bdd0,0x7c920,0x7f420,0x7bdb0},portraits[]={0x1546d0,0x155d10,0x157350,0x1589b0,0x15a010};
 for(unsigned i=0;i<4;i++)for(unsigned j=0;j<16;j++)wr(b,0xff0778+i*32+j*2,(uint16_t)rom16(r,pal[i]+2*j));
 for(unsigned i=0;i<5;i++)copy_words(b,r,portraits[i],rom16(r,0x7af04+2*i)*32,172*16);
 BZTGraphicsResult g;if(bzt_frontend_font(p,r,n,b,1,&g))return -1;
 copy_words(b,r,0x7c9a0,0x7440,4320);
 for(unsigned i=0;i<12;i++)copy_words(b,r,0x7bdf0+32*rom16(r,0x7c150+2*i),(0x546+i)*32,16);
 for(unsigned i=0;i<16;i++)copy_words(b,r,0x7bdf0+32*rom16(r,0x7c1a0+2*i),(0x552+i)*32,16);
 if(bzt_july_character_scroll(b,0)||option_text(r,n,b,r+0x7bc1a,40,0xee00)||option_text(r,n,b,r+0x7bc1a,40,0xfe00))return -1;
 return bzt_july_character_panel(p,r,n,b,0,0);
}
