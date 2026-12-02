#ifndef ZT_NATIVE_ITEMS_R367_H
#define ZT_NATIVE_ITEMS_R367_H
#include <stdint.h>
struct ZTR158Game;struct ZTCpu;
enum {ZT_R367_GRANT=1,ZT_R367_ALL=2,ZT_R367_TOGGLE=3,ZT_R368_TOGGLE_SELECTED=4};
enum {ZT_R367_OK=1,ZT_R367_REFUSED=2};
static inline int zt_r367_weapon(unsigned k){return k==2||k==7||k==8||k==10||k==11||k==12||k==13||k==14;}
static inline int zt_r367_item(unsigned k){return k>=1&&k<=14&&!zt_r367_weapon(k);}
static inline int zt_r367_consumable(unsigned k){return zt_r367_item(k)||k==2||k==7;}
static inline int zt_r368_toggleable(unsigned k){return k==1||k==6||k==9;}
int zt_r367_request(struct ZTR158Game *,unsigned,unsigned);
int zt_r367_toggle_cpu(struct ZTCpu *,unsigned);
void zt_r367_service(struct ZTR158Game *);
int zt_r367_skip_debit(struct ZTCpu *,unsigned);
void zt_r367_fractional_protect(struct ZTCpu *);
#endif
