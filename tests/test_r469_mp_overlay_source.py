#!/usr/bin/env python3
"""Compile the production source comparator and mutate each source input.
This checks cache identity and thread ownership, not physical-display pixels."""
import pathlib, subprocess, tempfile, sys
root=pathlib.Path(__file__).resolve().parents[1]
s=(root/'src/gui_x11.c').read_text()
a=s.index('typedef struct {\n    uint64_t scene,texture,ownership')
b=s.index('} R217OverlayWorker;',a)+len('} R217OverlayWorker;')
c=s.index('static int r469_mp_source_equal(');d=s.index('static void r403_mp_draw_view(',c)
mp=s[d:s.index('static void r273_hud_blit',d)]
assert 'pthread_mutex_trylock' not in mp and 'r217_overlay_create(' not in mp
assert '!r469_mp_source_equal(o,m)' in mp and 'calloc(1,sizeof *v->match_overlay[i])' in mp
assert 'r469_overlay_free_storage(v->match_overlay[i])' in s
code='''#include <pthread.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <assert.h>
#include <stdio.h>
#include "src/multiplayer/zt_mp_hud.h"
#include "src/native_world_hd_r281.h"
'''+s[a:b]+'\n'+s[c:d]+r'''
#define CHANGE(field,index) do {m->field[index]^=1;assert(!r469_mp_source_equal(o,m));m->field[index]^=1;assert(r469_mp_source_equal(o,m));n+=2;} while(0)
int main(void){R217OverlayWorker *o=calloc(1,sizeof *o);ZtMpRenderView *m=calloc(1,sizeof *m);assert(o&&m);unsigned n=0;
assert(r469_mp_source_equal(o,m));
for(unsigned i=0;i<10240;i+=37){CHANGE(raster,i);CHANGE(protect,i);CHANGE(walls.wall,i);CHANGE(walls.span_clip,i);CHANGE(walls.gradient_source,i);}
for(unsigned i=0;i<320*224;i+=113){CHANGE(raw,i);CHANGE(base,i);CHANGE(owner,i);CHANGE(palette,i);CHANGE(under,i);CHANGE(dither_map,i);}
m->walls.actors[4].art=123;assert(!r469_mp_source_equal(o,m));m->walls.actors[4].art=0;n++;
m->walls.column[3].direct_row[5]=1;assert(!r469_mp_source_equal(o,m));m->walls.column[3].direct_row[5]=0;n++;
o->key.scenery_id=1;for(unsigned i=0;i<65536;i+=251){CHANGE(vdp.vram,i);}CHANGE(vdp.vsram,3);CHANGE(vdp.reg,13);
o->key.scenery_id=0;m->vdp.vram[0]=1;assert(r469_mp_source_equal(o,m));n++;
printf("PASS %u exact input mutation/restoration checks; GUI-owned synchronous compositor\n",n);free(o);free(m);return 0;}
'''
with tempfile.TemporaryDirectory() as d:
 p=pathlib.Path(d);(p/'test.c').write_text(code)
 subprocess.run([sys.argv[1],'-std=c11','-Wall','-Wextra','-Werror','-I'+str(root),'-I'+str(root/'src/original_c'),'-I'+str(root/'src'),str(p/'test.c'),'-o',str(p/'test')],check=True)
 subprocess.run([str(p/'test')],check=True)
