#!/usr/bin/env python3
"""Wrap only the original password encoder; original generated file unchanged."""
from pathlib import Path
import sys
s=Path(sys.argv[1]).read_text()
old='static void f_058720(ZTCpu *c) {'
assert s.count(old)==1
s=s.replace(old,'void zt_r316_encode_hook(ZTCpu *,void (*)(ZTCpu *));\nstatic void original_058720(ZTCpu *c);\nstatic void f_058720(ZTCpu *c) { zt_r316_encode_hook(c,original_058720); }\nstatic void original_058720(ZTCpu *c) {')
Path(sys.argv[2]).write_text(s)
