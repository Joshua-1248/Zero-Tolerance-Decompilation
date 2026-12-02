import shlex,subprocess,pathlib,concurrent.futures,sys
kind=sys.argv[1]; p=pathlib.Path(f'verification/r478/production-{kind}.sh');cmd=shlex.split(p.read_text().splitlines()[0].split(' > ')[0]);j=cmd.index('-o');out=cmd[j+1];cmd=cmd[:j]+cmd[j+2:]; files=[x for x in cmd if x.endswith('.c')]; flags=[x for x in cmd[1:] if x not in files and not x.endswith(('.a','.o')) and not x.startswith(('-l','-Wl,'))];rest=[x for x in cmd[1:] if x not in files and (x.endswith(('.a','.o')) or x.startswith(('-l','-Wl,')))]; root=pathlib.Path(f'/tmp/r479_objs_{kind}');root.mkdir(exist_ok=True)
def compile(f):
 o=root/(f.replace('/','_')+'.o');cached=pathlib.Path('/tmp/r478_objs_gcc_prod')/o.name
 if kind=='gcc' and cached.exists() and f not in ('src/gui_x11.c','src/main.c'):return str(cached)
 if not o.exists():subprocess.run([cmd[0],*flags,'-c',f,'-o',str(o)],check=True)
 return str(o)
with concurrent.futures.ThreadPoolExecutor(max_workers=4 if kind=='clang' else 2) as pool: objs=list(pool.map(compile,files))
subprocess.run([cmd[0],*objs,*rest,'-o',out,'-pthread'],check=True)
pathlib.Path(f'verification/r479/objects-{kind}.txt').write_text('\n'.join(objs))
print('PASS production link',out)
