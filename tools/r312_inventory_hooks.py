#!/usr/bin/env python3
"""Wrap original selected-weapon debit; retain R308 generated input."""
import sys
from pathlib import Path
s=Path(sys.argv[1]).read_text()
old='static void f_010B00(ZTCpu *c) {'
assert s.count(old)==1
s=s.replace(old,'static void original_010B00(ZTCpu *c);\nstatic void f_010B00(ZTCpu *c) { zt_r305_dispatch(c,23,original_010B00,f_010A7A); }\nstatic void original_010B00(ZTCpu *c) {')
Path(sys.argv[2]).write_text(s)
