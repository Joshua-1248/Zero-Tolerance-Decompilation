#define _POSIX_C_SOURCE 200809L
#include "bzt_frontend_runtime.h"
#include "bzt_automap_markers_r534.h"
#include "bzt_video_transfer_r535.h"
#include "bzt_game_entry_r536.h"
#include "bzt_game_frame_r537.h"
#include "bzt_player_r539.h"
#include "bzt_game_motion_r540.h"
#include "bzt_mixed_scheduler_r566.h"
#include "bzt_weapon_r546.h"
#include "native_quick_kick_r291.h"
#include "native_window3d_r176.h"
#include "native_destripe_r265.h"
#include "native_dedither_flash_r491.h"
#include "bzt_frontend_graphics.h"
#include "bzt_sound_dispatch.h"
#include "bzt_startup.h"
#include "bzt_audio.h"
#include "bzt_renderer_setup.h"
#include "bzt_automap_r531.h"
#include "boot_stage2.h"
#include "item_inventory_r24.h"
#include <openssl/evp.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <math.h>
#include <openssl/sha.h>
static uint8_t rd8(void *o,uint32_t a){
 BZTFrontend *f=o;a&=0xffffffu;
 if(a>=0xff0000u)return f->ram[a&65535u];
 if(a>=0xa00000u&&a<0xa02000u){if(!f->held)f->unknown_io++;return f->zram[a&8191u];}
 if(a==0xa11100u)return f->held?0:1;
 if(a>=0xa10000u&&a<0xa10010u){if(a==0xa10003u)return f->io[3]==0x40?0x7f:0x33;return f->io[a&15];}
 if(a<f->size)return f->rom[a];
 f->unknown_io++;return 0xff;
}
static uint16_t rd16(void *o,uint32_t a){BZTFrontend *f=o;a&=0xffffffu;
 if(a==0xc00008u)return (uint16_t)(f->hv_reads++*1037u+0x8877u); /* seed fixture, not clocked HV */
 if(a==0xc00004u)return zt_native_menu_vdp_status_read(&f->vdp);
 if(a==0xc00000u||a==0xc00002u)return zt_native_menu_vdp_data_read(&f->vdp);
 return (uint16_t)((uint16_t)rd8(o,a)<<8|rd8(o,a+1));
}
static uint32_t rd32(void *o,uint32_t a){uint32_t hi=rd16(o,a);return hi<<16|rd16(o,a+2);}
static void wr8(void *o,uint32_t a,uint8_t v){BZTFrontend*f=o;a&=0xffffffu;
 if(a>=0xff0000u)f->ram[a&65535u]=v;
 else if(a>=0xa00000u&&a<0xa02000u){if(!f->held)f->unknown_io++;f->zram[a&8191u]=v;}
 else if(a>=0xa10000u&&a<0xa10010u)f->io[a&15]=v;
 else f->unknown_io++;
}
static void wr16(void *o,uint32_t a,uint16_t v){BZTFrontend*f=o;a&=0xffffffu;
 if(a==0xa11100u){f->held=(v&0x100)!=0;return;}
 if(a==0xa11200u){f->reset=(v&0x100)==0;return;}
 if(a==0xc00004u){zt_native_menu_vdp_control(&f->vdp,v);return;}
 if(a==0xc00000u){zt_native_menu_vdp_data_write(&f->vdp,v);return;}
 wr8(o,a,(uint8_t)(v>>8));wr8(o,a+1,(uint8_t)v);
}
static void wr32(void *o,uint32_t a,uint32_t v){if(a==0xc00000u||a==0xc00004u){zt_native_menu_vdp_write32(&((BZTFrontend*)o)->vdp,a,v);return;}wr16(o,a,(uint16_t)(v>>16));wr16(o,a+2,(uint16_t)v);}
static void automap_io(ZTCpu*c,uint32_t a,uint32_t v,unsigned n){
 if(n!=2||(a!=0xc00000u&&a!=0xc00004u&&a!=0xc00006u)){FAULT(c,c->last_pc,a);return;}
 wr16(c->user,a==0xc00006u?0xc00004u:a,(uint16_t)v);
}
/* Untimed native frontend bus, using the existing shared VDP DMA model. */
static void video_io(ZTCpu*c,uint32_t a,uint32_t v,unsigned n){
 BZTFrontend*f=c->user;
 if(n==2&&(a==0xc00000u||a==0xc00002u))wr16(f,0xc00000u,(uint16_t)v);
 else if(n==2&&(a==0xc00004u||a==0xc00006u)){
  wr16(f,0xc00004u,(uint16_t)v);
  if(f->vdp.dma_68k_pending&&zt_native_menu_vdp_dma_68k(&f->vdp,rd16,f))FAULT(c,c->last_pc,a);
 }else if(n==2&&a==0xa11100u)wr16(f,a,(uint16_t)v);
 else if(n==1&&a==0xa01b20u)wr8(f,a,(uint8_t)v);
 else FAULT(c,c->last_pc,a);
}
static uint32_t video_read(ZTCpu*c,uint32_t a,unsigned n){
 if(n==1&&(a==0xa11100u||a==0xa01b21u))return rd8(c->user,a);
 FAULT(c,c->last_pc,a);return 0;
}
static void sr(void *o,uint16_t v){((BZTFrontend*)o)->sr=v;}
static void wait_init(void *o,unsigned n){(void)o;(void)n;} /* original bounded reset wait, no cycle claim */
static void ym(void*o,int64_t t,unsigned port,uint8_t v){BZTFrontend*f=o;zt_audio_ym_timer_write(&f->audio,t*15,port,v);zt_audio_ym_event(&f->audio,t*15,port,v);}
static uint8_t yr(void*o,int64_t t,unsigned port){(void)port;return zt_audio_ym_status(&((BZTFrontend*)o)->audio,t*15);}
static void psg(void*o,int64_t t,uint8_t v){zt_audio_psg_event(&((BZTFrontend*)o)->audio,t*15,v);}
static uint8_t cart(void*o,uint32_t a){BZTFrontend*f=o;a&=0xffffffu;if(a<f->size)return f->rom[a];if(a>=0xff0000u)return f->ram[a&65535u];return 0xff;}
static void cart_write(void*o,uint32_t a,uint8_t v){BZTFrontend*f=o;if((a&0xffffffu)>=0xff0000u)f->ram[a&65535u]=v;}
static int play(BZTFrontend*f,unsigned id,int transient){
 BZTSoundDispatchResult d;unsigned a=0xff2a52;uint16_t pending=rd16(f,a);
 int rc=bzt_sound_dispatch(f->profile,f->rom,f->size,&f->bus,f->sr,64,(uint16_t)id,&d);
 if(transient)wr16(f,a,pending);
 if(!rc)f->commands+=d.queued_bytes;
 return rc;
}
static int stop_all(BZTFrontend*f){BZTSoundDispatchResult d;int rc=bzt_sound_stop_all_july(f->profile,&f->bus,f->sr,64,&d);if(!rc)f->commands+=d.queued_bytes;return rc;}
static int begin_menu(BZTFrontend*f){
 BZTGraphicsResult g;uint32_t pc;
 if(f->profile->revision==BZT_PROTOTYPE_3M&&rd16(f,0xff2a52)!=0x41&&play(f,0x41,0))return -1;
 if(bzt_frontend_menu_prepare(f->profile,f->rom,f->size,&f->bus,&g,&pc)||bzt_fade_begin(f->profile,f->rom,f->size,&f->bus,0xff0778,64,4,0,&f->fade)||f->unknown_io)return -1;
 f->phase=BZT_MENU_FADE;f->release_gate=1;f->selection=0;return 0;
}
static int start_july(BZTFrontend*f){
 wr16(f,0xff2c5c,rd16(f,0xff0016));wr8(f,0xff2c47,0);
 int decoded=bzt_july_password_prefix(f->profile,f->rom,f->size,&f->bus,&f->next_pc);
 if(decoded<0)return -1;
 if(decoded){f->phase=BZT_MENU_PARENT;return 0;}
 BZTSoundDispatchResult d;if(bzt_sound_flush(f->profile,f->rom,f->size,&f->bus,f->sr,64,&d))return -1;f->commands+=d.queued_bytes;
 if(rd16(f,0xff2c5c)){f->next_pc=0x2245a;f->phase=BZT_MENU_PARENT;return 0;}
 /* $DD2 region zero, $7F4FC is RTS. $C08 VDP register initialization. */
 unsigned at=rd16(f,0xff2c66)==0x2100?0x217a:0x2154;
 for(unsigned i=0;i<19;i++)wr16(f,0xc00004,rd16(f,at+2*i));
 wr32(f,0xc00004,0x78000002);wr32(f,0xc00000,0);wr32(f,0xc00000,0);
 wr32(f,0xc00004,0x7c000002);wr32(f,0xc00000,0);wr32(f,0xc00004,0x40000010);wr32(f,0xc00000,0);
 /* $FD0..$103A cold roster, original repeat password decode. */
 wr8(f,0xff2a7c,0);wr8(f,0xff2c46,0);wr8(f,0xff2c45,100);
 for(unsigned i=0;i<5;i++)wr8(f,0xff2c36+i,1);
 for(unsigned i=0;i<10;i++)wr8(f,0xff2c3b+i,0);
 decoded=bzt_july_password_prefix(f->profile,f->rom,f->size,&f->bus,&f->next_pc);if(decoded<0)return -1;if(decoded){f->phase=BZT_MENU_PARENT;return 0;}
 wr8(f,0xff2c46,rd8(f,0xff2c47));wr16(f,0xff105a,0);
 if(bzt_july_character_prepare(f->profile,f->rom,f->size,&f->bus)||bzt_fade_begin(f->profile,f->rom,f->size,&f->bus,0xff0778,64,4,0,&f->fade))return -1;
 f->next_pc=0x7afae;f->phase=BZT_CHARACTER_FADE;f->selection=0;f->release_gate=1;return 0;
}
/* $11C78 cold acquisition path, restricted to the five $FA8 records.
 * The existing-slot/overflow and runtime pickup paths are deliberately
 * not exposed until their other branches are reconstructed. */
static uint32_t vram_write_command(unsigned addr){return ((uint32_t)(0x4000u|(addr&0x3fffu))<<16)|(addr>>14);}
/* $E1E2: the same health digit writer is used at startup and at the
 * damage callback. The original displays max(health-1,0). */
static void health_digits_july(BZTFrontend*f){
 wr32(f,0xc00004,0x04ca0003);unsigned health_tile=rd16(f,0xc00000)&0x7ff;
 wr32(f,0xc00004,vram_write_command(health_tile*32));
 int hp=(int16_t)rd16(f,0xff0df2);if(hp<0)hp=0;if(hp>100)hp=100;wr16(f,0xff0df2,(uint16_t)hp);
 unsigned number=hp?hp-1:0;uint32_t c=number>80?0x77777777u:number>60?0x76767676u:number>40?0x66666666u:number>20?0x65656565u:0x55555555u;
 uint32_t rotated=(c>>4)|(c<<28);unsigned digits[2]={number/10,number%10};
 for(unsigned d=0;d<2;d++)for(unsigned i=0;i<8;i++)wr32(f,0xc00000,rd32(f,0x1641e0+32*digits[d]+4*i)|(i&1?rotated:c));
 }
/* A completed-frame callback adapter for a validated single-player hit.
 * No AI activation is implied. The scheduler still guards its remaining
 * attack branches until all side effects can be committed in order. */
int bzt_frontend_player_damage(BZTFrontend*f,unsigned distance,int16_t dx,int16_t dy,int no_knockback){
 if(!bzt_frontend_can_resume(f)||rd16(f,0xff0002u)||rd16(f,0xff2c5cu)||rd16(f,0xffac5cu)||f->unknown_io)return -2;
 ZTCpu c={0};c.ram=f->ram;c.rom=f->rom;c.rom_len=(uint32_t)f->size;
 BZTPlayerDamage568 p;int rc=bzt_r568_damage_plan(&c,distance,dx,dy,&f->cheats,no_knockback,&p);if(rc)return rc;
 unsigned n=rd16(f,0xff0910u);if(p.message&&n>16)return -2;
 bzt_r568_damage_ram(&c,&p);
 if(p.message&&n<16){wr32(f,0xff08d0u+4u*n,p.message);wr16(f,0xff0910u,n+1u);}
 if(p.display_callback==0xe1e2u)health_digits_july(f);
 else if(p.display_callback==0x11b0cu){
  /* The July vest callback sets the original VDP address then returns;
   * its ordinary branch contains no digit data writes. Preserve that. */
  wr32(f,0xc00004u,vram_write_command(0x93e0u+7u*512u+(p.vest_depleted?0u:0x68u)));
 }
 return f->unknown_io?-1:0;
}
static int cold_icon_july(BZTFrontend*f,unsigned slot,unsigned item,unsigned amount){
 if(slot>=5||item>14)return -1;
 if(!item){wr32(f,0xc00004,vram_write_command(0x93e0+512*slot));for(unsigned i=0;i<128;i++)wr32(f,0xc00000,0);return 0;}
 if(!amount)return -1;
 /* $1175E -> $20944: 26 longwords, 6 digit pairs,
  * then 96 longwords after skipping the placeholder digit graphics. */
 unsigned src=rd32(f,0x117ac+4*(item-1));if(src+512>f->size)return -1;
 wr32(f,0xc00004,vram_write_command(0x93e0+512*slot));
 for(unsigned i=0;i<26;i++)wr32(f,0xc00000,rd32(f,src+4*i));
 unsigned count=((amount-1)>>8)+1,ones=count%10,tens=count/10;
 unsigned digit=0x164148+24*(ones/2)+2*(ones&1),ten=0x164148+24*(tens/2)+2*(tens&1);
 for(unsigned i=0;i<6;i++){wr16(f,0xc00000,count<10?0:rd16(f,ten+4*i));wr16(f,0xc00000,rd16(f,digit+4*i));}
 for(unsigned i=0;i<96;i++)wr32(f,0xc00000,rd32(f,src+128+4*i));
 return 0;
}
/* $11EA6/$11ED2: fixed scanner and vest records, not carousel slots.
 * Receiving another copy replaces the charge and enables the override if
 * inactive. No ordinary slot count or pickup statistics are changed. */
static int special_grant_july(BZTFrontend*f,unsigned item,unsigned amount){
 if((item!=1&&item!=3)||!amount||rd16(f,0xff0002u))return -1;
 unsigned slot=item==1?6:7,over=item==1?0x1098:0x109a;
 unsigned old=rd16(f,0xff1060u+4*slot),index=rd16(f,0xff0000u+over);
 if((old&&old!=item)||(index!=slot&&index!=65535u)||(index==slot&&old!=item))return -1;
 wr16(f,0xff1062u+4*slot,(uint16_t)amount);
 if(index==65535u){wr16(f,0xff1060u+4*slot,(uint16_t)item);wr16(f,0xff0000u+over,(uint16_t)slot);}
 return 0;
}
static int cold_grant_july(BZTFrontend*f,unsigned item,unsigned amount){
 if(!amount||rd16(f,0xff0002))return -1;
 wr16(f,0xff105e,(uint16_t)amount);
 if(item==1||item==3)return special_grant_july(f,item,amount);
 if(item!=2&&item!=8&&item!=12)return -1;
 unsigned slot=0;while(slot<5&&rd16(f,0xff1060+4*slot))slot++;
 if(slot>=5||rd8(f,0xff1085)!=slot)return -1;
 wr8(f,0xff1085,(uint8_t)(slot+1));
 wr16(f,0xff1060+4*slot,(uint16_t)item);wr16(f,0xff1062+4*slot,(uint16_t)amount);
 if(cold_icon_july(f,slot,item,amount))return -1;
 /* $128D6: current slot type to $1087; $11E50: item animation byte. */
 unsigned active=rd8(f,0xff1080);if(active>=5)return -1;
 unsigned active_item=rd16(f,0xff1060+4*active);if(active_item>=20)return -1;
 wr8(f,0xff1087,rd8(f,0x128f0+active_item));wr8(f,0xff1088+slot,3);
 return 0;
}
static int cold_equipment_july(BZTFrontend*f){
 unsigned sel=rd16(f,0xff105a);if(sel>=5||rd16(f,0xff2c5c))return -1;
 /* $F3E: region 1 floor 15 skips equipment; only cold region 0 is enabled. */
 unsigned at=0xfa8+8*sel;
 for(unsigned i=0;i<2;i++){unsigned item=rd16(f,at+4*i);if(!item)break;if(cold_grant_july(f,item,rd16(f,at+4*i+2)))return -1;}
 if(rd16(f,at))wr16(f,0xff105e,0);
 /* $1366..$137E: five animation bytes and initial HUD fields. */
 for(unsigned i=0;i<5;i++)wr8(f,0xff1088+i,0);
 wr32(f,0xff0e24,0);wr16(f,0xff0ee2,1);
 f->next_pc=0x28c4;f->phase=BZT_GAME_GRAPHICS_WAIT;return 0;
}
/* $28C4 first waits for a new VBlank ($1A78). The frontend invokes
 * this on the following host frame, not during character confirmation.
 * Functional VDP readback uses the existing untimed native port model;
 * the original $2BBC delay loop is not cycle-counted. */
/* Cold and live callsites execute the same recovered view path. A return
 * address is published only after all original renderer leaves complete. */
static int render_game_view(BZTFrontend*f,uint32_t return_pc,int resume){
 BZTRaySeed cursor;BZTRayTrace trace={0};BZTWallSpan span={0};
 if(resume){
  if(return_pc!=0x174au||f->next_pc!=0xd52eu||rd16(f,0xff0002u))return -1;
  cursor=f->suspended_ray;trace=f->suspended_trace;
  if(bzt_july_span_resume(f->profile,f->ram,&span))return -1;
  f->next_pc=span.next_pc;
 }else{
  f->rays_returned=0;
  if(bzt_july_camera_offset(f->profile,f->ram,0)||bzt_july_render_prefix(f->profile,f->ram,&f->next_pc))return -1;
  if((f->next_pc!=0xc21c&&f->next_pc!=0xc23e)||bzt_july_first_ray(f->profile,f->rom,f->size,f->ram,&f->first_ray))return 1;
  cursor=f->first_ray;f->next_pc=cursor.next_pc;
 }
 for(unsigned ray=f->rays_returned;ray<129;ray++){
  if(!resume){
   memset(&trace,0,sizeof trace);memset(&span,0,sizeof span);
   if(bzt_july_ray_walk(f->profile,f->rom,f->size,f->ram,&cursor,&trace))break;
   f->next_pc=cursor.next_pc;
   if(trace.property){
    if((cursor.angle&127)&&!trace.origin_return&&bzt_july_ray_hit_prefix(f->profile,f->ram,&cursor,&trace))break;
    f->next_pc=cursor.next_pc;
   }
  }
  /* A corner can draw two faces from one ray. Resume the first span
   * without re-running its ray or advancing the ray enumerator. */
  for(;;){
   if(!resume&&trace.property&&f->next_pc!=0xc71a&&f->next_pc!=0xc91e&&f->next_pc!=0xcb22&&f->next_pc!=0xcd26){
    if(bzt_july_wall_face(f->profile,f->ram,&cursor,&trace))goto render_done;
    f->next_pc=cursor.next_pc;
    if(bzt_july_project(f->profile,f->ram,&f->next_pc))goto render_done;
    if(f->next_pc==0xd4e4){
     if(bzt_july_span(f->profile,f->ram,&span))goto render_done;
     f->next_pc=span.next_pc;
     if(f->next_pc==0xd52eu){f->suspended_ray=cursor;f->suspended_trace=trace;return 2;}
    }
   }
   resume=0;
   if(f->next_pc==0xd634){
    if(bzt_july_draw_span(f->profile,f->rom,f->size,f->ram,&span))goto render_done;
    f->next_pc=span.next_pc;
   }
   if(!trace.pending_face)break;
   if(f->next_pc!=0xd4e2&&f->next_pc!=0xd4ec&&f->next_pc!=0xd756)goto render_done;
   cursor.d[0]=trace.face_x;cursor.d[1]=trace.face_y;
   cursor.next_pc=trace.next_pc=trace.pending_face;trace.pending_face=0;
   f->next_pc=cursor.next_pc;memset(&span,0,sizeof span);
  }
  if(trace.origin_return){
   if(f->next_pc!=0xd4e2&&f->next_pc!=0xd4ec&&f->next_pc!=0xd756)goto render_done;
   int end=(int16_t)rd16(f,0xff0ea0u),current=(int16_t)rd16(f,0xff0e9eu);
   if(end>current)wr16(f,0xff0e9eu,(uint16_t)end);
   f->next_pc=trace.origin_return;
  }
  if(!ray){f->ray_cursor=cursor;f->ray_trace=trace;f->wall_span=span;}
  BZTRaySeed next;uint32_t continuation=f->next_pc;
  int rc=bzt_july_ray_return(f->profile,f->rom,f->size,f->ram,f->next_pc,&continuation,&next);
  if(rc<0)break;
  f->next_pc=continuation;f->rays_returned++;
  if(rc)break;
  cursor=next;
 }
 render_done:
 if(f->next_pc==0xc268)(void)bzt_july_postray(f->profile,f->rom,f->size,f->ram,&f->next_pc);
 if(f->next_pc==0x1bebe)(void)bzt_july_render_actors_to(f->profile,f->rom,f->size,f->ram,&f->next_pc,return_pc);
 return f->next_pc==return_pc?0:1;
}
/* July $ED70 -> $126AE -> $127F2 -> $11C78 (ordinary items).
 * Keep the verified roster item types only; other callbacks retain their guard.
 * The local-cell event is authoritative and $977A4 mirrors the cleared byte
 * to its corresponding persistent cell. No actor or linked-player simulation. */
/* One acquisition path for actual pickups and F12 grants. No map/statistic
 * side effects here; those belong to the caller that actually collected a tile. */
static int acquire_july(BZTFrontend*f,unsigned kind,unsigned incoming){
 if(kind!=2u&&kind!=8u&&kind!=12u)return -2;
 if(rd16(f,0xff2c5cu)||rd16(f,0xff0002u))return -2;
 ZTItemInventoryR24 inventory={0};unsigned actual=0,slot=5,empty=5;
 inventory.item_count=rd8(f,0xff1085u);inventory.incoming_amount=(uint16_t)incoming;
 if(inventory.item_count>5u)return -2;
 for(unsigned i=0;i<5;i++){
  inventory.slots[i].kind=rd16(f,0xff1060u+4u*i);
  inventory.slots[i].amount=rd16(f,0xff1062u+4u*i);
  inventory.selected_slots[i]=rd8(f,0xff1080u+i);
  inventory.slot_status[i]=rd8(f,0xff1088u+i);
  if(inventory.selected_slots[i]>=5||inventory.slots[i].kind>17)return -2;
  if(inventory.slots[i].kind){actual++;if(inventory.slots[i].kind==kind&&slot==5)slot=i;}
  else{if(inventory.slots[i].amount)return -2;if(empty==5)empty=i;}
 }
 if(inventory.item_count!=actual||rd16(f,0xff0910u)>16u)return -2;
 int fresh=slot==5;if(fresh){if(actual==5)return 0;slot=empty;}
 unsigned qty=inventory.incoming_amount?inventory.incoming_amount:rd16(f,0x11f00u+2u*kind);
 unsigned cap=rd16(f,0x11f24u+2u*kind);
 if(!qty||!cap||qty>cap||inventory.slots[slot].amount>cap)return -2;
 uint32_t icon=rd32(f,0x117acu+4u*(kind-1));if(icon>f->size-512u)return -2;
 /* Reuse the protected retail acquisition calculation. Supply only the
  * corresponding July tables at the logical retail offsets; no ROM code
  * or retail asset data is executed. The shared model emits the slot
  * updates; the existing July HUD renderer commits the actual graphics. */
 uint8_t tables[0x11c30]={0};
 memcpy(tables+0x11222,f->rom+0x11f00,30);memcpy(tables+0x11240,f->rom+0x11f24,30);
 memcpy(tables+0x11c1c,f->rom+0x128f0,18);
 int rc=zt_item_receive_r24(&inventory,tables,sizeof tables,(uint16_t)kind,NULL);
 if(rc==ZT_ITEM_R24_NO_CHANGE)return 0;
 if(rc!=ZT_ITEM_R24_CHANGED||!inventory.slots[slot].amount)return -2;
 wr16(f,0xff1060u+4u*slot,inventory.slots[slot].kind);
 wr16(f,0xff1062u+4u*slot,inventory.slots[slot].amount);
 if(cold_icon_july(f,slot,kind,inventory.slots[slot].amount))return -1;
 wr8(f,0xff1085u,inventory.item_count);wr8(f,0xff1088u+slot,inventory.slot_status[slot]);
 if(fresh)wr8(f,0xff1087u,inventory.active_attribute);
 return 1;
}
int bzt_frontend_grant(void *context,unsigned kind){
 BZTFrontend*f=context;
 if(!bzt_frontend_can_resume(f)||!f->audio_ready||f->held||f->reset||f->error||f->unknown_io||f->z80.fault)return 0;
 if(kind==1u||kind==3u)return !special_grant_july(f,kind,rd16(f,0x11f24u+2u*kind));
 if(kind!=2u&&kind!=8u&&kind!=12u)return 0;
 unsigned cap=rd16(f,0x11f24u+2u*kind);
 int rc=acquire_july(f,kind,cap);if(rc>0)return 1;if(rc<0)return 0;
 for(unsigned i=0;i<5;i++)if(rd16(f,0xff1060u+4u*i)==kind&&rd16(f,0xff1062u+4u*i)==cap)return 1;
 return 0;
}
/* Host equipment toggle, mirrors the original scanner's active-slot flag.
 * Original depletion and marker processing stay in the gameplay loop. */
unsigned bzt_frontend_scanner_state(void*context){
 BZTFrontend*f=context;if(!bzt_frontend_in_gameplay(f)||rd16(f,0xff1060u+24u)!=1u||!rd16(f,0xff1062u+24u))return 0;
 unsigned index=rd16(f,0xff1098u);return index==6u?2u:index==65535u?1u:0u;
}
int bzt_frontend_toggle_scanner(void*context){
 BZTFrontend*f=context;if(!bzt_frontend_can_resume(f)||rd16(f,0xff0002u))return 0;
 unsigned state=bzt_frontend_scanner_state(f);if(!state)return 0;
 wr16(f,0xff1098u,state==2u?65535u:6u);return 1;
}
static int live_pickup_july(void *ctx,uint32_t local,uint32_t persistent,unsigned prop){
 BZTFrontend*f=ctx;
 if(rd16(f,0xff0df0u))return 0; /* $126AE early return */
 if(prop!=26u&&prop!=32u&&prop!=36u)return -2;
 unsigned kind=prop-24u;
 if(local<0xffa5fau||local>=0xffa9fau||persistent<0xffb9fcu||persistent>=0xfff9fcu||
    rd8(f,local)!=rd8(f,persistent)||rd16(f,0xff2c5cu)||rd16(f,0xff0002u))return -2;
 int received=acquire_july(f,kind,rd16(f,0xff105eu));
 if(received<=0)return received;
 wr16(f,0xff0e34u,(uint16_t)(rd16(f,0xff0e34u)+1u));
 wr8(f,local,0);wr8(f,persistent,0);
 if(play(f,0x60u,1))return -1;
 unsigned n=rd16(f,0xff0910u);
 if(n<16){wr32(f,0xff08d0u+4u*n,rd32(f,0x216beu+4u*kind));wr16(f,0xff0910u,(uint16_t)(n+1));}
 return 0;
}
/* The live call can suspend at the original DMA-flag wait ($F282). */
static void draw_game_automap(BZTFrontend*f,uint32_t entry_pc,uint32_t return_pc){
 if(f->next_pc==entry_pc)(void)bzt_automap_prefix_to(f->ram,&f->next_pc,entry_pc);
 if(f->next_pc==0xf35a)(void)bzt_automap_cells_to(f->ram,f->rom,f->size,&f->next_pc,live_pickup_july,f);
 if(f->next_pc==0xf3dcu){
  ZTCpu c={0};c.ram=f->ram;c.rom=f->rom;c.rom_len=(uint32_t)f->size;c.a[6]=0xff8000u;c.step_limit=4096;c.user=f;c.io_write=automap_io;
  (void)bzt_automap_draw_cold(&c,&f->next_pc,&f->automap_draw);
  if(f->next_pc==0xf520u)(void)bzt_automap_finish_to(&c,&f->next_pc,&f->automap_draw,return_pc);
 }
}
static int cold_graphics_july(BZTFrontend*f){
 wr16(f,0xc00004,0x8124);wr16(f,0xff108e,32);wr16(f,0xff0002,0);
 wr32(f,0xc00004,0x78000002);wr32(f,0xc00000,0);wr32(f,0xc00000,0);
 unsigned pal=rd32(f,rd16(f,0xff1094)==0xffff?0xff3d14:0xff3d18);
 if(pal>f->size-128)return -1;
 wr32(f,0xc00004,0xc0000000);for(unsigned i=0;i<32;i++)wr32(f,0xc00000,rd32(f,pal+4*i));
 /* $CC0 and $C70: exact original clear/fill spans and scroll reset. */
 wr32(f,0xc00004,0x40000000);for(unsigned i=0;i<8;i++)wr32(f,0xc00000,0);
 wr32(f,0xc00004,0x60000003);for(unsigned i=0;i<2048;i++)wr16(f,0xc00000,0x8000);
 wr32(f,0xc00004,0x7c000002);wr16(f,0xc00000,0);wr16(f,0xc00000,0);
 wr32(f,0xc00004,0x40000010);wr16(f,0xc00000,0);wr16(f,0xc00000,0);
 wr32(f,0xc00004,0x40000003);for(unsigned i=0;i<1792;i++)wr16(f,0xc00000,0);
 wr32(f,0xc00004,0x7c000002);wr16(f,0xc00000,0);wr16(f,0xc00000,0);
 wr32(f,0xc00004,0x40000010);wr16(f,0xc00000,0);wr16(f,0xc00000,0);
 wr16(f,0xff5da0,0);wr16(f,0xff5d9e,0);
 /* $21E1E four uncompressed tiles; $98B98 compressed gameplay assets;
  * $21EBC original 40x28 tilemap with +$E301 attribute/base. */
 wr32(f,0xc00004,vram_write_command(0x53d*32));for(unsigned i=0;i<32;i++)wr32(f,0xc00000,rd32(f,0x160cfc+4*i));
 BZTGraphicsResult g;if(bzt_graphics_unpack(f->profile,f->rom,f->size,&f->bus,0x15f5b8,0x301,&g))return -1;
 for(unsigned y=0;y<28;y++){wr32(f,0xc00004,vram_write_command(0xc000+128*y));for(unsigned x=0;x<40;x++)wr16(f,0xc00000,(uint16_t)(rd16(f,0x16015c+2*(y*40+x))+0xe301));}
 /* $2960..$29C4: capture the original tilemap words, clear one
  * tile, then $E1E2 writes health digits using the actual ROM masks. */
 wr32(f,0xc00004,0x0b100003);wr32(f,0xff0dda,rd32(f,0xc00000));
 wr32(f,0xc00004,0x04ca0003);unsigned health_tile=rd16(f,0xc00000)&0x7ff;
 wr32(f,0xc00004,vram_write_command(health_tile*32));for(unsigned i=0;i<8;i++)wr32(f,0xc00000,0xffffffffu);
 health_digits_july(f);
 /* $209FE: original two-tile floor counter. */
 unsigned floor=rd16(f,0xff2a78);wr32(f,0xc00004,0x44820003);wr16(f,0xc00000,(uint16_t)(0xe52f+floor/10));wr16(f,0xc00000,(uint16_t)(0xe52f+floor%10));
 /* $29D4..$2A32: character portrait tiles and tilemap, then redraw the
  * original five inventory slots from RAM. */
 unsigned ch=rd16(f,0xff105a);if(ch>4)ch=0;wr16(f,0xff105a,(uint16_t)ch);
 unsigned portrait=rd32(f,0x2b94+4*ch),map=rd32(f,0x2ba8+4*ch);
 if(portrait>f->size-171*32||map>f->size-16*12*2)return -1;
 wr32(f,0xc00004,vram_write_command(0x3f4*32));for(unsigned i=0;i<171*8;i++)wr32(f,0xc00000,rd32(f,portrait+4*i));
 for(unsigned y=0;y<12;y++){wr32(f,0xc00004,vram_write_command(0xc830+128*y));for(unsigned x=0;x<16;x++)wr16(f,0xc00000,(uint16_t)(0xe3f4+rd16(f,map+2*(16*y+x))));}
 for(unsigned slot=0;slot<5;slot++)if(cold_icon_july(f,slot,rd16(f,0xff1060+4*slot),rd16(f,0xff1062+4*slot)))return -1;
 /* $2A38..$2AE0: more fixed HUD tiles, region-dependent compressed
  * tiles, 32x10 viewport tile references and fixed tile block. */
 wr32(f,0xc00004,0x62800002);for(unsigned i=0;i<8;i++)wr32(f,0xc00000,0xffffffffu);
 for(unsigned i=0;i<320;i++)wr32(f,0xc00000,rd32(f,0x164320+4*i));
 unsigned region_gfx=rd32(f,0xff3d3c);if(bzt_graphics_unpack(f->profile,f->rom,f->size,&f->bus,region_gfx,0x141,&g))return -1;
 for(unsigned x=0;x<32;x++)for(unsigned y=0;y<10;y++){wr32(f,0xc00004,vram_write_command(0xc288+2*x+128*y));wr16(f,0xc00000,(uint16_t)(0x8001+10*x+y));}
 wr32(f,0xc00004,0x5d400001);for(unsigned i=0;i<184;i++)wr32(f,0xc00000,rd32(f,0x160a1c+4*i));
 /* $2AE0..$2B5A: 42 columns, 16 rows, source pitch 256 and
  * VDP increment 128. Keep the original +$4141 tile attributes. */
 unsigned region_map=rd32(f,0xff2a68);if(region_map>f->size-15*256-84)return -1;
 wr16(f,0xc00004,0x8f80);
 for(unsigned x=0;x<42;x++){wr32(f,0xc00004,vram_write_command(0xe000+2*x));for(unsigned y=0;y<16;y++)wr16(f,0xc00000,(uint16_t)(0x4141+rd16(f,region_map+256*y+2*x)));}
 wr16(f,0xc00004,0x8f02);wr32(f,0xc00004,0x40000010);wr32(f,0xc00004,0x7c000002);wr16(f,0xc00000,0);
 wr16(f,0xff0ee2,1);unsigned prior=rd16(f,0xff0edc);wr16(f,0xff0edc,0xffff);
 /* $2B60 saves D0.W before forcing the mode rebuild. */
 if(bzt_july_mode(f->profile,f->rom,f->size,f->ram,(uint16_t)prior))return -1;
 /* $2B70..$2B92: return from graphics initializer to $1382. */
 wr32(f,0xff0544,0xffffffffu);wr32(f,0xff0036,0xff0544);wr16(f,0xff0042,1);wr32(f,0xff003e,0xff0044);wr16(f,0xff06d4,2);
 /* $1382..$139A: first renderer invocation. Even with the optional
  * rotation flag clear, $C0B4 shifts the sampling origin. Restore
  * it only after the original renderer returns. */
 wr16(f,0xff5ec2,1);wr16(f,0xff5ec4,0);wr16(f,0xff5ec6,0);
 if(render_game_view(f,0x139au,0)<0)return -1;
 draw_game_automap(f,0x139au,0x13a0u);
 if(f->next_pc==0x13a0u){
  ZTCpu c={0};c.ram=f->ram;c.rom=f->rom;c.rom_len=(uint32_t)f->size;c.a[6]=0xff8000u;c.step_limit=4096;c.user=f;c.io_write=video_io;SR_SET(&c,f->sr);
  if(bzt_video_begin_cold(&c,&f->next_pc))return -1;
  f->phase=BZT_GAME_TRANSFER_WAIT;return 0;
 }
 f->phase=BZT_GAME_BOUNDARY;return 0;
}
/* Cold single-player entry $103C..$10CE, then the original BZT map
 * loader, floor selection and original window/counter tail. */
static int campaign_july_prefix(BZTFrontend*f){
 static const uint16_t clear_words[]={0x2a6e,0x2a74,0x2a76,0x2a78,0x2a72,0x2a64};
 for(unsigned i=0;i<sizeof clear_words/sizeof *clear_words;i++)wr16(f,0xff0000u+clear_words[i],0);
 wr16(f,0xff5f42,1);wr16(f,0xff2a7a,0xffff);wr8(f,0xff2a42,0);wr8(f,0xff2a43,0);wr8(f,0xff2a70,0x5c);wr8(f,0xff10aa,0);wr8(f,0xff10ad,3);
 unsigned state=rd8(f,0xff2c46),region=rd16(f,0xff3c70),floor=state&15;
 wr16(f,0xff2a66,(state>>4)&3);wr16(f,0xff1052,floor);wr16(f,0xff2a74,floor);
 /* For the only enabled cold path, no prior floors are secured. */
 if(state||region||floor)return -1;
 if(bzt_map_load_prefix(f->profile,f->rom,f->size,region,f->ram,&f->campaign_map)||bzt_floor_select_prefix(f->profile,&f->campaign_map,floor,f->ram,&f->campaign_floor))return -1;
 /* $973C4 BSR $976BC: D2/D3 are the local coordinates from $973BC. */
 if(bzt_july_floor_finish(f->profile,&f->campaign_map,&f->campaign_floor,(uint16_t)f->campaign_floor.local_x_q8,(uint16_t)f->campaign_floor.local_y_q8,f->ram)||bzt_july_region_resources(f->profile,f->rom,f->size,region,f->ram))return -1;
 /* $10DE -> $98090: region 0 returns immediately. $10E4 loop empty
  * for floor 0. $10F4..$111C: blank palette and initial health word. */
 wr32(f,0xc00004,0xc0000000);for(unsigned i=0;i<32;i++)wr32(f,0xc00000,0);
 wr16(f,0xff0df2,0);wr8(f,0xff0df3,rd8(f,0xff2c45));wr16(f,0xff0df0,0);
 /* $116BE..$1173A: clear cold weapon/status data, including the
  * original overwritten pointer store. */
 wr16(f,0xff105e,0);for(unsigned i=0;i<5;i++)wr16(f,0xff1094+2*i,0xffff);
 wr32(f,0xff10a0,0xff8aba);wr32(f,0xff10a0,0xff8ada);
 wr8(f,0xff1086,255);wr8(f,0xff1087,0);wr16(f,0xff108e,32);wr16(f,0xff1090,0);wr8(f,0xff1085,0);
 wr32(f,0xff1080,0x00010203);wr8(f,0xff1084,4);
 for(unsigned i=0;i<8;i++)wr16(f,0xff1060+4*i,0);
 f->next_pc=0x1173a; /* never fabricate a completed VBlank wait */
 if(!rd16(f,0xff0002)){
  /* $11740..$117AA: five zero weapon slots, 128 longwords each. */
  wr32(f,0xc00004,0x53e00002);for(unsigned i=0;i<5*128;i++)wr32(f,0xc00000,0);
  /* $1122: region-selected sound; $7ACE4 already reconstructed. */
  if(play(f,0x45+rd16(f,0xff2a66),0))return -1;
  /* $1130 -> $C08, $1134 display disable, $113C -> $A26.
   * Seed uses the existing host HV fixture, not measured Genesis timing. */
  unsigned at=rd16(f,0xff2c66)==0x2100?0x217a:0x2154;
  for(unsigned i=0;i<19;i++)wr16(f,0xc00004,rd16(f,at+2*i));
  wr32(f,0xc00004,0x78000002);wr32(f,0xc00000,0);wr32(f,0xc00000,0);
  wr32(f,0xc00004,0x7c000002);wr32(f,0xc00000,0);wr32(f,0xc00004,0x40000010);wr32(f,0xc00000,0);
  wr16(f,0xc00004,0x8124);(void)zt_probe_a3c(&f->bus);
  wr32(f,0xff2a68,rd32(f,0xff3d40));wr32(f,0xff0544,0xffffffffu);wr32(f,0xff0036,0xff0544);
  static const uint16_t zeros[]={0xe12,0x3d08,0xe28,0xe2c,0xe2a,0xe2e,0xe32,0xea8,0xeaa,0xeac,0xeae,0xdfe,0xe00};
  for(unsigned i=0;i<sizeof zeros/sizeof *zeros;i++)wr16(f,0xff0000u+zeros[i],0);
  wr16(f,0xff3d0c,0xffe1);wr16(f,0xff3d0a,1);wr16(f,0xff5eb6,0xffff);wr32(f,0xff0eec,0xff0ef0);
  for(unsigned i=0;i<30;i++)wr8(f,0xff5da8+8*i,255);
  wr8(f,0xff5da2,0);wr8(f,0xff5da3,0);wr16(f,0xff06d8,0);wr16(f,0xff06da,200);
  /* $11EA demo playback/recording is not enabled in the cold path. */
  f->next_pc=0x11ea;
  if(!rd16(f,0xff06dc)){
   wr32(f,0xff06de,0x2b92ae);
   wr16(f,0xff0e0e,rd16(f,0x7a4e));wr16(f,0xff0e10,rd16(f,0x7a50));
   wr16(f,0xff0e30,0);wr16(f,0xff0dee,0);wr16(f,0xff0dec,0);wr16(f,0xff2a70,0);
   /* $122E -> $1BFCE: clear 2816 words of actor storage, reset chain. */
   memset(f->ram+0x123a,0,0x1600);wr16(f,0xff283a,0);wr32(f,0xff283c,0);wr16(f,0xff1020,0);
   f->next_pc=0x123e;
   /* $1234..$123E -> $1D44/$1D68. In a cold region-zero start
    * the initial floor mode already matches $0EDC, and both inventory
    * overrides are negative, so the palette helper returns without
    * loading anything. Do not enable the other paths yet. */
   unsigned mode=rd8(f,rd32(f,0xff3d10)+floor);
   if(mode>4)mode=0;
   if((int16_t)rd16(f,0xff1094)<0&&(int16_t)rd16(f,0xff1096)<0&&rd16(f,0xff0edc)==mode){
    wr16(f,0xff0ede,16);wr32(f,0xff104e,0xffa5fa);
    /* $124E repeats the actor-pool reset; $1254..$1260 clears
     * the auxiliary state and calls the six-store $20ACE helper. */
    memset(f->ram+0x123a,0,0x1600);wr16(f,0xff283a,0);wr32(f,0xff283c,0);wr16(f,0xff1020,0);
    wr16(f,0xff10a8,0);wr16(f,0xff11b4,0);wr16(f,0xff11b6,0);
    wr16(f,0xff0910,0);wr16(f,0xff0912,0);wr16(f,0xff088e,0xffff);wr16(f,0xff08ce,0);wr16(f,0xff2a60,0);wr16(f,0xff2a62,0);
    unsigned tile=0;while(tile<256&&f->ram[0xa4ea+tile]!=0x85)tile++;
    f->next_pc=0x1282; /* original ILLEGAL if no tile matches */
    if(tile<256){wr8(f,0xff06f2,(uint8_t)tile);wr8(f,0xff06d6,0);f->next_pc=0x1294;
     /* $128A branches around linked-player setup. The cold roster
      * has no carried weapons, so all five $11C78 calls are skipped. */
     if(!rd16(f,0xff2c5c)){
      unsigned slot=0;while(slot<5&&!rd8(f,0xff2c3b+slot))slot++;
      f->next_pc=0x134c;
      if(slot==5){wr16(f,0xff105e,0);f->next_pc=0x1362;if(cold_equipment_july(f))return -1;}
     }
    }
   }
  }
 }
 if(f->phase!=BZT_GAME_GRAPHICS_WAIT)f->phase=BZT_GAME_BOUNDARY;
 return 0;
}
static int cycle_sound(void*ctx){return play(ctx,0x62,1);}
static int weapon_sound(void*ctx,unsigned id){return play(ctx,id,1);}
/* Ordinary impacts use the shared scheduler; the mixed callback adapter is
 * available here, but enemy creation and pre-input remain guarded. */
static int game_motion_tail(BZTFrontend*f,ZTCpu*c){
 int rc;
 if(rd16(f,0xff283au)){
  if(f->next_pc!=0x16f6u)return -1;
  f->next_pc=0x1be0cu;rc=bzt_r566_mixed_scheduler(c,&f->next_pc);if(rc)return rc;
  f->next_pc=0xf772u;
 }else{rc=bzt_r540_actor_prefix(c,&f->next_pc);if(rc)return rc;}
 unsigned sound;rc=bzt_r540_bob(c,&f->next_pc,&sound);if(rc)return rc;
 if(sound<256u&&play(f,sound,1))return -1;
 if(bzt_july_scale(f->profile,f->rom,f->size,f->ram,0))return -2;
 f->next_pc=0x9787cu;
 /* Original July stride choice $9787C..$978BC. */
 unsigned stride=(rd16(f,0xff0ea8u)||rd16(f,0xff0eb0u)||rd16(f,0xff0eacu))?8u:1u;
 wr16(f,0xff5ec2u,(uint16_t)stride);f->next_pc=0x1744u;
 return c->fault?-1:0;
}
/* Shared R40 queue consumer with the existing native VDP DMA model. */
static void hud_dma_write16(void*o,uint32_t a,uint16_t v){
 BZTFrontend*f=o;wr16(o,a,v);
 if(a==0xc00004u&&f->vdp.dma_68k_pending&&zt_native_menu_vdp_dma_68k(&f->vdp,rd16,f))f->unknown_io++;
}
static void hud_dma_write32(void*o,uint32_t a,uint32_t v){
 if(a==0xc00004u){hud_dma_write16(o,a,(uint16_t)(v>>16));hud_dma_write16(o,a,(uint16_t)v);}
 else wr32(o,a,v);
}
static int live_hud_tail(BZTFrontend*f){
 if(f->next_pc!=0x1750u)return 0;
 ZTCpu c={0};c.ram=f->ram;c.rom=f->rom;c.rom_len=(uint32_t)f->size;c.a[6]=0xff8000u;c.step_limit=4096;c.user=f;c.io_write=video_io;c.io_read=video_read;SR_SET(&c,f->sr);
 int rc=bzt_r543_hud_icons(&c);if(rc)return rc;
 f->next_pc=0x12904u;int immediate;
 immediate=0;
 rc=bzt_r557_weapon(&c,&f->bus,&f->next_pc,&immediate,weapon_sound,f,f->cheats.infinite_ammo);
 if(rc)return rc;
 if(immediate){
  uint32_t q=rd32(f,0xff0036u);if(q!=0xff0552u)return -2;
  wr32(f,q,0xffffffffu);ZTBus bus=f->bus;bus.write16=hud_dma_write16;bus.write32=hud_dma_write32;
  uint32_t flushed=0;
  if(zt_vdp_command_flush_r40(&bus,bzt_frame_dma_handshake,&c,f->sr,64,1,&flushed)||flushed!=1||f->unknown_io||c.fault)return -1;
  if(zt_vdp_command_enqueue_r40(&f->bus,0x100,0x15d6d8,0x9de0)||zt_vdp_command_enqueue_r40(&f->bus,0xc0,0x15d8d8,0x9fe0)||zt_vdp_command_enqueue_r40(&f->bus,0x90,0x15da58,0xa160))return -1;
  f->next_pc=0xf88eu;
 }
 /* July contact masks $40/$80/$08 cannot match validated status-$01
  * impact actors. Unknown actors remain guarded. */
 if(f->modern.kick_phase){
  if(++f->modern.kick_phase>4)f->modern.kick_phase=0;
  if(f->modern.kick_phase==2){
   if(!bzt_r554_impact_context(&c)){f->next_pc=0x1e4fau;return -2;}
   wr16(f,0xff1022u,0);
  }
 }else if(f->modern.kick_pending){
  f->modern.kick_pending=0;
  if(!rd16(f,0xff0df0u)&&bzt_r554_impact_context(&c)){
   if(weapon_sound(f,0x2au))return -1;
   f->modern.kick_phase=1;
  }
 }
 rc=bzt_r543_hud_finish(&c,&f->next_pc);if(rc)return rc;
 if(bzt_r540_bob_restore(&c))return -1;
 f->next_pc=0x175cu;
 /* $AEFA first compares event queue start with its current end. */
 if(rd32(f,0xff0eecu)!=0xff0ef0u){f->next_pc=0xaefau;return -2;}
 f->next_pc=0x1762u;
 rc=bzt_r557_inventory_tick(&c,&f->bus,&f->next_pc,f->cheats.infinite_items);if(rc)return rc;
 rc=bzt_r543_frame_close(&c,&f->bus,&f->next_pc);if(rc)return rc;
 /* Original timeout/death branches are bounded. */
 unsigned timer=rd16(f,0xff2a6eu);
 if(timer){wr16(f,0xff2a6eu,(uint16_t)(timer-1u));if(timer==1)wr16(f,0xff2a6cu,1);}
 f->next_pc=0x17b0u;
 if(rd16(f,0xff2a6cu)){f->next_pc=0x1a84u;return -2;}
 f->next_pc=0x17b8u;
 if(rd16(f,0xff0df2u)<=1u)return -2;
 f->next_pc=0x17f4u;
 if(!bzt_r539_window_idle(&c)){f->next_pc=0x9761au;return -2;}
 f->next_pc=0x17fau;
 if(rd16(f,0xff0df0u)>=30u){f->next_pc=0x1804u;return -2;}
 f->next_pc=0x13e0u;f->gameplay_ticks++;return 0;
}
static int fail(BZTFrontend*f,int code){f->phase=BZT_MENU_FAULT;f->error=code;return -1;}
int bzt_frontend_open(BZTFrontend*f,const char*path,int output_audio){
 if(!f)return -1;
 memset(f,0,sizeof *f);f->profile=bzt_identify_file(path);if(!f->profile)return fail(f,-1);
 f->size=f->profile->size;f->rom=malloc(f->size);FILE*fp=fopen(path,"rb");
 int ok=f->rom&&fp&&fread(f->rom,1,f->size,fp)==f->size&&fgetc(fp)==EOF&&!ferror(fp);if(fp)fclose(fp);
 unsigned char digest[32];unsigned len=0;char hex[65];
 if(ok)ok=EVP_Digest(f->rom,f->size,digest,&len,EVP_sha256(),NULL)==1&&len==32;
 if(ok){for(unsigned i=0;i<32;i++)snprintf(hex+2*i,3,"%02x",digest[i]);ok=!strcmp(hex,f->profile->sha256);}
 if(!ok)return fail(f,-2);
 f->bus=(ZTBus){f,rd8,rd16,rd32,wr8,wr16,wr32,sr};zt_native_menu_vdp_reset(&f->vdp);
 BZTStartupResult boot;BZTSoundInitResult sound;uint32_t pc;
 if(bzt_startup_to_frontend(f->profile,f->rom,f->size,&f->bus,64,wait_init,&boot,&sound)||boot.next_pc!=0xdae)return fail(f,-3);
 if(!zt_audio_init(&f->audio,output_audio,getenv("ZT_AUDIO_WAV")))return fail(f,-4);
 f->audio_ready=1;f->z80.ram=f->zram;f->z80.bus=(ZTZ80Bus){f,ym,yr,psg,cart,cart_write};
 if(bzt_z80_attach_driver(f->profile,f->rom,f->size,&f->z80))return fail(f,-5);
 if(bzt_frontend_prefix(f->profile,f->rom,f->size,&f->bus,f->sr,64,&pc))return fail(f,-6);
 /* Explicit development jump over unreconstructed intro/parent menu. */
 if(begin_menu(f))return fail(f,-7);
 return 0;
}
void bzt_frontend_close(BZTFrontend*f){if(!f)return;if(f->audio_ready){zt_audio_shutdown(&f->audio);f->audio_ready=0;}free(f->rom);f->rom=NULL;}
/* The frontend and the development viewport use the same audio clock.
 * This advances sound only: no 68000 state, VDP or gameplay ticks are fabricated. */
/* $7A79A..$7A7D6 retries the bus request until the sound driver
 * acknowledges the raster DMA window. Run the real driver, never clear
 * its busy byte or fake an acknowledgement. */
static int dma_sound_ready(BZTFrontend*f){
 if(f->held||f->reset)return -1;
 if(!f->zram[0x1b21])return 0;
 for(unsigned i=0;i<1024;i++){
  wr16(f,0xa11100u,0x100);wr8(f,0xa01b20u,1);unsigned busy=rd8(f,0xa01b21u);wr16(f,0xa11100u,0);
  if(!busy)return 0;
  f->z80.until=f->z80.t+256;
  if(bzt_z80_run(&f->z80))return -1;
 }
 return -1;
}
static int audio_frame(BZTFrontend*f){
 int64_t end=(int64_t)(++f->audio_ticks)*3420*262;
 f->z80.until=end/15;f->z80.int_until=f->z80.t+228;
 if(f->held||f->reset||bzt_z80_run(&f->z80)||f->unknown_io)return fail(f,-13);
 zt_audio_render_to(&f->audio,end);return 0;
}
/* Host settings use the original July Options word. Do not replace the
 * cartridge's sound dispatcher with a host mixer mute. */
unsigned bzt_frontend_host_options_get(void *context){BZTFrontend*f=context;return f&&f->rom?rd16(f,0xff0014)&3u:0u;}
int bzt_frontend_host_options_set(void *context,unsigned flags){
 BZTFrontend*f=context;
 if(!f||!f->rom||!f->audio_ready||f->profile->revision!=BZT_PROTOTYPE_3M||flags>3||f->held||f->reset||f->z80.fault||f->phase==BZT_MENU_FAULT)return 0;
 unsigned old=rd16(f,0xff0014);if((old&3u)==flags)return 1;
 /* The existing original Options action stops all active sound on Music Off.
  * On restart use the original currently requested track, not menu music
  * in gameplay. The other two sound-enable bits remain unchanged. */
 unsigned track=rd16(f,0xff2a52);
 wr16(f,0xff0014,(uint16_t)((old&~3u)|flags));
 if((old^flags)&1u){
  if(!(flags&1u)){if(stop_all(f))goto reject;}
  else {if(track<0x41||track>0x48)track=(f->phase>=BZT_GAME_BOUNDARY)?0x45u+rd16(f,0xff2a66):0x41u;if(track>0x48||play(f,track,0))goto reject;}
 }
 if(f->phase==BZT_MENU_CONFIG&&bzt_options_draw(f->profile,f->rom,f->size,&f->bus))goto reject;
 return 1;
reject:wr16(f,0xff0014,(uint16_t)old);return 0;
}
int bzt_frontend_audio_host_tick(BZTFrontend*f){
 if(!f||!f->rom||!f->audio_ready||f->phase==BZT_MENU_FAULT)return -1;
 return audio_frame(f);
}
/* Host pacing inserts idle VBlanks without a second gameplay update. */
int bzt_frontend_wait_vblank(BZTFrontend*f){
 if(!bzt_frontend_can_resume(f))return -1;
 f->frames++;zt_native_menu_vdp_vblank(&f->vdp);zt_native_menu_vdp_vint_ack(&f->vdp);
 int enabled;if(bzt_vblank_prefix(f->profile,&f->bus,&enabled))return fail(f,-8);
 return audio_frame(f);
}
int bzt_frontend_restart(BZTFrontend*f,const char *path,int output_audio){
 if(!f||!f->rom)return -1;
 int volume=f->audio.volume,muted=f->audio.muted;unsigned options=bzt_frontend_host_options_get(f);
 int july=f->profile->revision==BZT_PROTOTYPE_3M;
 bzt_frontend_close(f);if(bzt_frontend_open(f,path,output_audio))return -1;
 f->audio.volume=volume;f->audio.muted=muted;
 if(july&&!bzt_frontend_host_options_set(f,options))return -1;
 return 0;
}
int bzt_frontend_audio_idle(BZTFrontend*f){
 if(!f||!f->rom||!f->audio_ready||f->phase!=BZT_GAME_BOUNDARY)return -1;
 return audio_frame(f);
}
int bzt_frontend_can_resume(const BZTFrontend*f){return f&&f->profile&&f->profile->revision==BZT_PROTOTYPE_3M&&f->phase==BZT_GAME_BOUNDARY&&f->next_pc==0x13e0u;}
static int game_entry(BZTFrontend*f,ZTCpu*c){
 int entry=bzt_july_game_entry(c,&f->bus,&f->next_pc,&f->rotation_column);
 if(entry==-1)return fail(f,-30);
 if(!entry&&(f->next_pc==0x1662u||f->next_pc==0x14d4u||f->next_pc==0x1538u)){
  f->game_wait_frame=rd16(f,0xff0000u);f->phase=BZT_GAME_FIRST_VBLANK_WAIT;
 }else f->phase=BZT_GAME_BOUNDARY;
 return 0;
}
/* Original rotation wait exits to $1688, not the unchanged-heading scroll. */
static int game_rotation_after_wait(BZTFrontend*f){
 uint32_t pc=f->next_pc;int col=f->rotation_column;
 if((pc==0x14d4u&&col!=-1)||(pc==0x1538u&&col!=0&&col!=72))return -1;
 uint32_t source=rd32(f,0xff2a68u);
 if(col>=0&&(source>f->size||f->size-source<4096u))return -1;
 unsigned old=f->sr;sr(f,0x2700u);
 wr32(f,0xc00004u,0x7c000002u);wr16(f,0xc00000u,(uint16_t)(rd16(f,0xff0e30u)+16u));
 wr32(f,0xc00004u,0x40000010u);
 if(col>=0){wr16(f,0xc00004u,0x8f80u);
  for(unsigned i=0;i<4;i++){
   unsigned offset=(col+2u*i+rd16(f,0xff0decu))&255u;
   wr32(f,0xc00004u,vram_write_command(0xe000u+(offset&127u)));
   for(unsigned y=0;y<16;y++)wr16(f,0xc00000u,(uint16_t)(rd16(f,source+offset+256u*y)+0x4141u));
  }
  wr16(f,0xc00004u,0x8f02u);
 }
 sr(f,(uint16_t)old);return f->unknown_io?-1:0;
}
int bzt_frontend_in_gameplay(const BZTFrontend*f){
 return f&&f->profile&&f->profile->revision==BZT_PROTOTYPE_3M&&
 (f->phase==BZT_GAME_BOUNDARY||f->phase==BZT_GAME_FIRST_VBLANK_WAIT||f->phase==BZT_GAME_FRAME_RENDER_WAIT||f->phase==BZT_GAME_FRAME_AUTOMAP_WAIT);
}
int bzt_frontend_step(BZTFrontend*f,uint8_t buttons){return bzt_frontend_step_controls(f,buttons,NULL);}
int bzt_frontend_step_controls(BZTFrontend*f,uint8_t buttons,const ZTR160Motion *motion){
 if(!f||!f->rom||f->phase==BZT_MENU_FAULT)return -1;
 bzt_modern_sample(&f->modern,bzt_frontend_in_gameplay(f)?motion:NULL);
 if(bzt_frontend_can_resume(f)){
  ZTCpu c={0};c.ram=f->ram;c.rom=f->rom;c.rom_len=(uint32_t)f->size;c.a[6]=0xff8000u;c.step_limit=32768;c.user=f;c.io_write=video_io;c.io_read=video_read;SR_SET(&c,f->sr);
  if(game_entry(f,&c))return -1;
 }
 if(f->phase==BZT_MENU_START||f->phase==BZT_MENU_OPTIONS||f->phase==BZT_MENU_PASSWORD||f->phase==BZT_MENU_SOUND_UNVERIFIED||f->phase==BZT_MENU_PARENT||f->phase==BZT_GAME_BOUNDARY)return 1;
 f->frames++;zt_native_menu_vdp_vblank(&f->vdp);zt_native_menu_vdp_vint_ack(&f->vdp);
 int enabled;if(bzt_vblank_prefix(f->profile,&f->bus,&enabled))return fail(f,-8);
 /* The remainder of the original IRQ body is not reconstructed. Inject
  * host pad state at the verified frontend input boundary, not a fake IRQ. */
 if(f->phase!=BZT_GAME_FRAME_AUTOMAP_WAIT&&f->phase!=BZT_GAME_FRAME_RENDER_WAIT){f->ram[0x32]=f->previous;f->ram[0x2e]=buttons;f->previous=buttons;}
 if(f->phase==BZT_MENU_FADE){int rc=bzt_fade_vblank(&f->bus,&f->fade);if(rc<0)return fail(f,-9);
  if(rc==1){if(bzt_menu_after_fade(f->profile,f->rom,f->size,&f->bus)||bzt_menu_input_begin(f->profile,&f->bus)||bzt_menu_draw_choices(f->profile,f->rom,f->size,&f->bus,0))return fail(f,-10);f->phase=BZT_MENU_READY;}
 }else if(f->phase==BZT_GAME_TRANSFER_WAIT){
  ZTCpu c={0};c.ram=f->ram;c.rom=f->rom;c.rom_len=(uint32_t)f->size;c.a[6]=0xff8000u;c.step_limit=4096;c.user=f;c.io_write=video_io;c.io_read=video_read;SR_SET(&c,f->sr);
  if(dma_sound_ready(f))return fail(f,-32);
  int rc=bzt_video_transfer_cold(&c,&f->next_pc);
  if(rc<0)return fail(f,-27);
  if(rc==1){if(bzt_video_fade_begin(&c,&f->next_pc))return fail(f,-28);f->phase=BZT_GAME_PALETTE_WAIT;}
 }else if(f->phase==BZT_GAME_PALETTE_WAIT){
  ZTCpu c={0};c.ram=f->ram;c.rom=f->rom;c.rom_len=(uint32_t)f->size;c.a[6]=0xff8000u;c.step_limit=4096;c.user=f;c.io_write=video_io;
  int rc=bzt_video_fade_frame(&c,&f->next_pc);if(rc<0)return fail(f,-29);if(rc==1){c.step_limit=32768;if(game_entry(f,&c))return -1;}
 }else if(f->phase==BZT_GAME_FIRST_VBLANK_WAIT){
  /* Original frame wait, unchanged heading or rotation branch. */
  int rotated=f->next_pc==0x14d4u||f->next_pc==0x1538u;
  if((!rotated&&f->next_pc!=0x1662u)||rd16(f,0xff0000u)==f->game_wait_frame)return fail(f,-31);
  ZTCpu c={0};c.ram=f->ram;c.rom=f->rom;c.rom_len=(uint32_t)f->size;c.a[6]=0xff8000u;c.step_limit=4096;c.user=f;c.io_write=video_io;c.io_read=video_read;SR_SET(&c,f->sr);
  if(dma_sound_ready(f))return fail(f,-32);
  int rc=bzt_video_dma_half(&c,0);if(rc<0)return fail(f,-32);
  if(rotated&&game_rotation_after_wait(f))return fail(f,-43);
  f->next_pc=rotated?0x1688u:0x166cu;f->phase=BZT_GAME_BOUNDARY;
  if(!rotated&&(f->vdp.command!=1u||f->vdp.address!=0xa820u||f->vdp.pending))return fail(f,-33);
  ZTBus dma_bus=f->bus;dma_bus.write16=hud_dma_write16;dma_bus.write32=hud_dma_write32;
  int prefix=bzt_july_frame_prefix(&c,&dma_bus,&f->next_pc,rotated);if(prefix==-1)return fail(f,-34);
  if(!prefix){int anim=bzt_r539_anim_return(&c,&f->next_pc);if(anim==-1)return fail(f,-35);if(!anim){int motion=bzt_r558_player_prefix(&c,&f->next_pc,cycle_sound,f,&f->modern,f->cheats.no_clip);if(motion==-1)return fail(f,-36);if(!motion){int tail=game_motion_tail(f,&c);if(tail==-1)return fail(f,-37);if(!tail){int render=render_game_view(f,0x174au,0);if(render<0)return fail(f,-38);if(render==2)f->phase=BZT_GAME_FRAME_RENDER_WAIT;else if(!render){draw_game_automap(f,0x174au,0x1750u);if(f->next_pc==0xf282u)f->phase=BZT_GAME_FRAME_AUTOMAP_WAIT;}}}}}
 }else if(f->phase==BZT_GAME_FRAME_AUTOMAP_WAIT||f->phase==BZT_GAME_FRAME_RENDER_WAIT){
  /* $F282 waits until the original second raster half has transferred.
   * No second player tick, new pad sample, or fake completion is injected. */
  int render_wait=f->phase==BZT_GAME_FRAME_RENDER_WAIT;
  if(f->next_pc!=(render_wait?0xd52eu:0xf282u))return fail(f,-39);
  ZTCpu c={0};c.ram=f->ram;c.rom=f->rom;c.rom_len=(uint32_t)f->size;c.a[6]=0xff8000u;c.step_limit=4096;c.user=f;c.io_write=video_io;c.io_read=video_read;SR_SET(&c,f->sr);
  if(dma_sound_ready(f))return fail(f,-40);
  int rc=bzt_video_dma_half(&c,1);if(rc)return fail(f,-40);
  if(render_wait){int render=render_game_view(f,0x174au,1);if(render<0||render==2)return fail(f,-41);if(!render)draw_game_automap(f,0x174au,0x1750u);}
  else{f->next_pc=0xf35au;draw_game_automap(f,0x174au,0x1750u);}
  f->phase=BZT_GAME_BOUNDARY;
 }else if(f->phase==BZT_GAME_GRAPHICS_WAIT){
  if(cold_graphics_july(f))return fail(f,-26);
 }else if(f->phase==BZT_CHARACTER_FADE||f->phase==BZT_CHARACTER_EXIT_FADE){
  int rc=bzt_fade_vblank(&f->bus,&f->fade);if(rc<0)return fail(f,-20);
  if(rc==1){if(f->phase==BZT_CHARACTER_EXIT_FADE){if(campaign_july_prefix(f))return fail(f,-25);}else{f->phase=BZT_CHARACTER_READY;f->release_gate=1;}}
 }else if(f->phase==BZT_CHARACTER_SCROLL){
  if(bzt_july_character_scroll(&f->bus,(uint16_t)(rd16(f,0xff2a4e)+f->scroll_delta)))return fail(f,-21);
  f->moves++;if(!--f->scroll_left)f->phase=BZT_CHARACTER_READY;
 }else if(f->release_gate){if(!buttons)f->release_gate=0;}
 else if(f->phase==BZT_CHARACTER_READY){
  unsigned edge=buttons&~f->ram[0x32],sel=f->selection;
  if(edge&3){int dir=(edge&1)?1:-1;sel=(sel+5+dir)%5;unsigned panel=rd16(f,0xff2a4c)==0xe102?1:0;
   if(play(f,0x62,1)||bzt_july_character_panel(f->profile,f->rom,f->size,&f->bus,sel,panel))return fail(f,-22);
   f->selection=sel;f->scroll_left=32;f->scroll_delta=8*dir;f->phase=BZT_CHARACTER_SCROLL;f->moves++;
  }else if(edge&0xf0){if(rd8(f,0xff2c36+sel)!=1){if(play(f,0x60,1))return fail(f,-23);}else{if(play(f,0x62,1)||bzt_fade_begin(f->profile,f->rom,f->size,&f->bus,0xff0778,64,4,1,&f->fade))return fail(f,-24);f->phase=BZT_CHARACTER_EXIT_FADE;}}
 }
 else if(f->phase==BZT_MENU_CONFIG){
  BZTOptionsEvent e;if(bzt_options_tick(f->profile,&f->bus,&e))return fail(f,-14);
  f->selection=rd16(f,0xff2a4c);
  if(e.click&&play(f,0x62,1))return fail(f,-15);
  if(e.password){f->phase=BZT_MENU_PASSWORD;f->next_pc=0x29550;}
  if(e.music<0&&stop_all(f))return fail(f,-15);
  if(e.music>0&&play(f,0x41,0))return fail(f,-15);
  if(e.test_sound){unsigned id=rd16(f,0xff2a4e);if(id>=bzt_sound_descriptor_count(f->profile)){f->phase=BZT_MENU_SOUND_UNVERIFIED;f->next_pc=0x821e8;}else{uint16_t flags=rd16(f,0xff0014);if(stop_all(f))return fail(f,-15);wr16(f,0xff0014,15);int rc=play(f,id,1);wr16(f,0xff0014,flags);if(rc)return fail(f,-15);}}
  if(e.redraw){if(bzt_options_draw(f->profile,f->rom,f->size,&f->bus))return fail(f,-16);f->moves++;}
  if(e.exit){if(stop_all(f)||((rd16(f,0xff0014)&1)&&play(f,0x41,0))||begin_menu(f))return fail(f,-17);}
 }
 else{BZTMenuInput e;if(bzt_menu_input_tick(f->profile,&f->bus,&e))return fail(f,-11);f->selection=e.selection;
  if(e.moved){if(bzt_menu_draw_cursor(&f->bus,e.selection)||play(f,e.sound_id,f->profile->revision==BZT_PROTOTYPE_3M))return fail(f,-12);f->moves++;}
  if(e.confirmed){
   if(f->profile->revision!=BZT_PROTOTYPE_3M)f->phase=e.selection?BZT_MENU_OPTIONS:BZT_MENU_START;
   else if(rd16(f,0xff0874)==2){if(bzt_options_prepare(f->profile,f->rom,f->size,&f->bus))return fail(f,-18);f->phase=BZT_MENU_CONFIG;f->selection=5;f->release_gate=1;}
   else if(start_july(f))return fail(f,-19);
  }
 }
 if(f->phase==BZT_GAME_BOUNDARY&&f->next_pc==0x1750u){int rc=live_hud_tail(f);if(rc==-1)return fail(f,-42);}
 /* One NTSC host frame, shared native Z80 and YM/PSG models. No attempt
  * to reproduce sub-frame 68000 bus stalls in this functional runtime. */
 if(audio_frame(f))return -1;
 return f->phase==BZT_MENU_START||f->phase==BZT_MENU_OPTIONS||f->phase==BZT_MENU_PASSWORD||f->phase==BZT_MENU_SOUND_UNVERIFIED||f->phase==BZT_MENU_PARENT||f->phase==BZT_GAME_BOUNDARY;
}
int bzt_frontend_pose(const BZTFrontend*f,ZTR156ScenePose*p,unsigned *heading){
 if(!f||!p||!heading||!bzt_frontend_can_resume(f))return 0;
 const uint8_t*r=f->ram;
 #define W557(o) ((unsigned)r[o]*256u+r[(o)+1])
 *p=(ZTR156ScenePose){W557(0xdfa)/256.0,W557(0xdfc)/256.0,(int16_t)W557(0xe0e)/256.0,(int16_t)W557(0xe10)/256.0,(int16_t)W557(0xe28)/64.0};
 *heading=W557(0xe12);
 #undef W557
 return *heading<512u;
}
/* Use the same native compositing ownership and filter kernels as retail.
 * The geometry-specific world dedither pass requires a BZT render trace;
 * this pass only consumes evidence in the original VDP image. */
static int bzt_present_vdp(const BZTFrontend*f,const ZTNativeMenuVDP*v,const ZTR160Enhancements*e,uint32_t *pixels){
 int gameplay=bzt_frontend_in_gameplay(f);
 int stripe=e&&e->remove_vertical_striping&&gameplay;
 int dither=e&&e->remove_checkerboarding;
 if(!stripe&&!dither)return zt_native_menu_vdp_frame(v,pixels,320,320,224);
 uint16_t owner[320*224];
 if(zt_r205_vdp_frame_owner(v,pixels,owner,320,320,224))return -1;
 uint32_t raw[320*224],mapped[320*224];
 if(dither){uint16_t layers[320*224];memcpy(raw,pixels,sizeof raw);zt_r491_game_dither_map(v,raw,owner,gameplay,layers,mapped);}
 if(stripe){unsigned x,y;
  if(!zt_r209_find_view(v,owner,&x,&y)){
   uint8_t mask[256*80];
   for(unsigned j=0;j<80;j++)for(unsigned i=0;i<256;i++)mask[j*256+i]=(uint8_t)(owner[(y+j)*320+x+i]>=10240u);
   zt_r288_destripe_masked(pixels+y*320+x,320,256,80,mask);
  }
 }
 if(dither)for(size_t i=0;i<320u*224u;i++)pixels[i]=zt_r298_dither_sample(pixels[i],raw[i],mapped[i]);
 return 0;
}
int bzt_frontend_present_frame(const BZTFrontend*f,const ZTR160Enhancements*e,uint32_t pixels[320*224]){
 if(!f||!pixels||bzt_present_vdp(f,&f->vdp,e,pixels))return -1;
 bzt_frontend_kick_overlay(f,pixels);return 0;
}
int bzt_frontend_present_pose_enhanced(const BZTFrontend*f,BZTFrontend*s,const ZTR156ScenePose*prev,unsigned prev_heading,double alpha,const ZTR160Enhancements*e,uint32_t pixels[320*224]){
 ZTR156ScenePose current,pose;unsigned heading;
 if(!s||s==f||!pixels||!prev||!bzt_frontend_pose(f,&current,&heading))return -1;
 if(!zt_r156_interpolate_pose(prev,&current,alpha,&pose))alpha=1.0;
 if(alpha<0)alpha=0;
 if(alpha>1)alpha=1;
 s->profile=f->profile;s->rom=f->rom;s->size=f->size;s->vdp=f->vdp;s->modern=f->modern;
 memcpy(s->ram,f->ram,sizeof s->ram);
 if(alpha<1.0){
  int delta=(int)((heading+768u-prev_heading)&511u)-256;
  unsigned angle=(unsigned)((int)prev_heading+(int)(delta*alpha))&511u;
  wr16(s,0xff0dfau,(uint16_t)(pose.x*256.0));wr16(s,0xff0dfcu,(uint16_t)(pose.y*256.0));
  wr16(s,0xff0e12u,(uint16_t)angle);wr16(s,0xff0e0eu,rd16(s,0x7a4eu+4u*angle));wr16(s,0xff0e10u,rd16(s,0x7a50u+4u*angle));
  wr16(s,0xff0e28u,(uint16_t)(int)(pose.vertical*64.0));wr16(s,0xff0002u,0);
  if(bzt_july_scale(s->profile,s->rom,s->size,s->ram,0)||render_game_view(s,0x174au,0))memcpy(s->ram+0x624a,f->ram+0x624a,10240);
 }
 memcpy(s->vdp.vram+0x20,s->ram+0x624a,10240);
 if(bzt_present_vdp(f,&s->vdp,e,pixels))return -1;
 bzt_frontend_kick_overlay(f,pixels);return 0;
}
int bzt_frontend_present_pose(const BZTFrontend*f,BZTFrontend*s,const ZTR156ScenePose*prev,unsigned heading,double alpha,uint32_t pixels[320*224]){
 return bzt_frontend_present_pose_enhanced(f,s,prev,heading,alpha,NULL,pixels);
}
int bzt_frontend_dump(const char*path,const char*ppm){BZTFrontend*f=calloc(1,sizeof *f);if(!f)return -1;int rc=bzt_frontend_open(f,path,0);for(unsigned i=0;!rc&&f->phase==BZT_MENU_FADE&&i<128;i++)rc=bzt_frontend_step(f,0);if(!rc&&f->phase==BZT_MENU_READY)rc=zt_native_menu_vdp_save_ppm(&f->vdp,ppm,320,224);else rc=-1;bzt_frontend_close(f);free(f);return rc;}

/* Same centered, sprite-occluded presentation as retail R297. The original
 * July direction-1 SAT descriptors refer to tile $4EF in the boot bank. */
unsigned bzt_frontend_kick_overlay(const BZTFrontend *f,uint32_t pixels[320*224]){
 if(!f||!pixels||!f->rom||f->modern.kick_phase<2||f->modern.kick_phase>4)return 0;
 unsigned vx,vy;
 if(zt_r209_find_view(&f->vdp,NULL,&vx,&vy))return 0;
 uint8_t mask[256*80];if(zt_r297_sprite_occlusion(&f->vdp,vx,vy,mask))return 0;
 unsigned phase=f->modern.kick_phase;
 const uint8_t *d=f->rom+0x13708u+8u*(phase-2u);
 unsigned sx=(zt_r292_be16(d+6)&511u),sz=zt_r292_be16(d+2),rw=8u*(((sz>>10)&3u)+1u);
 if(sx<128u)return 0;
 sx-=128u;unsigned left=vx+(256u-rw)/2u,count=0;
 for(unsigned y=vy;y<vy+80u;y++)for(unsigned x=left;x<left+rw;x++){
  if(mask[(y-vy)*256u+x-vx])continue;
  uint32_t c=zt_r292_boot_at_profile(f->rom,f->size,f->vdp.cram,phase,sx+x-left,y,0x13708u,0x15d458u,0x4efu);
  if(c>>24){pixels[y*320u+x]=c;count++;}
 }
 return count;
}

#include "bzt_quicksave_r559.h"
