"""Upgrade an existing 0.3 alpha, preserving its launcher hook and all user content."""
import sys, shutil, subprocess, os
from pathlib import Path
from hashlib import sha256
sd=Path(sys.argv[1]).resolve()
ui=sd/'bin/OrbitUI'
src=Path(__file__).resolve().parent
old=ui/'backup-0.3'
files=['orbit-armhf','scrape-armhf','orbit.atlas','run.sh']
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
if '--restore' in sys.argv:
    if any(digest(src/n)!=digest(ui/n) for n in files):sys.exit('Current build changed')
    for n in files:copy(old/n,ui/n)
    sys.exit()
if old.exists():sys.exit('Existing upgrade or backup')
known={'orbit-armhf': '59d8ca36d1ef270d6c34acb83e40e753960f3294deffd6851b361dae99d5ae02', 'scrape-armhf': 'e621de3629e612c4c2965378aa7f04ae07f5641abfa8b93e2ccbe297ecbfe9fd', 'orbit.atlas': '237a4c8857dab62a17e9be70127823454cad0d31d081735d35a68e102e3e60a1', 'run.sh': '87f2cbcc71a6b31fef86ebb195689208c6046dbd264465f2a1cfe73f5b33e6b0'}
if any(digest(ui/n)!=known[n] for n in files):sys.exit('Not stock 0.3')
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
