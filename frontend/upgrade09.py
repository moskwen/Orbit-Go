"""Upgrade an existing 0.8 alpha, preserving its launcher hook and all user content."""
import sys, shutil, subprocess, os
from pathlib import Path
from hashlib import sha256
sd=Path(sys.argv[1]).resolve()
ui=sd/'bin/OrbitUI'
src=Path(__file__).resolve().parent
old=ui/'backup-0.8'
files=['orbit-armhf','run.sh']
extras=['OFL-Barlow.txt','OFL-Oxanium.txt','space.font','oxanium.font','barlow.font']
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
known={'orbit-armhf': 'e890d2c4d8c783d110671ea065807bfdf800a123c147a071f0d2a1910232398d', 'run.sh': '6a5625931bf4830744685000abfa3ab3721c8991c98ea6656951ca4df0f88669'}
if '--restore' in sys.argv:
    if any(digest(old/n)!=known[n] for n in files):sys.exit('Backup changed')
    if any(digest(src/n)!=digest(ui/n) for n in files):sys.exit('Current build changed')
    for n in files:copy(old/n,ui/n)
    sys.exit()
if any((ui/n).exists() and digest(src/n)!=digest(ui/n) for n in extras):sys.exit('Different local fonts')
if old.exists():sys.exit('Existing upgrade or backup')
if any(digest(ui/n)!=known[n] for n in files):sys.exit('Not stock 0.8')
for n in files+extras:
    if not (src/n).stat().st_size:sys.exit(n)
old.mkdir()
for n in files:copy(ui/n,old/n)
try:
    for n in extras+files:copy(src/n,ui/n)
except BaseException:
    for n in files:copy(old/n,ui/n)
    raise
print('Orbit 0.9 verified')
