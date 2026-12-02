#ifndef BZT_CARDINAL_R529_H
#define BZT_CARDINAL_R529_H
#include "native_shared_cardinal_r529.h"
/* July-specific addresses only. Scan, arithmetic and record handling live
 * in the existing engine's common cardinal implementation. */
static inline ZTCardinalLayout bzt_cardinal_layout(unsigned dir){
 static const uint32_t pc[]={0xc3f0,0xc528,0xc48c,0xc5c0};
 static const int bound[]={-29092,-29088,-29090,-29086};
 static const uint32_t faces[4][3]={{0xd016,0xd082,0xcea6},{0xd016,0xd0f2,0xceea},{0xd0f2,0xcfac,0xce68},{0xcfac,0xd082,0xcf2a}};
 return (ZTCardinalLayout){pc[dir],-29152,bound[dir],-29022,-29164,-29162,7402,-29034,-17058,dir,{faces[dir][0],faces[dir][1],faces[dir][2]}};
}
#endif
