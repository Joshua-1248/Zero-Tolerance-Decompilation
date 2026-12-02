#include "bzt_sound_dispatch.h"
#include <string.h>
#define REQ 0xa11100u
#define CUR 0xa00036u
#define RING 0xa01b40u
/* Backport of retail audio_dispatch_r38 control flow, with Beyond's relocated
 * RAM/table operands and native command helper byte sequences. */
unsigned bzt_sound_descriptor_count(const BZTProfile*p){
 if(!p||p!=bzt_profile(p->revision))return 0;
 return p->revision==BZT_PROTOTYPE_3M?133u:162u;
}
typedef struct {const ZTBus*b;uint16_t sr;unsigned poll;BZTSoundDispatchResult*out;} Q;
static int send(Q*q,unsigned op,unsigned n,uint8_t a,uint8_t d){
 const ZTBus*b=q->b;void*c=b->context;uint8_t v[]={255,(uint8_t)op,a,d};
 b->set_sr(c,q->sr|0x700u);b->write16(c,REQ,256);q->out->requests++;
 int rc=-2;for(unsigned k=0;k<q->poll;k++)if(!(b->read8(c,REQ)&1u)){rc=0;break;}
 if(!rc){unsigned pos=b->read8(c,CUR);if(pos>=64)rc=-4;else for(unsigned k=0;k<2+n;k++){b->write8(c,RING+pos,v[k]);pos=(pos+1)&63u;b->write8(c,CUR,(uint8_t)pos);q->out->queued_bytes++;}}
 b->write16(c,REQ,0);b->set_sr(c,q->sr);return rc;
}
static int run(const BZTProfile*p,const uint8_t*r,size_t n,const ZTBus*b,uint16_t sr,unsigned poll,uint16_t id,int flush,BZTSoundDispatchResult*out){
 unsigned count=bzt_sound_descriptor_count(p);if(!count||!r||n!=p->size||!b||!b->read8||!b->read16||!b->read32||!b->write8||!b->write16||!b->write32||!b->set_sr||!poll||!out)return -1;
 memset(out,0,sizeof *out);void*c=b->context;int big=p->revision==BZT_PROTOTYPE_3M;
 uint32_t pending=big?0xff2a52:0xff29c8, slot=pending+2, table=big?0x7aa98:0x64484;
 if(flush)id=b->read16(c,pending);
 if((id&255u)>=count)return -3;
 b->write16(c,pending,flush?0:id);
 const uint8_t*d=r+table+3*(id&255u);unsigned cls=d[0],a=d[1],x=d[2];out->sound_class=(uint8_t)cls;out->first=(uint8_t)a;out->second=(uint8_t)x;
 Q q={b,sr,poll,out};int rc;
 /* Flush's classes 1/2 branch directly to the restored A6/RTS. */
 if(flush)return cls==1||cls==2?0:send(&q,0x12,1,(uint8_t)a,0);
 switch(cls){
 case 0:
  if(!(b->read16(c,0xff0014)&1u))return 0;
  if((rc=send(&q,5,1,(uint8_t)x,0)))return rc;
  return send(&q,0x10,1,(uint8_t)a,0);
 case 1:{
  if(!(b->read16(c,0xff0014)&4u))return 0;
  unsigned ch=b->read16(c,slot)==13?13:14;uint32_t prev=slot+(ch==13?2:6);
  uint32_t last=b->read32(c,prev);
  if(!(last&0x80000000u))if((rc=send(&q,1,2,(uint8_t)ch,(uint8_t)last)))return rc;
  b->write32(c,prev,x);
  if((rc=send(&q,2,2,(uint8_t)ch,(uint8_t)a)))return rc;
  if((rc=send(&q,0,2,(uint8_t)ch,(uint8_t)x)))return rc;
  uint16_t idx=b->read16(c,slot);b->write16(c,slot,idx>=14?13:(uint16_t)(idx+1));return 0;
 }
 case 2:if(!(b->read16(c,0xff0014)&8u)||b->read16(c,slot+12)||b->read16(c,slot+14))return 0;break;
 case 3:if(b->read16(c,slot+14))return 0;break;
 default:return 0;
 }
 if((rc=send(&q,0x1a,2,15,(uint8_t)x)))return rc;
 return send(&q,0,2,15,(uint8_t)a);
}
int bzt_sound_dispatch(const BZTProfile*p,const uint8_t*r,size_t n,const ZTBus*b,uint16_t sr,unsigned poll,uint16_t id,BZTSoundDispatchResult*out){return run(p,r,n,b,sr,poll,id,0,out);}
int bzt_sound_flush(const BZTProfile*p,const uint8_t*r,size_t n,const ZTBus*b,uint16_t sr,unsigned poll,BZTSoundDispatchResult*out){return run(p,r,n,b,sr,poll,0,1,out);}

/* $7A990 queues FF 16, no arguments. */
int bzt_sound_stop_all_july(const BZTProfile*p,const ZTBus*b,uint16_t sr,unsigned poll,BZTSoundDispatchResult*out){
 if(p!=bzt_profile(BZT_PROTOTYPE_3M)||!b||!b->read8||!b->write8||!b->write16||!b->set_sr||!out||!poll)return -1;
 memset(out,0,sizeof *out);Q q={b,sr,poll,out};return send(&q,0x16,0,0,0);
}
