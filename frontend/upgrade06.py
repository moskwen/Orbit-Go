"""Upgrade an existing 0.5 alpha, preserving its launcher hook and all user content."""
import sys, shutil, subprocess, os
from pathlib import Path
from hashlib import sha256
sd=Path(sys.argv[1]).resolve()
ui=sd/'bin/OrbitUI'
src=Path(__file__).resolve().parent
old=ui/'backup-0.5'
files=['orbit-armhf','scrape-armhf','run.sh']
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
known={'orbit-armhf': 'd0f130d69aed3f8219066e4b08bf3625de6f5c8296ac5b671eb11012a9491a2e', 'scrape-armhf': '83ffa164cadc43d5a6b73d8217879a77f66b2265888cda196a7d87fa2b0c991b', 'run.sh': '862bb70a0b0ee44603558a2cdea5cf0be9767ef98be17ad70b6ca62aed1cb8dc'}
if '--restore' in sys.argv:
    if any(digest(old/n)!=known[n] for n in files):sys.exit('Backup changed')
    if any(digest(src/n)!=digest(ui/n) for n in files):sys.exit('Current build changed')
    for n in files:copy(old/n,ui/n)
    sys.exit()
if old.exists():sys.exit('Existing upgrade or backup')
if any(digest(ui/n)!=known[n] for n in files):sys.exit('Not stock 0.5')
for n in files:
    if not (src/n).stat().st_size:sys.exit(n)
old.mkdir()
for n in files:copy(ui/n,old/n)
try:
    for n in files:copy(src/n,ui/n)
except BaseException:
    for n in files:copy(old/n,ui/n)
    raise
copy(src/'preview-armhf',ui/'preview-armhf')
for n in ['OFL-Barlow.txt','OFL-Oxanium.txt','space.font','oxanium.font','barlow.font']:copy(src/n,ui/n)
print('Orbit 0.8 verified')
