"""Upgrade an existing 0.10 alpha, preserving its launcher hook and all user content."""
import sys, shutil, subprocess, os
from pathlib import Path
from hashlib import sha256
sd=Path(sys.argv[1]).resolve()
ui=sd/'bin/OrbitUI'
src=Path(__file__).resolve().parent
old=ui/'backup-0.10'
files=['orbit-armhf', 'run.sh', 'profile.sh', 'scrape-armhf']
extras=["cores.idx",'anton.font', 'OFL-anton.txt', 'jersey10.font', 'OFL-jersey10.txt', 'quantico.font', 'OFL-quantico.txt', 'russoone.font', 'OFL-russoone.txt', 'tomorrow.font', 'OFL-tomorrow.txt', 'vt323.font', 'OFL-vt323.txt']
def digest(p):return sha256(p.read_bytes()).hexdigest()
def copy(a,b):
    tmp=b.with_name(b.name+'.pending')
    with a.open('rb') as inp,tmp.open('xb') as out:
        shutil.copyfileobj(inp,out)
        out.flush()
        os.fsync(out.fileno())
    if digest(a)!=digest(tmp):raise IOError(tmp)
    if b.suffix=='.sh':subprocess.run(['sh','-n',str(tmp)],check=True)
    os.replace(tmp,b)
    if digest(a)!=digest(b):raise IOError(b)
if digest(sd/'start_local_sd.sh')!=digest(ui/'installed.sh') or not (sd/'Games/Orbit/OrbitGo.zip').is_file():sys.exit('Different SD script or shortcut')
known={'run.sh': '16eefc74c6c2e26d927ec9c0ad847a1961c4e26140b9d565abf7ae8e784e8dd4', 'orbit-armhf': '3d1181cfd273b52061a74b449ea6a42f3cfa7d75f169c6f3e7fe31c997314df4', 'scrape-armhf': 'e97ca7ac32605604d98ba0a8ea662d9556e5231166a1efd77f2ebf8f6388b475', 'profile.sh': '615120647ba295b7e322ad8b4b030f0dcbc91ef550390f0ac990eac3bc66c286'}
if '--restore' in sys.argv:
    if any(digest(old/n)!=known[n] for n in files):sys.exit('Backup changed')
    if any(digest(src/n)!=digest(ui/n) for n in files):sys.exit('Current build changed')
    for n in files:copy(old/n,ui/n)
    sys.exit()
if any((ui/n).exists() and digest(src/n)!=digest(ui/n) for n in extras):sys.exit('Different local fonts')
if old.exists():sys.exit('Existing upgrade or backup')
if any(digest(ui/n)!=known[n] for n in files):sys.exit('Not stock 0.10')
for n in files+extras:
    if not (src/n).stat().st_size:sys.exit(n)
old.mkdir()
for n in files:copy(ui/n,old/n)
try:
    for n in extras+files:copy(src/n,ui/n)
except BaseException:
    for n in files:copy(old/n,ui/n)
    raise
print('Orbit 0.12 verified')
