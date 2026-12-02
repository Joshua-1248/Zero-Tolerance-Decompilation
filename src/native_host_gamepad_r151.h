#ifndef ZT_NATIVE_HOST_GAMEPAD_R151_H
#define ZT_NATIVE_HOST_GAMEPAD_R151_H
#include <stddef.h>
#include <stdint.h>

/* Host-only control adapter. The cartridge's active-high U,D,L,R,B,C,A,Start
 * bits and recovered 68000 input processing are unchanged. Binding tokens
 * deliberately follow AVP Jaguar PC's pc_joybinding.h encoding:
 * -1 unbound; >=0 physical button; -2,-3 axis 0 -/+; -4,-5 axis 1 -/+.
 * A signed axis crosses 60% travel to count as a digital button. */
#define ZT_HOST_PAD_AXES 16
#define ZT_HOST_PAD_BUTTONS 64
#define ZT_HOST_PAD_ACTIONS 8

typedef struct {
    int fd, enabled, axis_count, button_count;
    char path[64], name[128];
    int binding[ZT_HOST_PAD_ACTIONS];
    int16_t axes[ZT_HOST_PAD_AXES], prev_axes[ZT_HOST_PAD_AXES];
    unsigned char buttons[ZT_HOST_PAD_BUTTONS], prev_buttons[ZT_HOST_PAD_BUTTONS];
    unsigned char tap_buttons[ZT_HOST_PAD_BUTTONS];
    unsigned retry_frames;
} ZTHostGamepadR151;

enum {
    ZT_PAD_UP,ZT_PAD_DOWN,ZT_PAD_LEFT,ZT_PAD_RIGHT,
    ZT_PAD_B,ZT_PAD_C,ZT_PAD_A,ZT_PAD_START
};
void zt_host_pad_init(ZTHostGamepadR151 *p);
void zt_host_pad_close(ZTHostGamepadR151 *p);
int zt_host_pad_scan(ZTHostGamepadR151 *p);
int zt_host_pad_cycle(ZTHostGamepadR151 *p,int direction);
void zt_host_pad_poll(ZTHostGamepadR151 *p);
/* Supports synthetic events in ROM-free tests without touching device files. */
void zt_host_pad_event(ZTHostGamepadR151 *p,unsigned type,
                       unsigned number,int16_t value);
int zt_host_pad_binding_down(int token,const ZTHostGamepadR151 *p);
uint8_t zt_host_pad_bits(const ZTHostGamepadR151 *p);
/* Return 1 and the token for a new button/axis edge, else 0. */
int zt_host_pad_capture(const ZTHostGamepadR151 *p,int *token);
const char *zt_host_pad_action_name(unsigned action);
int zt_host_pad_binding_name(int token,char *buffer,size_t capacity);
int zt_host_pad_load(ZTHostGamepadR151 *p,const char *path);
int zt_host_pad_save(const ZTHostGamepadR151 *p,const char *path);
#endif
