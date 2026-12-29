"""Upgrade an existing 0.2 alpha, preserving its launcher hook and all user content."""
import sys, shutil, subprocess, os
from pathlib import Path
from hashlib import sha256
sd=Path(sys.argv[1]).resolve()
ui=sd/'bin/OrbitUI'
src=Path(__file__).resolve().parent
old=ui/'backup-0.2'
files=['orbit-armhf','scrape-armhf','profile.sh','run.sh']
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
if old.exists() or (ui/'orbit.atlas').exists():sys.exit('Existing upgrade or backup')
known={
'orbit-armhf':'35753304c32eb0a59ff5233fa29ac094bc85b54aa27468f7f731a4645670e8ff',
'scrape-armhf':'ac21291e39ca9d95dabe044a3dc020b7b2ae33ed93a5ff2ee9447db973da6b5e',
'profile.sh':'bbb0fa8ef563ece05d3379e5285d32197e1239ee7260b50ecd7e1fd45aee6c51',
'run.sh':'3821d2453d34533ab2e8d54c8cf1e3e0e32949b683b670e6d9dec49afe989a97',
}
if any(digest(ui/n)!=known[n] for n in files):sys.exit('Not stock 0.2')
for n in files+['orbit.atlas']:
    if not (src/n).stat().st_size:sys.exit(n)
old.mkdir()
for n in files:copy(ui/n,old/n)
try:
    for n in ['orbit.atlas']+files:copy(src/n,ui/n)
except BaseException:
    for n in files:copy(old/n,ui/n)
    raise
copy(src/'preview-armhf',ui/'preview-armhf')
for n in ['OFL-Barlow.txt','OFL-Oxanium.txt','space.font','oxanium.font','barlow.font']:copy(src/n,ui/n)
print('Orbit 0.9 verified')
