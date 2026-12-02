import concurrent.futures as cf, pathlib, shlex, subprocess, sys
cc=sys.argv[1]; root=pathlib.Path('build/r541-'+cc)
root.mkdir(parents=True,exist_ok=True)
args=shlex.split(pathlib.Path('verification/r540/build-'+cc+'-command.txt').read_text());i=next(i for i,a in enumerate(args) if a.endswith('.c'));j=args.index('-o');flags=args[1:i];sources=[a for a in args[i:j] if a.endswith('.c')];other=[a for a in args[i:j] if not a.endswith('.c')];libs=args[j+2:]
changed={'src/main.c','src/bzt/bzt_frontend_runtime.c','src/bzt/bzt_mixed_scheduler_r566.h','src/bzt/bzt_enemy_ai_r566.h','src/bzt/bzt_enemy_attack_r567.h','src/bzt/bzt_player_damage_r568.h'}
def compile(src):
 o=root/(src.replace('/','_')+'.o');d=o.with_suffix('.d');deps=[]
 if d.exists():deps=d.read_text().replace('\\\n',' ').split(':',1)[1].split()
 if not o.exists() or src in changed or changed.intersection(deps):
  o.unlink(missing_ok=True);d.unlink(missing_ok=True);print('compile',src,flush=True);subprocess.run([cc,*flags,'-MMD','-MF',str(d),'-c',src,'-o',str(o)],check=True)
 return str(o)
with cf.ThreadPoolExecutor(max_workers=2) as ex:objs=list(ex.map(compile,sources))
output='zt_pc' if cc=='gcc' else 'zt_pc_clang';subprocess.run([cc,*objs,*other,'-o',output,*libs],check=True)
print('PRODUCTION BUILD PASS',flush=True)
