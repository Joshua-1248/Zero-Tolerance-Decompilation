#include "z80_handshake_r39.h"
#include <string.h>
#define BUSREQ 0x00A11100u
#define COMM 0x00A01B20u
int zt_z80_submit_and_wait_r39(const ZTBus*b,uint32_t max_polls,uint32_t max_retries,ZTZ80HandshakeR39*r){
    uint32_t retry,poll;
    uint8_t busy;
    if(!b||!r||!b->read8||!b->write8||!b->write16||!max_polls||!max_retries)return -1;
    memset(r,0,sizeof(*r));
    /* SR |= 0x0700 restored by original stack pop; bus callback is optional. */
    for(retry=0;retry<max_retries;retry++){
        b->write16(b->context,BUSREQ,0x0100u);r->requests++;
        busy=1u;
        for(poll=0;poll<max_polls;poll++){
            busy=(uint8_t)(b->read8(b->context,BUSREQ)&1u);
            r->poll_reads++;
            if(!busy)break;
        }
        if(busy)return -2;/* Host limit, original loops forever. */
        b->write8(b->context,COMM,1u);
        busy=b->read8(b->context,COMM+1u);
        b->write16(b->context,BUSREQ,0u);
        if(!busy)return 0;
        r->refusals++;
        /* DBF D0=0x44: 0x45 (69) original iterations, no CPU-cycle claim. */
        r->delay_iterations+=69u;
    }
    return -3;/* Host retry limit only. */
}
