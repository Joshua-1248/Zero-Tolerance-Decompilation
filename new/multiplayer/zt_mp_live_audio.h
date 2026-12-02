#ifndef ZT_MP_LIVE_AUDIO_H
#define ZT_MP_LIVE_AUDIO_H
#include "zt_mp_view.h"
typedef struct { ZTR158Game *game; ZtMpCombatAudioCursor cursor; uint64_t commands,mute_pain,ambient_changes; int failed; } ZtMpLiveAudio;
int zt_mp_live_audio_init(ZtMpLiveAudio *,ZTR158Game *,const char *wav,int device);
int zt_mp_live_audio_ambient(ZtMpLiveAudio *,unsigned desired);
int zt_mp_live_audio_tick(ZtMpLiveAudio *,const ZtMpCombatWorld *,unsigned subject);
unsigned zt_mp_audio_options_get(const ZTR158Game *);
int zt_mp_audio_options_set(ZTR158Game *,unsigned);
#endif
