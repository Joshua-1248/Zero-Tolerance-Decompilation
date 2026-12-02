#ifndef BZT_MAP_H
#define BZT_MAP_H
#include "bzt_native.h"
#define BZT_MAX_FLOORS 32u
/* Beyond's header stores a variable-size, byte-per-cell map per floor.
 * The ROM offsets are relative to its region header, NOT to ZMAP. */
typedef struct {uint8_t width,height;uint16_t source_offset,packed_offset;} BZTFloor;
typedef struct {
 uint32_t base, payload, aux_start, aux_end, next_pc;
 unsigned region, floor_count, packed_bytes, aux_records;
 uint16_t tail_offset[3];
 BZTFloor floors[BZT_MAX_FLOORS];
} BZTMap;
unsigned bzt_region_count(const BZTProfile*p);
int bzt_map_inspect(const BZTProfile*p,const uint8_t*rom,size_t size,unsigned region,BZTMap*out);
/* Executes loader prefix through the final packed-floor copy. All reads
 * validated before writing, with retail-incompatible RAM offsets isolated. */
int bzt_map_load_prefix(const BZTProfile*p,const uint8_t*rom,size_t size,unsigned region,uint8_t ram[65536],BZTMap*out);
typedef struct {
 unsigned floor,width,height,packed_offset,spawn_index;
 unsigned window_x,window_y,local_x_q8,local_y_q8;
 unsigned marker_found,marker_outside_floor;
 uint32_t next_pc,window_helper;
} BZTFloorState;
/* The original scan has an inclusive DBF bound (one extra cell). Preserve
 * that behavior and distinguish it from a marker within the actual floor. */
int bzt_floor_select_prefix(const BZTProfile*p,const BZTMap*map,unsigned floor,uint8_t ram[65536],BZTFloorState*out);
/* Map-only tail of the window helper. It copies 32x32 bytes with the original
 * width-based stride, even for smaller floors. Actor translation is separate. */
int bzt_floor_copy_window(const BZTProfile*p,const BZTMap*map,const BZTFloorState*floor,uint8_t ram[65536]);
/* July $976BC window relocation and $973C4..$974BE floor statistics.
 * D2/D3 at entry are the caller's prior-origin operands (not necessarily
 * actual old origins: cold $972CE supplies its local Q8.8 coordinates).
 * Transactional on invalid linked-list addresses; no actor AI is executed. */
int bzt_july_floor_finish(const BZTProfile*,const BZTMap*,const BZTFloorState*,uint16_t d2,uint16_t d3,uint8_t ram[65536]);
/* $97836: load fourteen region-specific ROM resource pointers. */
int bzt_july_region_resources(const BZTProfile*,const uint8_t*,size_t,unsigned,uint8_t ram[65536]);
/* $977A4/$977DC: original local window cell -> persistent map and paired
 * 8 KiB word/byte metadata locations. Bounded host helpers. */
int bzt_july_window_cell(const uint8_t ram[65536],unsigned local_cell,unsigned *packed,unsigned *metadata);
int bzt_july_store_window_cell(uint8_t ram[65536],unsigned local_cell);
#endif
