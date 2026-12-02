#ifndef ZT_MP_PAD_H
#define ZT_MP_PAD_H
#include <stdint.h>
typedef struct { int fd; int16_t axis[32]; uint64_t buttons; } ZtMpPad;
void zt_mp_pad_open(ZtMpPad *,const char *);
void zt_mp_pad_poll(ZtMpPad *);
void zt_mp_pad_close(ZtMpPad *);
uint8_t zt_mp_pad_game(const ZtMpPad *);
unsigned zt_mp_pad_token(const ZtMpPad *,int token);
#endif
