#include "native_menu_vdp.h"
#include <stdio.h>
#include <stdlib.h>
int main(void){ZTNativeMenuVDP *v=calloc(1,sizeof *v);if(!v)return 2;zt_native_menu_vdp_reset(v);zt_native_menu_vdp_fifo_enable(v);v->reg[1]=0x44;zt_native_menu_vdp_control(v,0x4000);zt_native_menu_vdp_control(v,0);zt_native_menu_vdp_fifo_write(v,0xabcd,0);zt_native_menu_vdp_control(v,0);zt_native_menu_vdp_control(v,0);uint16_t w=zt_native_menu_vdp_data_read(v);printf("read=%04x queued=%u\n",w,v->fifo_count);free(v);return w!=0xabcd;}
