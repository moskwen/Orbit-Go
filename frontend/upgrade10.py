"""Upgrade an existing 0.9 alpha, preserving its launcher hook and all user content."""
import sys, shutil, subprocess, os
from pathlib import Path
from hashlib import sha256
sd=Path(sys.argv[1]).resolve()
ui=sd/'bin/OrbitUI'
src=Path(__file__).resolve().parent
old=ui/'backup-0.9'
files=['orbit-armhf', 'run.sh', 'profile.sh', 'scrape-armhf']
extras=['audiowide.font', 'changa.font', 'exo2.font', 'ibmplexmono.font', 'orbitron.font', 'rajdhani.font', 'rubik.font', 'saira.font', 'tektur.font', 'OFL-audiowide.txt', 'OFL-changa.txt', 'OFL-exo2.txt', 'OFL-ibmplexmono.txt', 'OFL-orbitron.txt', 'OFL-rajdhani.txt', 'OFL-rubik.txt', 'OFL-saira.txt', 'OFL-tektur.txt']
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
known={'orbit-armhf': '70004582e830409e512aa53bb480a5c48ae88f159810895b142be0a3634a9cf8', 'run.sh': '8acd1641013cb36bdc0441ea015d300cc8ff192d1413f50be18f61e670e0c648', 'profile.sh': '24189511e62cab3f436ae4adc7e4b2f335f4f85fb6fe411cddf50c728b34782f', 'scrape-armhf': '61ecdfab8ee3d8afae393ffa28bf1017cd6c042bbaa9eacc71181f72d9a04bf5'}
if '--restore' in sys.argv:
    if any(digest(old/n)!=known[n] for n in files):sys.exit('Backup changed')
    if any(digest(src/n)!=digest(ui/n) for n in files):sys.exit('Current build changed')
    for n in files:copy(old/n,ui/n)
    sys.exit()
if any((ui/n).exists() and digest(src/n)!=digest(ui/n) for n in extras):sys.exit('Different local fonts')
if old.exists():sys.exit('Existing upgrade or backup')
if any(digest(ui/n)!=known[n] for n in files):sys.exit('Not stock 0.9')
for n in files+extras:
    if not (src/n).stat().st_size:sys.exit(n)
old.mkdir()
for n in files:copy(ui/n,old/n)
try:
    for n in extras+files:copy(src/n,ui/n)
except BaseException:
    for n in files:copy(old/n,ui/n)
    raise
print('Orbit 0.10 verified')
