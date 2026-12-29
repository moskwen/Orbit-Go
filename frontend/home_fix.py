"""Apply the Home fix to Orbit 0.10, with local rollback."""
from pathlib import Path
import os,sys,subprocess,hashlib
sd=Path(sys.argv[1]).resolve()
ui=sd/'bin/OrbitUI'
profile=ui/'profile.sh'
config=sd/'bin/OrbitNet/config/net.cfg'
backup=ui/'backup-before-double-home'
targets=[profile,config]
def digest(b):return hashlib.sha256(b).hexdigest()
def write(p,b):
    tmp=p.with_name(p.name+'.home-stage')
    with tmp.open('xb') as f:
        f.write(b);f.flush();os.fsync(f.fileno())
    if tmp.read_bytes()!=b:raise IOError(tmp)
    if p.suffix=='.sh':subprocess.run(['sh','-n',tmp],check=True)
    os.replace(tmp,p)
    if p.read_bytes()!=b:raise IOError(p)
old=[p.read_bytes() for p in targets]
if '--restore' in sys.argv:
    if (backup/'after.sha256').read_text().split()!=list(map(digest,old)):sys.exit('Files changed since installation')
    new=[(backup/p.name).read_bytes() for p in targets]
    if (backup/'before.sha256').read_text().split()!=list(map(digest,new)):sys.exit('Backup changed')
else:
    fixed=Path(__file__).with_name('profile.sh').read_bytes()
    if old[0]!=fixed and digest(old[0])!='03fb945122bfb4c5942e738acd48c25a56ed461b27a6edc1e25400ccf30fa931' and digest(old[0])!='a36df01e0c5b0640cca873c2f352c585b9b95a44245dad82f87b9f7a65557835':sys.exit('Unexpected Orbit profile')
    if not old[1] or not (sd/'bin/OrbitNet/retroarch-net').is_file():sys.exit('Missing Net installation')
    keys={b'input_exit_emulator_btn':b'28',b'quit_press_twice':b'true'}
    lines=[l for l in old[1].splitlines() if l.partition(b'=')[0].strip() not in keys]
    new=[fixed,b'\n'.join(lines+[k+b' = "'+v+b'"' for k,v in keys.items()])+b'\n']
    if new==old:sys.exit(0)
    backup.mkdir()
    for p,b in zip(targets,old):write(backup/p.name,b)
    for name,items in [('before',old),('after',new)]:write(backup/(name+'.sha256'),'\n'.join(map(digest,items)).encode())
try:
    for p,b in zip(targets,new):write(p,b)
except BaseException:
    for p,b in zip(targets,old):write(p,b)
    raise
print('Home profile verified')
