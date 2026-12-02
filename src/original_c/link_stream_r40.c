#include "link_stream_r40.h"
#define RAMBASE 0x00FF0000u
int zt_link_stream_step_r40(const ZTBus *bus,ZTLinkSampleR40 sample,void *user){
 uint16_t mode,count;uint32_t cursor;uint8_t value;
 if(!bus||!sample||!bus->read8||!bus->read16||!bus->read32||
    !bus->write8||!bus->write16||!bus->write32)return -1;
 mode=bus->read16(bus->context,RAMBASE+0x06DCu);
 if(mode==0u){return sample(user,bus,0x00000804u);}
 count=(uint16_t)(bus->read16(bus->context,RAMBASE+0x06DAu)-1u);
 bus->write16(bus->context,RAMBASE+0x06DAu,count);
 if(count==0u)bus->write16(bus->context,RAMBASE+0x2722u,1u);
 if(sample(user,bus,0x00000804u))return -2;
 cursor=bus->read32(bus->context,RAMBASE+0x06DEu);
 if(mode==1u){
  value=bus->read8(bus->context,RAMBASE+0x002Eu);
  if(value&0x80u){
   bus->write16(bus->context,RAMBASE+0x2722u,1u);
   bus->write16(bus->context,RAMBASE+0x06DCu,3u);
  }
  bus->write8(bus->context,RAMBASE+0x002Eu,bus->read8(bus->context,cursor));
 }else{
  bus->write8(bus->context,cursor,bus->read8(bus->context,RAMBASE+0x002Eu));
 }
 bus->write32(bus->context,RAMBASE+0x06DEu,(cursor+1u)&0xFFFFFFu);
 return 0;
}
