#!/usr/bin/env python3
import pathlib, tempfile, subprocess, shutil, resource, sys, re
resource.setrlimit(resource.RLIMIT_CORE,(0,0))
for role in range(1,5):
 for mode in range(3):
  with tempfile.TemporaryDirectory() as d:
   p=pathlib.Path(d); exe=p/'fixture'; shutil.copy2(sys.argv[1],exe)
   r=subprocess.run([exe,str(role),str(mode)],capture_output=True,timeout=15)
   assert r.returncode==(139 if mode else 0),(role,mode,r.returncode,r.stderr)
   log,=p.glob('zt_process_*.log'); s=log.read_text(); assert 'process_report_complete' in s
   if mode:
    native,=p.glob('zt_crash_*_native.log'); n=native.read_text()
    for field,value in [('signal',11),('fault_thread_role',role),('handler_on_alternate_stack',1)]:
     assert int(re.search(r'^'+field+r'=(0x[0-9a-f]+)',n,re.M)[1],16)==value
    for field in ['host_instruction_pointer','host_stack_pointer','fault_address','fault_thread_tid']:
     assert int(re.search(r'^'+field+r'=(0x[0-9a-f]+)',n,re.M)[1],16)!=0
    assert 'handler_signal=0x000000000000000b' in s
    assert 'termination_class=signal' in s
   else: assert 'termination_class=clean_main_return' in s and not list(p.glob('zt_crash_*_native.log'))
   print(f'PASS role={role} mode={mode} exit={r.returncode}',flush=True)
