#include "tile_events_r14.h"
#include <string.h>

/* Explicit 68000 signed WORD arithmetic without signed shift UB. */
static int32_t w(int32_t x) {
    const uint32_t bits=(uint32_t)x&65535u;
    return bits>=32768u?(int32_t)bits-65536:(int32_t)bits;
}
static uint16_t bits(int32_t x){return (uint16_t)((uint32_t)x&65535u);}
static int32_t asr1(int32_t x){
    x=w(x);return x>=0?x/2:-((-x+1)/2);
}
static uint16_t center(uint16_t p){return (uint16_t)((p&0xff00u)|0x80u);}

int32_t zt_approx_distance_r14(int32_t dx,int32_t dy){
    int32_t x=w(dx),y=w(dy),big;
    if(x<0)x=w(-x); /* NEG.W -32768 remains 0x8000 */
    if(y<0)y=w(-y);
    big=(bits(x)<bits(y))?y:x; /* BCC unsigned at D7D0 */
    return asr1(w(w(x+y)+big));
}

static int32_t center_delta_scaled(int32_t delta,uint16_t scale,int32_t divisor){
    uint16_t v=(uint16_t)((uint32_t)bits(delta)<<((scale==48u)?4u:5u));
    const uint16_t tripled=(uint16_t)((uint16_t)(v<<1)+v);
    /* EXT.L and signed DIVS.W. 68000 truncates quotients toward zero. */
    return w(tripled)/divisor;
}
static void center_attract(ZTTileEventStateR13 *s,unsigned event_id){
    const int32_t x=w(s->x),y=w(s->y);
    const int32_t cx=w(center(bits(x))),cy=w(center(bits(y)));
    const int32_t dx=w(x-cx),dy=w(y-cy);
    const int32_t distance=zt_approx_distance_r14(dx,dy);
    const uint16_t max_distance=(event_id==2u)?0x28u:0x58u;
    int32_t divisor;
    if(bits(distance)>=max_distance)return; /* CMP.W + BCC unsigned */
    divisor=w(distance+1);
    s->x=w(cx+center_delta_scaled(dx,event_id==2u?48u:96u,divisor));
    s->y=w(cy+center_delta_scaled(dy,event_id==2u?48u:96u,divisor));
}

static int event_neighbor(const ZTTileEventSelectionR13 *e,
                          const ZTTileEventWorldR14 *world,
                          unsigned *target_event){
    const ZTMapCollisionR11 *map;
    const int32_t i=e->cell_index;
    int32_t check[3];
    uint8_t p[3];
    unsigned j;
    if(!world||(map=world->map)==NULL||!map->grid||!map->property||!target_event)
        return ZT_TILE_INVALID;
    /* Original A0+1/A0-1/A0+32/A0-32 addressing; refuse host OOB.
     * Original ROM assumes the level's active grid is appropriately padded. */
    if(e->event_id==9u){check[0]=i+1;check[1]=i-1;check[2]=i+32;}
    else {check[0]=i-1;check[1]=i+1;check[2]=i-32;}
    /* ROM handlers short-circuit after each comparison; only inspect the
     * second/third neighbor if the earlier one did not match. */
    for(j=0;j<3;j++){
        if(check[j]<0||(size_t)check[j]>=map->grid_length)return ZT_TILE_INVALID;
        p[j]=map->property[map->grid[check[j]]];
        if(j==0 && p[j]==0x17u){*target_event=5u;return ZT_TILE_APPLIED;}
        if(j==1 && p[j]==0x3fu){*target_event=6u;return ZT_TILE_APPLIED;}
        if(j==2 && p[j]==0x47u){*target_event=8u;return ZT_TILE_APPLIED;}
    }
    *target_event=7u;
    return ZT_TILE_APPLIED;
}

static int mutate_tile(ZTTileEventStateR13 *s,
                       const ZTTileEventSelectionR13 *e,
                       ZTTileEventWorldR14 *world){
    const ZTMapCollisionR11 *map;
    uint32_t address,changed;
    uint8_t old,previous_at_target,replacement,packet[9],*tile;
    ZTMapMutationRecordR14 *rec;
    if(!world||(map=world->map)==NULL||!world->mutable_grid||
       map->grid!=(const uint8_t*)world->mutable_grid||!world->fallback_tile||
       e->cell_index<0||(size_t)e->cell_index>=map->grid_length||
       world->record_count>ZT_EVENT_RECORD_CAPACITY_R14||
       world->grid_bus_address>0xffffffu-((uint32_t)e->cell_index))
        return ZT_TILE_INVALID;
    /* Both B25E and B29A exit without any writes at the end of the
     * original FF0EC6..FF0FA5 record buffer. Event 12 uses a remote
     * common RTS at 013298 for the same branch. */
    if(world->record_count==ZT_EVENT_RECORD_CAPACITY_R14)return ZT_TILE_NONE;
    address=world->grid_bus_address+(uint32_t)e->cell_index;
    old=world->mutable_grid[e->cell_index];
    replacement=e->event_id==11u?world->event11_replacement:world->event12_replacement;
    /* A0 is replaced by FFCCD6 if not in this original RAM range. */
    if(address>=0x00FF7CD6u&&address<0x00FFBCD6u){
        changed=address;tile=&world->mutable_grid[e->cell_index];
    }else {changed=0x00FFCCD6u;tile=world->fallback_tile;}
    rec=&world->records[world->record_count];
    rec->cell_bus_address=address;
    rec->event_type=0x20u;
    rec->previous_tile=old;
    previous_at_target=*tile;
    *tile=replacement;
    if(world->on_change)world->on_change(world->hook_context,changed,previous_at_target,replacement);
    else world->missing_external_hooks|=1u;
    world->map_changed=1u;
    rec->x_tile_origin=(uint16_t)(bits(s->x)&0xff00u);
    rec->y_tile_origin=(uint16_t)(bits(s->y)&0xff00u);
    rec->zero=0;
    rec->player_slot=world->player_slot;
    if(world->on_sound)world->on_sound(world->hook_context,0x67u);
    else world->missing_external_hooks|=2u;
    ++world->record_count;
    if(world->link_enabled){
        /* Original FF0FFA..FF1002 transmission record prepared at B30C. */
        packet[0]=0x0au;packet[1]=rec->player_slot;
        packet[2]=(uint8_t)(rec->x_tile_origin>>8);
        packet[3]=(uint8_t)(rec->y_tile_origin>>8);
        packet[4]=(uint8_t)(address>>24);
        packet[5]=(uint8_t)(address>>16);
        packet[6]=(uint8_t)(address>>8);
        packet[7]=(uint8_t)address;
        packet[8]=(uint8_t)rec->event_type;
        if(world->on_transmit)world->on_transmit(world->hook_context,packet,sizeof(packet));
        else world->missing_external_hooks|=4u;
    }
    return ZT_TILE_APPLIED;
}

int zt_tile_event_apply_r14(ZTTileEventStateR13 *s,
                            const ZTTileEventSelectionR13 *e,
                            ZTTileEventWorldR14 *world){
    unsigned direction;
    ZTTileEventSelectionR13 delegated;
    if(!s||!e||e->event_id>12u||
       (e->event_id&&e->handler_pc!=zt_tile_event_handlers_r13[e->event_id-1u]))
        return ZT_TILE_INVALID;
    switch(e->event_id){
    case 2:case 4:
        center_attract(s,e->event_id);
        return ZT_TILE_APPLIED;
    case 9:case 10:
        if(event_neighbor(e,world,&direction)!=ZT_TILE_APPLIED)return ZT_TILE_INVALID;
        memset(&delegated,0,sizeof(delegated));
        delegated.event_id=(uint8_t)direction;
        delegated.handler_pc=zt_tile_event_handlers_r13[direction-1u];
        return zt_tile_event_apply_r13(s,&delegated);
    case 11:case 12:return mutate_tile(s,e,world);
    default:return zt_tile_event_apply_r13(s,e);
    }
}
int zt_tile_event_dispatch_r14(ZTTileEventStateR13 *s,
                               ZTTileEventWorldR14 *world,
                               ZTTileEventSelectionR13 *out){
    ZTTileEventSelectionR13 selected;
    if(!s||!world)return ZT_TILE_INVALID;
    if(zt_tile_event_select_r13(world->map,s->x,s->y,&selected)!=0)
        return ZT_TILE_INVALID;
    if(out)*out=selected;
    return zt_tile_event_apply_r14(s,&selected,world);
}
