import concurrent.futures as cf, pathlib, shlex, subprocess, sys, os
cc=sys.argv[1]; root=pathlib.Path('build/r540-'+cc);root.mkdir(parents=True,exist_ok=True)
args=shlex.split(pathlib.Path('verification/r540/build-'+cc+'-command.txt').read_text());i=next(i for i,a in enumerate(args) if a.endswith('.c'));j=args.index('-o');flags=args[1:i];sources=[a for a in args[i:j] if a.endswith('.c')];other=[a for a in args[i:j] if not a.endswith('.c')];output=args[j+1];libs=args[j+2:]
def compile(src):
 o=root/(src.replace('/','_')+'.o');p=subprocess.run([cc,*flags,'-c',src,'-o',str(o)],capture_output=True,text=True);return src,o,p
with cf.ThreadPoolExecutor(max_workers=2) as ex:
 pairs=list(ex.map(compile,sources))
for src,o,p in pairs:
 if p.returncode: print(src,p.stdout,p.stderr,flush=True);sys.exit(1)
objs=[str(o) for src,o,p in pairs];subprocess.run([cc,*objs,*other,'-o',output,*libs],check=True)
print('PRODUCTION BUILD PASS',flush=True)
for test in ['test_r540_bzt_host_options','test_r540_bzt_motion']:
 p=pathlib.Path('tests/'+test+'.c');o=root/(test+'.o');subprocess.run([cc,*flags,'-c',str(p),'-o',str(o)],check=True);dest='build/'+test+'_'+cc
 subprocess.run([cc,str(o),*[str(o) for src,o,p in pairs if src!='src/main.c'],*other,'-o',dest,*libs],check=True)
 subprocess.run([dest,os.environ['BZT_3M']],check=True)
