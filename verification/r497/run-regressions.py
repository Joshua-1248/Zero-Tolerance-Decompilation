import pathlib, shlex, subprocess, sys
cc, rom = sys.argv[1:3]
line = next(x for x in pathlib.Path('verification/r481/production-build.log').read_text().splitlines() if x.startswith(cc+' -O2') and ' -o build/zt_pc' in x)
cmd = shlex.split(line); j = cmd.index('-o'); cmd = cmd[:j]+cmd[j+2:]
src = [x for x in cmd if x.endswith('.c')]
flags = [x for x in cmd[1:] if x not in src and not x.endswith(('.a','.o')) and not x.startswith(('-l','-Wl,'))]
rest = [x for x in cmd[1:] if x not in src and (x.endswith(('.a','.o')) or x.startswith(('-l','-Wl,')))]
root = pathlib.Path(f'build/r488_objects_{cc}')
exclude = {'src/main.c','src/gui_x11.c','new/multiplayer/zt_mp_mode.c'}
objs = [str(root/(f.replace('/','_')+'.o')) for f in src if f not in exclude]
# Objects must be rebuilt from the matching revision first. This harness
# includes the production mode translation unit in each test.
with open(f'verification/r497/final-{cc}.results','w', buffering=1) as result:
    for test in ('r497_mp_defeat','r497_defeat_producer','r496_mp_end','r495_mp_region','r494_live_weapons','r494_corpse_receipts','r494_ground_retry','r487_mp_inventory'):
        binary = f'build/{test}_{cc}'
        with open(f'verification/r497/final-{test}-{cc}-build.log','w') as log:
            rc = subprocess.run([cc,*flags,'tests/test_'+test+'.c',*objs,*rest,'-o',binary],stdout=log,stderr=subprocess.STDOUT).returncode
        if not rc:
            with open(f'verification/r497/final-{test}-{cc}.log','w') as log:
                rc = subprocess.run([binary,rom],stdout=log,stderr=subprocess.STDOUT).returncode
        print(test,rc,file=result)
        if rc: sys.exit(rc)
