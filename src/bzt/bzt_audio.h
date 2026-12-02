#ifndef BZT_AUDIO_H
#define BZT_AUDIO_H
#include "bzt_native.h"
#include "native_z80_r164.h"
/* Shared original Z80 code, with prototype-specific cartridge data offsets.
 * Caller must have identified its ROM before constructing a runtime. */
int bzt_z80_load(const BZTProfile *p,const uint8_t *rom,size_t size,ZTZ80 *z,int program);
int bzt_z80_attach_driver(const BZTProfile *p,const uint8_t *rom,size_t size,ZTZ80 *z);
int bzt_z80_run(ZTZ80 *z);
#endif
