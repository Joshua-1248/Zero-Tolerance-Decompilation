#include "native_original_sound_r147.h"
#include <string.h>

static int defer_original_helper(void *opaque, const ZTBus *bus,
                     uint32_t pc, const uint32_t *args, size_t count) {
    ZTR147AudioTrace *t=(ZTR147AudioTrace *)opaque;
    ZTR147AudioEvent *e;
    (void)bus;
    if (!t || count>4u || (count && !args))return -1;
    if(t->deferred>=ZT_R147_AUDIO_EVENTS){++t->overflow;return -1;}
    e=&t->event[t->deferred++];
    e->pc=pc;e->argc=(unsigned)count;
    memset(e->args,0,sizeof(e->args));
    for(size_t i=0u;i<count;++i)e->args[i]=args[i];
    return 0;
}
int zt_native_original_sound_c615a(const ZTBus *bus, uint16_t sound,
                                   ZTR147AudioTrace *trace) {
    ZTAudioDispatchResultR38 result;
    int rc;
    if(!bus || !trace || trace->deferred>ZT_R147_AUDIO_EVENTS)return -1;
    /* Original routine invokes at most three hardware helpers. Preflight the
     * maximum before any RAM changes (e.g. channel rotation) take place. */
    if(trace->deferred>ZT_R147_AUDIO_EVENTS-3u) {
        ++trace->overflow;return -2;
    }
    rc=zt_audio_dispatch_r38(bus,(uint32_t)sound,
                             defer_original_helper,trace,&result);
    if(rc!=0)return -3;
    ++trace->dispatched;
    trace->last_sound_id=sound;
    trace->last_sound_class=result.sound_class;
    return 0;
}
