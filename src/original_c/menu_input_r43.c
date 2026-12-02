#include "menu_input_r43.h"
#define MB(a) ((a)&0x00FFFFFFu)
#define C(pc,a,d0,d1,d3) do{if(call(user,bus,(pc),(a),(d0),(d1),(d3)))return -3;}while(0)
static uint16_t r16(const ZTBus*b,uint32_t a){return b->read16(b->context,MB(a));}
static uint8_t r8(const ZTBus*b,uint32_t a){return b->read8(b->context,MB(a));}
static void w16(const ZTBus*b,uint32_t a,uint16_t v){b->write16(b->context,MB(a),v);}
static int edge(const ZTBus*b,unsigned bit){return !!(r8(b,0xFF002Eu)&(1u<<bit)) && !(r8(b,0xFF0032u)&(1u<<bit));}
int zt43_menu_controller(const ZTBus*bus,ZT43MenuHook call,void*user,
                         uint32_t saved_a1,unsigned max_frames){
 unsigned frame;
 uint16_t choice,ix;
 uint32_t text;
 if(!zt41_writer(bus)||!call||!max_frames)return -1;
 C(0x1F610u,0,0,0,0); C(0x1F62Cu,0,0,0,0); C(0x1F578u,0,0,0,0);
 w16(bus,0xC00004u,0x9011u);
 w16(bus,0xFF2706u,0u);
 C(0xC6520u,0,0,0,0);
 w16(bus,0xFF2704u,0xE082u);
 choice=r16(bus,0xFF1030u);
 ix=(uint16_t)((choice<<2u)&0xFFFFu);
 text=bus->read32(bus->context,MB(0xC634Eu+(int16_t)ix));
 ix=(uint16_t)(ix>>1u);
 C(0x2022u,text,r16(bus,0xFF26F6u+ix),0xE082u,0);
 C(0xC6934u,0,0,0,0);
 choice=r16(bus,0xFF1030u);
 if(r8(bus,0xFF28ECu+choice)!=1u)C(0xC6A16u,0,0,0,0);
 C(0xC69B8u,0,0,0,0);
 C(0x1F85Eu,0xFF0776u,0,4u,0);
 for(frame=0;frame<max_frames;frame++){
  C(0x1A34u,0,0,0,0);
  C(0xFFFFFFFFu,saved_a1,0,0,0);
  C(0x804u,0,0,0,0);
  if(edge(bus,0)){
   C(0xC615Au,0,0x6bu,0,0);
   choice=(uint16_t)(r16(bus,0xFF1030u)+1u);
   if(choice>=5u)choice=0;
   w16(bus,0xFF1030u,choice);
   C(0xC683Cu,0,0,0,0);
   continue;
  }
  if(edge(bus,1)){
   C(0xC615Au,0,0x6bu,0,0);
   choice=(uint16_t)(r16(bus,0xFF1030u)-1u);
   if((int16_t)choice<0)choice=4u;
   w16(bus,0xFF1030u,choice);
   C(0xC6896u,0,0,0,0);
   continue;
  }
  if(!(edge(bus,6)||edge(bus,4)||edge(bus,5)||edge(bus,7)))continue;
  choice=r16(bus,0xFF1030u);
  if(r8(bus,0xFF28ECu+choice)!=1u){
   C(0xC615Au,0,0x69u,0,0);continue;
  }
  C(0xC615Au,0,0x6bu,0,0);
  C(0x1F866u,0xFF0776u,0,4u,0);
  return 0;
 }
 return 1;
}
