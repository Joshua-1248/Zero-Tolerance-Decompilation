#!/usr/bin/env python3
"""Compile the production frame-key comparison in isolation. This is a
key-policy regression, not an X11 or rendered-pixel comparison."""
import pathlib, subprocess, tempfile, sys
root=pathlib.Path(__file__).resolve().parents[1]
s=(root/'src/gui_x11.c').read_text()
a=s.index('typedef struct {\n    uint64_t scene,texture,ownership')
b=s.index('} R217OverlayKey;',a)+len('} R217OverlayKey;')
c=s.index('static int r217_key_equal(');d=s.index('/* The completed image',c)
mp=s[s.index('static void r403_mp_draw_view(ZTR147CharacterView *v,XImage'):]
mp=mp[:mp.index('static void r273_hud_blit')]
assert 'r454_overlay_compose(o);o->ready=1;' in mp
assert 'if(o->ok&&r217_key_equal(&key,&o->key))' in mp
assert 'r220_overlay_compatible(&key,&o->key)' not in mp
assert 'o->busy=1;pthread_cond_signal' not in mp
code='#include <stdint.h>\n#include <string.h>\n#include <assert.h>\n#include <stdio.h>\ntypedef struct {uint16_t x,y,angle;int16_t vertical;uint64_t tick;} ZTR158Pose;\n'+s[a:b]+'\n'+s[c:d]+r'''int main(void){R217OverlayKey a={0},b={0};unsigned n=0;for(unsigned i=0;i<512;i++){a.pose.angle=(uint16_t)i;a.pose.x=3200;a.pose.y=3200;a.ownership=i+1;b=a;assert(r217_key_equal(&a,&b));b.pose.angle=(i+1)&511;assert(!r217_key_equal(&a,&b));b=a;b.pose.x++;assert(!r217_key_equal(&a,&b));b=a;b.pose.y++;assert(!r217_key_equal(&a,&b));b=a;b.pose.vertical++;assert(!r217_key_equal(&a,&b));b=a;b.ownership++;assert(!r217_key_equal(&a,&b));b=a;b.scene++;assert(!r217_key_equal(&a,&b));b=a;b.generation++;assert(!r217_key_equal(&a,&b));n+=8;}printf("PASS %u frame-key checks; MP compositor is synchronous and exact-key gated\n",n);return 0;}'''
with tempfile.TemporaryDirectory() as d:
    p=pathlib.Path(d);(p/'test.c').write_text(code)
    subprocess.run([sys.argv[1],'-std=c11','-Wall','-Wextra','-Werror',str(p/'test.c'),'-o',str(p/'test')],check=True)
    subprocess.run([str(p/'test')],check=True)
