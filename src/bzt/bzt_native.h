#ifndef BZT_NATIVE_H
#define BZT_NATIVE_H
#include <stddef.h>
#include <stdint.h>
#include "reset_reference.h"
#include "controller_r3.h"
typedef enum { BZT_UNKNOWN=0, BZT_PROTOTYPE_3M=1, BZT_JUNE_23=2 } BZTRevision;
typedef struct { BZTRevision revision; const char *label; size_t size; const char *sha256; uint32_t rng_entry, controller_entry, vdp_table_a, vdp_table_b; } BZTProfile;
const BZTProfile *bzt_profile(BZTRevision revision);
const BZTProfile *bzt_identify_file(const char *path);
const BZTProfile *bzt_find_rom(char *path,size_t capacity);
uint32_t bzt_step_seed(uint32_t seed);
uint8_t bzt_controller_decode(uint8_t a,uint8_t b);
int bzt_controller_probe(const ZTBus *bus, ZTControllerResult *out);
int bzt_read_vdp_table(const BZTProfile *profile,const uint8_t *rom,size_t size,unsigned alternate,uint16_t words[19]);
int bzt_probe(const char *path, char *status,size_t capacity);
#endif
