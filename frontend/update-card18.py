"""Install Orbit 0.18 on a verified 0.17 card."""
from pathlib import Path
import argparse, hashlib, json, os, shutil, sys
p=argparse.ArgumentParser()
p.add_argument("sd",type=Path)
p.add_argument("--restore",action="store_true")
a=p.parse_args()
src=Path(__file__).resolve().parent
ui=a.sd.resolve()/"bin/OrbitUI"
backup=ui/"backup-navigation-wifi-18"
old={'orbit-armhf': 'ca8db2712bdf08f9f3d73bd55a4fa327a50c06ab169f76107127083907bc189a', 'scrape-armhf': 'ab52f4c0162d0d8e0f807be6ea9d89bbd5bd71a83af312a6dd62c74aeeb5a250', 'run.sh': '8c604a6ef2500226d955174733d6684bac87ecedbd64ed8d165338fa66f9cf3b'}
new={'orbit-armhf': '80d5e27bc66e7f32e6ca4136e5a81d99c346596e69b937851c6ec45d64030cda', 'scrape-armhf': 'c8e3f9faf26a2b0d33b25c9aac990c762b57fd02802c5cf89c786dc3671a0010', 'run.sh': '8fd7dd34135d6237924b71c158279547bcfed4c3d586619e8093ad58e80bdc6b'}
def digest(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def copy(src,dst):
    tmp=dst.with_name(dst.name+".pending18")
    with src.open("rb") as f,tmp.open("xb") as g:
        shutil.copyfileobj(f,g)
        g.flush()
        os.fsync(g.fileno())
    if digest(src)!=digest(tmp):raise IOError("Checksum mismatch")
    os.replace(tmp,dst)
if a.restore:
    for n in old:
        if digest(ui/n)!=new[n] or digest(backup/n)!=old[n]:
            sys.exit("Files changed; inspect backup first")
    for n in old:copy(backup/n,ui/n)
    print("Previous files restored")
    sys.exit()
if not (a.sd/"start_local_sd.sh").is_file() or backup.exists():
    sys.exit("Incompatible card or existing backup")
for n in old:
    if not (ui/n).is_file() or digest(ui/n)!=old[n] or digest(src/n)!=new[n]:
        sys.exit("Unexpected file: "+n)
backup.mkdir()
for n in old:copy(ui/n,backup/n)
done=[]
try:
    for n in old:
        copy(src/n,ui/n)
        done.append(n)
except BaseException:
    for n in reversed(done):copy(backup/n,ui/n)
    raise
print("Orbit 0.18 installed")
