#!/usr/bin/env python3
import pathlib, resource, shutil, signal, subprocess, sys, tempfile
resource.setrlimit(resource.RLIMIT_CORE,(0,0))
for exe in sys.argv[1:]:
    with tempfile.TemporaryDirectory(prefix='zt-r321-') as tmp:
        root=pathlib.Path(tmp); target=root/'fixture';shutil.copy2(exe,target)
        def run(arg,rc,expected):
            before=set(root.glob('zt_crash_*.log'))
            result=subprocess.run([str(target),str(arg)],capture_output=True,timeout=10)
            assert result.returncode==rc,(arg,result.returncode,result.stderr)
            logs=set(root.glob('zt_crash_*.log'))-before
            assert len(logs)==expected,(arg,logs,result.stderr)
            for log in logs:
                assert log.stat().st_mode&0o777==0o600
                data=log.read_text();assert 'revision=R321-test' in data
                assert 'last_game_pc=0x0000000000001442' in data
                assert 'last_vblank_low32=0x000000000000007b' in data
                if rc<0:
                    assert 'kind=native_fatal_signal' in data
                    assert f'signal=0x{-rc:016x}' in data
                    if arg=='segv':assert 'fault_address=' in data and 'host_instruction_pointer=' in data
                else:
                    assert 'kind=game_runtime_fault' in data and 'fault_info=CAFEBABE' in data and 'D7=' in data and 'z80_faults=' in data
                    assert 'last_inventory_cycle stage=5 result=-5 sync_result=-6' in data
                    assert 'sp_before=00FFEFF4 sp_after=00FFEFF8' in data and 'slot[3] kind=2 amount=768 status=0' in data
                    for field in ('inventory_native_before=', 'inventory_native_original_return=', 'inventory_native_after=', 'inventory_native_at_fault='):
                        assert len(data.split(field,1)[1].splitlines()[0])==100
                assert str(log) in result.stderr.decode()
        run('clean',0,0);run('fault',0,2)
        run('segv',-signal.SIGSEGV,1);run('worker',-signal.SIGABRT,1)
        for sig in (signal.SIGSEGV,signal.SIGBUS,signal.SIGILL,signal.SIGFPE,signal.SIGABRT):run(int(sig),-sig,1)
        print(f'{exe}: normal exit, two unique detailed runtime reports, seven fatal signal reports PASS')
