#include "bzt_sound_init.h"
#include <string.h>
#define BUSREQ 0xa11100u
#define RESET 0xa11200u
#define ZRAM 0xa00000u
#define CURSOR 0xa00036u
#define RING 0xa01b40u
/* Source: $7AC28/$6466A and their direct sound helper call trees.
 * The 3 MiB variant uses absolute addresses in the driver copy, whereas
 * June uses PC-relative LEAs. Both copy exactly $188C bytes. */
typedef struct {const ZTBus *b;unsigned poll;uint16_t sr;BZTSoundWait wait;BZTSoundInitResult *s;} Init;
static void w8(Init*i,uint32_t a,uint8_t v){i->b->write8(i->b->context,a,v);}
static void w16(Init*i,uint32_t a,uint16_t v){i->b->write16(i->b->context,a,v);}
static uint8_t r8(Init*i,uint32_t a){return i->b->read8(i->b->context,a);}
static void sr(Init*i,uint16_t v){i->b->set_sr(i->b->context,v);}
static void delay(Init*i,unsigned n){i->wait(i->b->context,n);}
static int request(Init*i){w16(i,BUSREQ,0x100);i->s->requests++;for(unsigned k=0;k<i->poll;k++)if(!(r8(i,BUSREQ)&1))return 0;return -2;}
/* Original command helpers reserve/release the bus for each complete
 * command (the initializer's FF,0B and each 24-bit pointer separately). */
static int queue(Init*i,const uint8_t *v,unsigned n){sr(i,i->sr|0x700);int rc=request(i);if(!rc){unsigned c=r8(i,CURSOR);if(c>=64)rc=-4;else for(unsigned k=0;k<n;k++){w8(i,RING+c,v[k]);c=(c+1)&63;w8(i,CURSOR,(uint8_t)c);i->s->queued_bytes++;}}w16(i,BUSREQ,0);sr(i,i->sr);return rc;}
int bzt_sound_init(const BZTProfile*p,const uint8_t*r,size_t n,const ZTBus*b,uint16_t current_sr,unsigned poll,BZTSoundWait wait,BZTSoundInitResult*s){
 if(!p||p!=bzt_profile(p->revision)||!r||n!=p->size||!b||!b->read8||!b->write8||!b->write16||!b->set_sr||!poll||!wait||!s)return -1;
 const int big=p->revision==BZT_PROTOTYPE_3M;const uint32_t driver=big?0x2a470:0x5eb68,table=big?0x7aa98:0x64484,slot=big?0xff2a54:0xff29ca;
 const uint32_t ptrs_big[]={0x2bcfc,0x2c5b8,0x2c5c4,0x2e8d4},ptrs_june[]={0x603f4,0x60cb0,0x60cbc,0x6410c};const uint32_t *ptrs=big?ptrs_big:ptrs_june;
 /* Cold entry's BRA skips the alternate channel-state initialization at +12. */
 memset(s,0,sizeof *s);s->next_pc=big?0x7ac28:0x6466a;Init i={b,poll,current_sr,wait,s};
 sr(&i,current_sr|0x700);w16(&i,RESET,0x100);int rc=request(&i);if(rc){w16(&i,BUSREQ,0);sr(&i,current_sr);return rc;}
 for(unsigned k=0;k<0x188c;k++){w8(&i,ZRAM+k,r[driver+k]);s->driver_bytes++;}for(unsigned k=0x188c;k<0x2000;k++){w8(&i,ZRAM+k,0);s->zero_bytes++;}sr(&i,current_sr);
 sr(&i,current_sr|0x700);w16(&i,RESET,0);delay(&i,15);w16(&i,BUSREQ,0);w16(&i,RESET,0x100);sr(&i,current_sr);
 /* Pointer command uses raw bytes, not four independent FF commands. */
 uint8_t v=0xff;if((rc=queue(&i,&v,1)))return rc;v=0x0b;if((rc=queue(&i,&v,1)))return rc;
 for(unsigned k=0;k<4;k++){uint32_t a=ptrs[k];uint8_t bytes[3]={(uint8_t)a,(uint8_t)(a>>8),(uint8_t)(a>>16)};if((rc=queue(&i,bytes,3)))return rc;}
 /* $7AA8E/$6447A etc. Only startup commands are covered here. */
 const uint8_t ch15[]={0xff,0x1a,15,4},arg4[]={0xff,0x1c,4};
 if((rc=queue(&i,ch15,sizeof ch15))||(rc=queue(&i,arg4,sizeof arg4)))return rc;
 const uint8_t start[]={0xff,2,15,r[table+(big?274:67)]};if((rc=queue(&i,start,sizeof start)))return rc;
 /* The sixteen-iteration intervening loop only reads table bytes and
  * pushes/pops scratch arguments; it makes no sound or world writes. */
 w16(&i,slot,13);for(unsigned k=14;;k--){uint8_t cmd[]={0xff,0x1c,(uint8_t)k};if((rc=queue(&i,cmd,sizeof cmd)))return rc;if(k==13)break;}
 s->next_pc=0xa22;return 0;
}
