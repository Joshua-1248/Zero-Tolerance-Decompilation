#!/usr/bin/env python3
from pathlib import Path
import sys
s=Path(sys.argv[1]).read_text()
old='static void f_058A74(ZTCpu *c) {'
assert s.count(old)==1
s=s.replace(old,'void zt_r317_decode_hook(ZTCpu *,void (*)(ZTCpu *));\nstatic void original_058A74(ZTCpu *c);\nstatic void f_058A74(ZTCpu *c) { zt_r317_decode_hook(c,original_058A74); }\nstatic void original_058A74(ZTCpu *c) {')
old='zt_r308_campaign_entry(c); PUSH32(c,0xE14U);'
assert s.count(old)==1
s=s.replace(old,'zt_r317_campaign_entry(c); '+old)
s=s.replace('void zt_r308_campaign_entry(ZTCpu *);','void zt_r308_campaign_entry(ZTCpu *);\nvoid zt_r317_campaign_entry(ZTCpu *);\nvoid zt_r317_restore(ZTCpu *,void (*)(ZTCpu *),void (*)(ZTCpu *));')
old='zt_r306_restore(c,f_011084,f_010A7A); if(c->fault) return; PUSH32(c,0x13DAU);'
assert s.count(old)==1
s=s.replace(old,'zt_r317_restore(c,f_011084,f_010A7A); if(c->fault) return; '+old)
Path(sys.argv[2]).write_text(s)
