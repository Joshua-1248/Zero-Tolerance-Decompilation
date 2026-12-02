#!/usr/bin/env python3
"""Bound host stack at original $1442 loop in disposable generated copy."""
from pathlib import Path
import sys
s=Path(sys.argv[1]).read_text()
old='static void f_001442(ZTCpu *c) {\n'
assert s.count(old)==1
s=s.replace(old,'''/* R354: native host continuation for the original non-subroutine backedge. */
static _Thread_local ZTCpu *r354_active_loop;
static _Thread_local unsigned r354_again;
static void r354_loop_body(ZTCpu *c);
static void f_001442(ZTCpu *c) {
    ZTCpu *previous=r354_active_loop;
    unsigned previous_again=r354_again;
    r354_active_loop=c;
    do { r354_again=0; r354_loop_body(c); } while(r354_again && !c->fault);
    r354_active_loop=previous;
    r354_again=previous_again;
}
static void r354_loop_body(ZTCpu *c) {
''')
old='T_001442: f_001442(c); return; /* flow continues into original entry 001442 */'
assert s.count(old)==5
s=s.replace(old,'''T_001442: if(r354_active_loop==c){r354_again=1;return;}
    f_001442(c); return; /* entry from outside the bounded loop */''')
Path(sys.argv[2]).write_text(s)
