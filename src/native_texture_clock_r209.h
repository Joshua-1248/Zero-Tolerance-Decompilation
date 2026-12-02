#ifndef ZT_NATIVE_TEXTURE_CLOCK_R209_H
#define ZT_NATIVE_TEXTURE_CLOCK_R209_H
/* Pure original $23C2 animated-list transformation. Call on disposable RAM
 * or commit transactionally after validation; never on unvalidated live RAM. */
#include <stdint.h>
static inline uint16_t zt_r209_tex_word(const uint8_t *r,unsigned a){return (uint16_t)((r[a]<<8)|r[a+1u]);}
static inline void zt_r209_tex_put(uint8_t *r,unsigned a,unsigned v){r[a]=(uint8_t)(v>>8);r[a+1u]=(uint8_t)v;}
static inline int zt_r209_texture_apply(uint8_t *r){
    unsigned p=0xbcd6u;
    for(unsigned entry=0;entry<2048u;entry++){
        if(p>0xccd4u)return -1;
        unsigned len=zt_r209_tex_word(r,p);
        if(!len)return 0;
        if(len<6u||(len&1u)||len>0xccd4u-p)return -1;
        r[p+2u]--;
        if(!r[p+2u]){
            r[p+2u]=r[p+3u];
            int q=(int)p+(int16_t)zt_r209_tex_word(r,p+4u);
            /* Original list is an entry-relative sequence of destination/value
             * pairs followed by a negative sentinel and the next offset. */
            for(unsigned item=0;item<2048u;item++){
                if(q<(int)p+6||q+4>(int)(p+len)|| (q&1))return -1;
                int dest=(int16_t)zt_r209_tex_word(r,(unsigned)q);
                unsigned val=zt_r209_tex_word(r,(unsigned)q+2u);q+=4;
                if(dest<0){zt_r209_tex_put(r,p+4u,val);break;}
                if((dest&1)||dest>0x17fe)return -1;
                zt_r209_tex_put(r,0x63c6u+(unsigned)dest,val);
                if(item==2047u)return -1;
            }
        }
        p+=len;
    }
    return -1;
}
#endif
