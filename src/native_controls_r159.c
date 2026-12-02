#include "native_controls_r159.h"
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void zt_r159_controls_defaults(ZTR159Controls *c){
    /* X11 keysyms (ASCII and standard special-key values). */
    static const unsigned long keys[ZT_R159_ACTIONS]={
       'w','s','a','d',0xff51ul,0xff53ul,' ',0xffe3ul,'f','e',0xff09ul,'q','r','v',0xffc2ul,0xffc6ul,'=','-','l','n','b','t'};
    static const int pads[ZT_R159_ACTIONS]={
       -1,-1,-1,-1,-1,-1,0,1,2,3,7,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1};
    if(!c)return;
    memset(c,0,sizeof(*c));
    c->scheme=ZT_R159_ORIGINAL;
    memcpy(c->key,keys,sizeof(keys));
    memcpy(c->pad,pads,sizeof(pads));
    c->move_x_axis=0;c->move_y_axis=1;c->look_x_axis=3;
    c->deadzone_percent=30;
}
const char *zt_r159_action_name(unsigned a){
    static const char *names[]={"Move forward","Move backward","Strafe left",
      "Strafe right","Turn left","Turn right","Jump","Crouch",
      "Fire","Next item/weapon","Automap / pause","Quick Turn (180 CW)","Previous item/weapon","Quick Kick","Quicksave","Quickload","Automap Zoom In","Automap Zoom Out",
      "Toggle Flashlight","Toggle Night Vision","Toggle Bio-Scanner","Toggle Selected Item"};
    return a<ZT_R159_ACTIONS?names[a]:"Invalid";
}
static int joystick_down(const ZTHostGamepadR151 *p,int token){
    if(!p||!p->enabled||p->fd<0)return 0;
    if(zt_host_pad_binding_down(token,p))return 1;
    return token>=0&&token<ZT_HOST_PAD_BUTTONS&&p->tap_buttons[token]!=0;
}
unsigned zt_r368_pad_edge(const ZTHostGamepadR151 *pad,int token,unsigned *held){
    unsigned down=0,tap=0;
    if(!held)return 0;
    if(pad&&pad->enabled&&pad->fd>=0&&token!=-1){
        down=zt_host_pad_binding_down(token,pad)!=0;
        tap=token>=0&&token<ZT_HOST_PAD_BUTTONS&&pad->tap_buttons[token]!=0;
    }
    unsigned edge=(down&&!*held)||tap;
    *held=down;return edge;
}
static int axis_value(const ZTHostGamepadR151 *p,int axis){
    if(!p||!p->enabled||p->fd<0||axis<0||axis>=p->axis_count||
       axis>=ZT_HOST_PAD_AXES)return 0;
    return p->axes[axis];
}
/* "Modern" is independent movement targets, NOT a Genesis A+direction
 * button combo.  The original pad remains the only path for FIRE/NEXT/MAP,
 * which use actual Genesis B/C/Start bits 4,5,7 respectively. */
static int zt_r160_axis_scaled(const ZTHostGamepadR151 *p,int axis,int deadzone){
    int v=axis_value(p,axis),mag=v<0?-v:v,threshold;
    if(deadzone<0)deadzone=0;
    if(deadzone>90)deadzone=90;
    threshold=deadzone*32767/100;
    if(mag<=threshold)return 0;
    if(mag>32767)mag=32767;
    mag=(mag-threshold)*32767/(32767-threshold);
    return v<0?-mag:mag;
}
static int zt_r160_clamp_axis(int value){
    if(value>32767)return 32767;
    if(value< -32767)return -32767;
    return value;
}
void zt_r160_modern_sample(const ZTR159Controls *c,
              const unsigned char pressed[ZT_R159_ACTIONS],
              const ZTHostGamepadR151 *pad, ZTR160Motion *motion,
              uint8_t *genesis_bits){
    unsigned char a[ZT_R159_ACTIONS]={0};
    int move_x,move_y,look_x;
    if(motion)memset(motion,0,sizeof(*motion));
    if(genesis_bits)*genesis_bits=0;
    if(!c||!pressed||!motion||!genesis_bits)return;
    for(unsigned i=0;i<ZT_R159_ACTIONS;i++)
        a[i]=(unsigned char)(pressed[i]!=0 || joystick_down(pad,c->pad[i]));
    move_x=zt_r160_axis_scaled(pad,c->move_x_axis,c->deadzone_percent);
    move_y=zt_r160_axis_scaled(pad,c->move_y_axis,c->deadzone_percent);
    look_x=zt_r160_axis_scaled(pad,c->look_x_axis,c->deadzone_percent);
    motion->enabled=1;
    motion->forward=(int16_t)zt_r160_clamp_axis((a[ZT_R159_FORWARD]?32767:0)-
                        (a[ZT_R159_BACKWARD]?32767:0)-move_y);
    motion->lateral=(int16_t)zt_r160_clamp_axis((a[ZT_R159_STRAFE_RIGHT]?32767:0)-
                        (a[ZT_R159_STRAFE_LEFT]?32767:0)+move_x);
    motion->turn=(int16_t)zt_r160_clamp_axis((a[ZT_R159_TURN_RIGHT]?32767:0)-
                        (a[ZT_R159_TURN_LEFT]?32767:0)+look_x);
    motion->turn_source=(a[ZT_R159_TURN_RIGHT]||a[ZT_R159_TURN_LEFT])?
        ZT_TURN_DIGITAL:look_x?ZT_TURN_ANALOG:ZT_TURN_NEUTRAL;
    motion->jump=a[ZT_R159_JUMP];
    motion->crouch=a[ZT_R159_CROUCH];
    motion->quick_turn=a[ZT_R159_QUICK_TURN];
    motion->previous=a[ZT_R159_PREVIOUS]&&!a[ZT_R159_NEXT];
    motion->quick_kick=a[ZT_R159_QUICK_KICK];
    if(a[ZT_R159_FIRE])*genesis_bits|=0x10u; /* original Genesis B */
    if(a[ZT_R159_NEXT])*genesis_bits|=0x20u; /* original Genesis C */
    if(a[ZT_R159_MAP])*genesis_bits|=0x80u; /* original Start */
}
uint8_t zt_r159_modern_bits(const ZTR159Controls *c,
              const unsigned char pressed[ZT_R159_ACTIONS],
              const ZTHostGamepadR151 *pad){
    ZTR160Motion motion;
    uint8_t bits;
    zt_r160_modern_sample(c,pressed,pad,&motion,&bits);
    return bits;
}
static int parse_long(const char *s,long *out){
    char *end;long n;
    errno=0;n=strtol(s,&end,0);
    if(errno||end==s)return -1;
    while(*end==' '||*end=='\r'||*end=='\t')end++;
    if(*end!='\n'&&*end!='\0')return -1;
    *out=n;return 0;
}
int zt_r159_controls_load(ZTR159Controls *c,const char *path){
    FILE *f;char line[160];unsigned new_keys_seen=0;
    if(!c||!path)return -1;
    f=fopen(path,"r");if(!f)return -1;
    while(fgets(line,sizeof(line),f)){
        char *eq=strchr(line,'=');long val;unsigned idx;
        if(!eq)continue;
        *eq++='\0';if(parse_long(eq,&val)!=0)continue;
        if(!strcmp(line,"scheme")&&(val==0||val==1))c->scheme=(int)val;
        else if(!strcmp(line,"move_x")&&val>=0&&val<ZT_HOST_PAD_AXES)c->move_x_axis=(int)val;
        else if(!strcmp(line,"move_y")&&val>=0&&val<ZT_HOST_PAD_AXES)c->move_y_axis=(int)val;
        else if(!strcmp(line,"look_x")&&val>=0&&val<ZT_HOST_PAD_AXES)c->look_x_axis=(int)val;
        else if(!strcmp(line,"deadzone")&&val>=10&&val<=60)c->deadzone_percent=(int)val;
        else if(sscanf(line,"key%u",&idx)==1 && idx<ZT_R159_ACTIONS &&
                !strncmp(line,"key",3) && val>=0&&val<=0x10ffffl){
            c->key[idx]=(unsigned long)val;
            if(idx>=ZT_R159_TOGGLE_FLASHLIGHT)new_keys_seen|=1u<<(idx-ZT_R159_TOGGLE_FLASHLIGHT);
        }
        else if(sscanf(line,"pad%u",&idx)==1 && idx<ZT_R159_ACTIONS &&
                !strncmp(line,"pad",3) && val>=-(2*ZT_HOST_PAD_AXES+1) &&
                val<ZT_HOST_PAD_BUTTONS)c->pad[idx]=(int)val;
    }
    fclose(f);
    /* Older configs retain their existing bindings even if one uses a new default. */
    for(unsigned i=ZT_R159_TOGGLE_FLASHLIGHT;i<ZT_R159_ACTIONS;i++){
        if((new_keys_seen&(1u<<(i-ZT_R159_TOGGLE_FLASHLIGHT)))||!c->key[i])continue;
        for(unsigned j=0;j<ZT_R159_ACTIONS;j++)if(i!=j&&c->key[i]==c->key[j]){c->key[i]=0;break;}
    }
    return 0;
}
int zt_r159_controls_save(const ZTR159Controls *c,const char *path){
    FILE *f;if(!c||!path)return -1;
    f=fopen(path,"w");if(!f)return -1;
    if(fprintf(f,"# Zero Tolerance R159 AVP-style Modern controls\n"
       "scheme=%d\nmove_x=%d\nmove_y=%d\nlook_x=%d\ndeadzone=%d\n",
       c->scheme,c->move_x_axis,c->move_y_axis,c->look_x_axis,
       c->deadzone_percent)<0){fclose(f);return -1;}
    for(unsigned i=0;i<ZT_R159_ACTIONS;i++)
        if(fprintf(f,"key%u=%lu\npad%u=%d\n",i,c->key[i],i,c->pad[i])<0){
            fclose(f);return -1;
        }
    return fclose(f)==0?0:-1;
}
