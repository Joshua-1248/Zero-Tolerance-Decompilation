#!/usr/bin/env python3
"""Extract exact production compositor, not a reimplementation, for headless test."""
from pathlib import Path
root=Path(__file__).resolve().parents[1]
s=(root/'src/gui_x11.c').read_text()
a=s.index('typedef struct {\n    uint64_t scene,texture,ownership')
b=s.index('} R217OverlayWorker;',a)+len('} R217OverlayWorker;')
c=s.index('static int r288_world_sibling(')
d=s.index('static void *r217_overlay_main(',c)
(root/'build/r470_compositor_extract.h').write_text('#include <pthread.h>\n#include "native_world_hd_r281.h"\n#include "native_destripe_r265.h"\n#include "native_dedither_r298.h"\n'+s[a:b]+'\n'+s[c:d])
