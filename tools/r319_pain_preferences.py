#!/usr/bin/env python3
"""Add selective player pain audio scopes to a disposable generated copy."""
from pathlib import Path
import re,sys
s=Path(sys.argv[1]).read_text()
# The actual local audio call, not the shared source ID or any damage logic.
old='PUSH32(c,0xD7A4U); f_0C615A(c); if(c->fault) return;'
assert s.count(old)==1
s=s.replace(old,'if(!zt_r319_pain_muted(c)){ '+old+' }')
for site,ret in [(0x1602c,0x16032),(0x1aa10,0x1aa16)]:
    old=f'PUSH32(c,0x{ret:X}U); f_00D740(c); if(c->fault) return;'
    assert s.count(old)==1,(site,s.count(old))
    s=s.replace(old,f'PUSH32(c,0x{ret:X}U); zt_r319_sound_site(c,f_00D740,0x{site:X}U); if(c->fault) return;')
for site,fn in [(0xe690,'D760'),(0x196ba,'D740'),(0x1a5e0,'D740')]:
    old=f'{{ STEP(c,0x{site:X}U,12);\n    goto T_00{fn};'
    assert s.count(old)==1,(site,s.count(old))
    s=s.replace(old,f'{{ STEP(c,0x{site:X}U,12);\n    zt_r319_sound_site(c,f_00{fn},0x{site:X}U); return;')
# These generated functions include their runtime header, not the host game struct.
inc='#include "native_game_r158_gen.h"'
# insert after the header defining ZTCpu
assert inc in s
s=s.replace(inc,inc+'\nvoid zt_r319_sound_site(ZTCpu *,void (*)(ZTCpu *),unsigned);\nint zt_r319_pain_muted(ZTCpu *);',1)
Path(sys.argv[2]).write_text(s)
