#!/usr/bin/env python3
"""Run the R553 isolated bridge against exact existing native retail functions.
This does not link or test the production executable. Unreachable linked
callback faults explicitly; no mocked scheduler or allocator is used.
"""
from pathlib import Path
import subprocess,sys,tempfile,hashlib
rom=Path(sys.argv[1]).resolve()
assert hashlib.sha256(rom.read_bytes()).hexdigest()=='8f0af150b642e1e190566a96d19732695164d926244764407560949cee02d8b0'
source=Path('src/native_game_r158_gen.c').read_text()
names=['0131E8','013298','013466','013526','013554','015AC4','0133C0','0133FA','013410','01343C','013440']
with tempfile.TemporaryDirectory() as d:
 p=Path(d)/'retail_leaves.c'
 prefix='#include "native_m68k_rt_r158.h"\n'+''.join(f'static void f_{name}(ZTCpu *c);\n' for name in names)
 prefix+='static void f_01C03A(ZTCpu*c){FAULT(c,0x1c03a,0xBAD);}\nstatic void fixture_dispatch(ZTCpu*c,uint32_t tgt){switch(tgt){\n'+''.join(f'case 0x{name}: f_{name}(c);return;\n' for name in names)+'default:FAULT(c,tgt,0xBAD);}}\nvoid module_dispatch(ZTCpu*c,uint32_t tgt,uint32_t ignored){(void)ignored;fixture_dispatch(c,tgt);}\n'
 blocks=[]
 for name in names:
  start=source.index(f'static void f_{name}(ZTCpu *c) {{');end=source.index('\n}\n',start)+3
  blocks.append(source[start:end].replace('module_dispatch(c,tgt)','fixture_dispatch(c,tgt)'))
 p.write_text(prefix+'\n'.join(blocks))
 for cc in ('gcc','clang'):
  for test in ('test_r552_impact','test_r553_actor_scheduler','test_r554_impact_render','test_r555_shot_plan','test_r556_target_filter'):
   exe=Path(d)/(cc+'_'+test)
   subprocess.run([cc,'-O2','-std=c11','-Wall','-Wextra','-Werror','-pedantic','-Isrc/original_c','-Isrc','-ffunction-sections','-fdata-sections',str(p),'src/original_c/player_collision_r11.c','tests/'+test+'.c',*(['src/bzt/bzt_renderer_setup.c','src/bzt/bzt_native.c'] if test=='test_r554_impact_render' else []),'-Wl,--gc-sections','-o',str(exe)],check=True)
   print(cc,test,flush=True);subprocess.run([str(exe),str(rom)],check=True)
