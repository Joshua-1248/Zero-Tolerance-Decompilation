#ifndef BZT_FRONTEND_MENU_H
#define BZT_FRONTEND_MENU_H
#include "bzt_native.h"
/* Native fade entry variants: 16 or 64 colours. Host drives one VBlank at
 * a time, after its own interrupt work. No busy wait or artificial frame. */
typedef struct { uint32_t source; unsigned colours,delay,remaining,frames,updates,iterations; int fade_out,done; } BZTFade;
int bzt_fade_begin(const BZTProfile *,const uint8_t *,size_t,const ZTBus *,uint32_t source,unsigned colours,unsigned delay,int fade_out,BZTFade *);
int bzt_fade_vblank(const ZTBus *,BZTFade *);
/* After menu fade: upload native group 1 and clear the two menu fields. */
int bzt_menu_after_fade(const BZTProfile *,const uint8_t *,size_t,const ZTBus *);
/* Original two-row tile glyph writer and menu SAT cursor. */
int bzt_menu_draw_choices(const BZTProfile *,const uint8_t *,size_t,const ZTBus *,unsigned selection);
int bzt_menu_draw_cursor(const ZTBus *,unsigned selection);
/* Native menu input logic only: events request the original sound/cursor
 * rendering helpers; these are not yet an integrated frontend. */
typedef struct { unsigned selection; int moved,confirmed; unsigned sound_id; } BZTMenuInput;
int bzt_menu_input_begin(const BZTProfile *,const ZTBus *);
int bzt_menu_input_tick(const BZTProfile *,const ZTBus *,BZTMenuInput *);
typedef struct {int redraw,click,password,music,test_sound,exit;} BZTOptionsEvent;
int bzt_options_prepare(const BZTProfile*,const uint8_t*,size_t,const ZTBus*);
int bzt_options_draw(const BZTProfile*,const uint8_t*,size_t,const ZTBus*);
int bzt_options_tick(const BZTProfile*,const ZTBus*,BZTOptionsEvent*);
int bzt_july_password_prefix(const BZTProfile*,const uint8_t*,size_t,const ZTBus*,uint32_t*);
int bzt_july_character_prepare(const BZTProfile*,const uint8_t*,size_t,const ZTBus*);
int bzt_july_character_panel(const BZTProfile*,const uint8_t*,size_t,const ZTBus*,unsigned,unsigned);
int bzt_july_character_scroll(const ZTBus*,unsigned);
#endif
