#include "vdp_command_queue_r40.h"
#define QUEUEPTR 0x00FF0036u
#define QUEUEBASE 0x00FF0544u
#define VDPCTRL 0x00C00004u
static int valid(const ZTBus*b){return b&&b->read16&&b->read32&&b->write16&&b->write32;}
int zt_vdp_command_enqueue_r40(const ZTBus*b,uint16_t d6,uint32_t d4,uint16_t d5){
 uint32_t p;uint16_t words[7];uint32_t i;
 if(!valid(b))return -1;
 p=b->read32(b->context,QUEUEPTR);
 if(p<QUEUEBASE||p+14u>0x00FF8000u)return -3;/* host bounds safeguard */
 words[0]=(uint16_t)(0x9300u | (d6&0xFFu));
 words[1]=(uint16_t)(0x9400u | (d6>>8u));
 d4>>=1u;
 words[2]=(uint16_t)(0x9500u | (d4&0xFFu));
 d4>>=8u;
 words[3]=(uint16_t)(0x9600u | (d4&0xFFu));
 d4>>=8u;
 words[4]=(uint16_t)(0x9700u | (d4&0x7Fu));
 words[5]=(uint16_t)((d5&0x3FFFu)+0x4000u);
 words[6]=(uint16_t)((d5>>14u)|0x0080u);
 for(i=0u;i<7u;i++)b->write16(b->context,p+i*2u,words[i]);
 b->write32(b->context,QUEUEPTR,p+14u);
 return 0;
}
int zt_vdp_command_flush_r40(const ZTBus*b,ZTVDPExternalR40 cb,void*user,
                              uint16_t old_sr,uint32_t poll_budget,uint32_t max_entries,uint32_t *flushed){
 uint32_t p=QUEUEBASE,entries=0u,polls;
 int rc=0;
 if(!valid(b)||!cb||!flushed||!poll_budget||!max_entries)return -1;
 *flushed=0u;
 if(cb(user,b,0x0C5BB6u))return -2;
 b->write16(b->context,VDPCTRL,0x8174u);
 if(b->set_sr)b->set_sr(b->context,0x2700u);
 while(b->read32(b->context,p)!=0xFFFFFFFFu){
  if(entries>=max_entries||p+14u>0x00FF8000u){rc=-3;goto done;}
  b->write32(b->context,VDPCTRL,b->read32(b->context,p));p+=4u;
  b->write32(b->context,VDPCTRL,b->read32(b->context,p));p+=4u;
  b->write32(b->context,VDPCTRL,b->read32(b->context,p));p+=4u;
  b->write16(b->context,VDPCTRL,b->read16(b->context,p));p+=2u;
  /* VDP DMA busy: read bit1 (0x0002) until released. */
  for(polls=0;polls<poll_budget;polls++){
   if(!(b->read16(b->context,VDPCTRL)&2u))break;
  }
  if(polls==poll_budget){rc=-4;goto done;}
  b->write32(b->context,VDPCTRL,0x00000020u);
  entries++;
 }
 b->write32(b->context,QUEUEPTR,QUEUEBASE);
 done:
 if(b->set_sr)b->set_sr(b->context,old_sr);
 b->write16(b->context,VDPCTRL,0x8164u);
 *flushed=entries;
 if(rc)return rc;/* Do not jump to the external continuation on a host error. */
 return cb(user,b,0x0C5BF4u)?-2:0;
}
