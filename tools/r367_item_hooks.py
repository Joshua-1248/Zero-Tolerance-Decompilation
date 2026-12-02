#!/usr/bin/env python3
"""Extend only two original fractional-use comparisons."""
import sys,re
from pathlib import Path
s=Path(sys.argv[1]).read_text()
for pc in ('01250C','0128F2'):
    pat=rf'    /\* {pc}: [^\n]*\*/'
    s,n=re.subn(pat,lambda m:'    zt_r367_fractional_protect(c);\n'+m[0],s)
    assert n>=1,(pc,n)
    print(pc,n)
s=s.replace('void zt_r164_loop_head(ZTCpu *c);','void zt_r164_loop_head(ZTCpu *c);\nvoid zt_r367_fractional_protect(ZTCpu *c);',1)
s+='\nvoid zt_r367_palette(ZTCpu *c){f_000BAE(c);}\nvoid zt_r367_light_refresh(ZTCpu *c){f_001D46(c);}\n'
Path(sys.argv[2]).write_text(s)
