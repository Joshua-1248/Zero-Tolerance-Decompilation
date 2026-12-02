#!/usr/bin/env python3
"""Disposable diagnostic translation; original source remains unchanged."""
import sys
from pathlib import Path
s=Path(sys.argv[1]).read_text()
for pc,op in {'01125E':0,'011084':1,'010BD8':9,'010CC6':6,'010DC0':17,'010EAC':3,'010F98':5,'0108D6':20,'0109E6':21,'00102C':22}.items():
 old=f'static void f_{pc}(ZTCpu *c) {{'
 assert s.count(old)==1
 s=s.replace(old,f'static void original_{pc}(ZTCpu *c);\nstatic void f_{pc}(ZTCpu *c) {{ zt_r305_dispatch(c,{op},original_{pc},f_010A7A); }}\nstatic void original_{pc}(ZTCpu *c) {{')
old='if(zt_r289_previous_prepare(c)){PUSH32(c,0xDAEEU); f_01125E(c); if(c->fault) return; goto L_00DAEE;}'
assert s.count(old)==1
s=s.replace(old,'if(zt_r305_previous(c)){PUSH32(c,0xDAEEU); f_01125E(c); if(c->fault) return; goto L_00DAEE;}\n    '+old)
s=s.replace('void zt_r164_loop_head(ZTCpu *c);','void zt_r164_loop_head(ZTCpu *c);\nvoid zt_r305_dispatch(ZTCpu *,unsigned,void (*)(ZTCpu *),void (*)(ZTCpu *));\nint zt_r305_previous(ZTCpu *);')
s+='\nvoid zt_r305_test_pickup(ZTCpu *c){f_011084(c);}\nvoid zt_r305_test_redraw(ZTCpu *c){f_010A7A(c);}\n'
old='PUSH32(c,0x1ABCU); f_000E78(c); if(c->fault) return;'
assert s.count(old)==1
s=s.replace(old, 'zt_r306_export(c); if(c->fault) return; '+old)
old='PUSH32(c,0x13DAU); f_000F2A(c); if(c->fault) return;'
assert s.count(old)==1
s=s.replace(old,'zt_r306_restore(c,f_011084,f_010A7A); if(c->fault) return; '+old)
s=s.replace('int zt_r305_previous(ZTCpu *);','int zt_r305_previous(ZTCpu *);\nvoid zt_r306_export(ZTCpu *);\nvoid zt_r306_restore(ZTCpu *,void (*)(ZTCpu *),void (*)(ZTCpu *));')
old='PUSH32(c,0x17FCU); f_000E78(c); if(c->fault) return;'
assert s.count(old)==1
s=s.replace(old,'zt_r307_death_export(c); if(c->fault) return; '+old)
old='PUSH32(c,0x1960U); f_000F2A(c); if(c->fault) return;'
assert s.count(old)==1
s=s.replace(old,'zt_r306_restore(c,f_011084,f_010A7A); if(c->fault) return; '+old)
s=s.replace('void zt_r306_export(ZTCpu *);','void zt_r306_export(ZTCpu *);\nvoid zt_r307_death_export(ZTCpu *);')
old='L_0019D8: /* tstw %fp@(-22254) */'
assert s.count(old)==1
s=s.replace(old,old+'\n    zt_r308_gameover(c); if(c->fault) return;')
old='PUSH32(c,0xE14U); f_00102C(c); if(c->fault) return;'
assert s.count(old)==1
s=s.replace(old,'zt_r308_campaign_entry(c); '+old)
old='zt_r164_loop_head(c); if(c->fault) return;'
assert s.count(old)==1
s=s.replace(old,'zt_r308_loop(c,f_010A7A); if(c->fault) return; '+old)
s=s.replace('void zt_r307_death_export(ZTCpu *);','void zt_r307_death_export(ZTCpu *);\nvoid zt_r308_gameover(ZTCpu *);\nvoid zt_r308_campaign_entry(ZTCpu *);\nvoid zt_r308_loop(ZTCpu *,void (*)(ZTCpu *));')
Path(sys.argv[2]).write_text(s)
