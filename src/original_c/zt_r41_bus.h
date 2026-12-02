#ifndef ZT_R41_BUS_H
#define ZT_R41_BUS_H
#include "reset_reference.h"
#include <stdint.h>
/* Genesis A6=$FF8000. 68000 d16 An offsets are SIGNED, 24-bit address bus. */
static inline uint32_t zt41_addr(int16_t displacement){
 return (0x00FF8000u+(int32_t)displacement)&0x00FFFFFFu;
}
static inline uint32_t zt41_addaw(uint32_t base,uint16_t word){
 return (base+(int16_t)word)&0x00FFFFFFu;
}
static inline int zt41_reader(const ZTBus*b){return b&&b->read8&&b->read16&&b->read32;}
static inline int zt41_writer(const ZTBus*b){return zt41_reader(b)&&b->write8&&b->write16&&b->write32;}
static inline uint8_t zt41_r8(const ZTBus*b,int16_t d){return b->read8(b->context,zt41_addr(d));}
static inline uint16_t zt41_r16(const ZTBus*b,int16_t d){return b->read16(b->context,zt41_addr(d));}
static inline uint32_t zt41_r32(const ZTBus*b,int16_t d){return b->read32(b->context,zt41_addr(d));}
static inline void zt41_w8(const ZTBus*b,int16_t d,uint8_t v){b->write8(b->context,zt41_addr(d),v);}
static inline void zt41_w16(const ZTBus*b,int16_t d,uint16_t v){b->write16(b->context,zt41_addr(d),v);}
static inline void zt41_w32(const ZTBus*b,int16_t d,uint32_t v){b->write32(b->context,zt41_addr(d),v);}
/* Callback external to an isolated routine; may mutate registers and bus state. */
typedef int (*ZT41Call)(void *user,const ZTBus*b,uint32_t target_pc,uint32_t *a0,uint32_t *a2);
static inline int zt41_call(ZT41Call f,void*user,const ZTBus*b,uint32_t pc,uint32_t*a0,uint32_t*a2){
 return f?f(user,b,pc,a0,a2):-5;
}
#endif
