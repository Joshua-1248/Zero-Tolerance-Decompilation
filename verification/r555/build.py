import concurrent.futures as cf, pathlib, shlex, subprocess, sys, os
cc=sys.argv[1]; root=pathlib.Path('build/r541-'+cc);root.mkdir(parents=True,exist_ok=True)
args=shlex.split(pathlib.Path('verification/r540/build-'+cc+'-command.txt').read_text());i=next(i for i,a in enumerate(args) if a.endswith('.c'));j=args.index('-o');flags=args[1:i];sources=[a for a in args[i:j] if a.endswith('.c')];other=[a for a in args[i:j] if not a.endswith('.c')];libs=args[j+2:]; changed={'src/bzt/bzt_frontend_runtime.c','src/bzt/bzt_weapon_kind8_r547.h','src/bzt/bzt_impact_trace_r552.h','src/main.c'}
def compile(src,force=False):
 o=root/(src.replace('/','_')+'.o');d=o.with_suffix('.d');deps=[]
 if d.exists():deps=d.read_text().replace('\\\n',' ').split(':',1)[1].split()
 if not force and o.exists() and deps and not (changed & set(deps)) and src not in changed and all(pathlib.Path(x).exists() and pathlib.Path(x).stat().st_mtime <= o.stat().st_mtime for x in deps):return src,o
 subprocess.run([cc,*flags,'-MMD','-MF',str(d),'-c',src,'-o',str(o)],check=True);return src,o
with cf.ThreadPoolExecutor(max_workers=2) as ex:pairs=list(ex.map(compile,sources))

if os.environ.get('R555_HOST_ONLY'): sys.exit(0)
subprocess.run(['make','-j2',*other],check=True)
objs=[str(o) for src,o in pairs];output='zt_pc' if cc=='gcc' else 'zt_pc_clang';subprocess.run([cc,*objs,*other,'-o',output,*libs],check=True)
print('PRODUCTION BUILD PASS',flush=True)
for test in sys.argv[2:]:
 _,o=compile('tests/'+test+'.c',True);dest='build/'+test+'_'+cc
 subprocess.run([cc,str(o),*[str(o) for src,o in pairs if src!='src/main.c'],*other,'-o',dest,*libs],check=True)
 subprocess.run([dest,os.environ['BZT_3M']],check=True)
