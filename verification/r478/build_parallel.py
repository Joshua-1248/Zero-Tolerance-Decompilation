import shlex,subprocess, pathlib,concurrent.futures,sys,tempfile
kind,mode=sys.argv[1:3]; path=pathlib.Path(f'verification/r477/{"production" if mode=="prod" else "test"}-{kind}.sh'); cmd=shlex.split(path.read_text().splitlines()[0].split(' > ')[0]); j=cmd.index('-o'); out=cmd[j+1]; cmd=cmd[:j]+cmd[j+2:]; out=out if mode=='prod' else f'build/r478_filter_{kind}'
if mode=='test': cmd=[x.replace('test_r477_gradient_perf.c','test_r478_filter_spans.c') for x in cmd];cmd=[x.replace('tests/r475_wall_reference.c','src/native_window3d_r176.c') for x in cmd]
files=[x for x in cmd if x.endswith('.c')]; flags=[x for x in cmd[1:] if x not in files and not x.endswith(('.a','.o')) and not x.startswith(('-l','-Wl,'))]; rest=[x for x in cmd[1:] if x not in files and (x.endswith(('.a','.o')) or x.startswith(('-l','-Wl,')))]
root=pathlib.Path(tempfile.mkdtemp(prefix=f'r478_objs_{kind}_{mode}_'))
def compile(f):
 o=root/(f.replace('/','_')+'.o'); 
 if not o.exists(): subprocess.run([cmd[0],*flags,'-c',f,'-o',str(o)],check=True)
 return str(o)
with concurrent.futures.ThreadPoolExecutor(max_workers=4) as pool: objs=list(pool.map(compile,files))
subprocess.run([cmd[0],*objs,*rest,'-o',out,'-pthread'],check=True)
