from pathlib import Path
import sys, shutil, os
from hashlib import sha256
sd=Path(sys.argv[1]).resolve()
ui=sd/'bin/OrbitUI'
src=Path(__file__).resolve().parent
backup=ui/'backup-0.12-gui'
old={'orbit-armhf': '61f62f78721e1367eb5163c4e9b2a4767f0e48492cf763d78aaf7b0f19543196', 'appearance.h': 'b8a6b5fe50dd4ad81fc5b198fb5da81efa60bb36d12e4ebea0346824344ed6e3', 'localmedia.h': 'a32297c50a73b39400d60fe8488909798ff16ee31967d77363bba7b30c0162c1', 'planet.h': 'ab6f614f2b42c9ba066d35e4a5e58d2a69d0763ec935240f742711cfb04b2c4d', 'orbit.c': '0bfde25007799d5236bfb8cfc181241120a185386404181d21fea11eac5d5f85'}
new={'orbit-armhf': 'a063377e7e6409788fefa1fca9b6553ddd788ecfd013b40271da76692e00bae9', 'appearance.h': '86c0487e11ce02f04d854c5711c6a76bb2fb253e2f6e9c1cf21e807383f6bd62', 'localmedia.h': '684c545f267de075a4a84ef0a98d02409df7946bc8c6440e60cbba75c4754eea', 'planet.h': '05faa348d16036d0c188546eb6038ce0a1a1c836c25624b4f5c8a127d56c364f', 'orbit.c': '42fb7327f4220ac1c24cd13bf22c4b629f5af64bcaf0c1be62e269bbeeded3d6'}
extras=['bangers.font', 'OFL-bangers.txt', 'pressstart2p.font', 'OFL-pressstart2p.txt', 'silkscreen.font', 'OFL-silkscreen.txt', 'electrolize.font', 'OFL-electrolize.txt', 'cousine.font', 'OFL-cousine.txt']
def digest(p):return sha256(p.read_bytes()).hexdigest()
def copy(a,b):
    tmp=b.with_name(b.name+'.pending13')
    with a.open('rb') as f,tmp.open('xb') as g:
        shutil.copyfileobj(f,g)
        g.flush()
        os.fsync(g.fileno())
    if digest(a)!=digest(tmp):raise IOError(tmp)
    os.replace(tmp,b)
if '--restore' in sys.argv:
    if any(digest(backup/n)!=h for n,h in old.items()):sys.exit('Backup diferente')
    if digest(ui/'orbit-armhf')!=new['orbit-armhf']:sys.exit('Versão diferente')
    for n in old:
        if (backup/n).exists():copy(backup/n,ui/n)
    sys.exit()
if backup.exists():sys.exit('Backup existente')
if digest(ui/'orbit-armhf')!=old['orbit-armhf']:sys.exit('Cartão sem a versão 0.12 esperada')
for n in old:
    if digest(src/n)!=new[n]:sys.exit('Build diferente')
for n in extras:
    if (ui/n).exists() and digest(ui/n)!=digest(src/n):sys.exit('Fonte diferente')
backup.mkdir()
for n in old:
    if (ui/n).exists():copy(ui/n,backup/n)
try:
    for n in extras+['appearance.h','localmedia.h','planet.h','orbit.c','orbit-armhf']:
        copy(src/n,ui/n)
except BaseException:
    for n in old:
        if (backup/n).exists():copy(backup/n,ui/n)
    raise
print('Orbit 0.13 instalado')
