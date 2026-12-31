"""Install the controls, language and Wi-Fi update on Orbit 0.16."""
from pathlib import Path
import argparse, hashlib, json, os, shutil, sys
p=argparse.ArgumentParser()
p.add_argument("sd",type=Path)
p.add_argument("--restore",action="store_true")
a=p.parse_args()
src=Path(__file__).resolve().parent
ui=a.sd.resolve()/"bin/OrbitUI"
backup=ui/"backup-controls-17"
old_expected={'orbit-armhf': 'b5daa1cc4d1fea6ec7c39f6c4d2a836e5116c8434f7ba213843f1407b6dc62ca', 'scrape-armhf': 'e5e24500a2f2da6afa11d833f2bc11c83d55ea8ea9553ed9e5c25243377e475b', 'run.sh': '5bb7fa3068f6b69d648062a798ac26db8649244dbba9229028f79ad3dea243a4', 'profile.sh': 'a19d941c2c21e1a428d769278d37dafc82fcf4e781f4dcefba87c2c5fa36c7a8'}
new_expected={'orbit-armhf': 'ca8db2712bdf08f9f3d73bd55a4fa327a50c06ab169f76107127083907bc189a', 'scrape-armhf': 'ab52f4c0162d0d8e0f807be6ea9d89bbd5bd71a83af312a6dd62c74aeeb5a250', 'run.sh': '8c604a6ef2500226d955174733d6684bac87ecedbd64ed8d165338fa66f9cf3b', 'profile.sh': 'fa2d4e4f532c678b20377e17b4b022c1ce8e2c21e5348e0990532c1d51ddc8b3', 'Orbit-idiomas.txt': '00a54c6cd5488f4ae9bc386b5d1572d2f9a4bc897d2c3edf893aa032d5158809'}
def digest(p):
    return hashlib.sha256(p.read_bytes()).hexdigest()
def copy(a,b):
    t=b.with_name(b.name+".pending17")
    with a.open("rb") as x,t.open("xb") as y:
        shutil.copyfileobj(x,y)
        y.flush()
        os.fsync(y.fileno())
    if digest(a)!=digest(t): raise IOError("Checksum mismatch")
    os.replace(t,b)
if a.restore:
    manifest=json.loads((backup/"manifest.json").read_text())
    for n,h in manifest.items():
        if n not in new_expected or digest(ui/n)!=new_expected[n]:
            sys.exit("Updated file changed")
        if h and digest(backup/n)!=h:sys.exit("Backup changed")
    config_record=backup/"appearance-state.json"
    if config_record.is_file():
        info=json.loads(config_record.read_text())
        cfg=ui/"appearance.cfg"
        if digest(cfg)!=info["installed"] or digest(backup/"appearance.cfg")!=info["old"]:
            sys.exit("Appearance settings changed; restore manually from backup")
    for n,h in manifest.items():
        if h:copy(backup/n,ui/n)
        else:(ui/n).unlink()
    if config_record.is_file():copy(backup/"appearance.cfg",cfg)
    print("Previous files restored")
    sys.exit()
if not (a.sd/"start_local_sd.sh").is_file() or backup.exists():
    sys.exit("Incompatible SD or backup already exists")
for n,h in old_expected.items():
    if not (ui/n).is_file() or digest(ui/n)!=h:sys.exit("Unexpected installed file: "+n)
for n,h in new_expected.items():
    if digest(src/n)!=h:sys.exit("Unexpected source file: "+n)
backup.mkdir()
manifest={}
for n in new_expected:
    manifest[n]=digest(ui/n) if (ui/n).is_file() else None
    if manifest[n]:copy(ui/n,backup/n)
(backup/"manifest.json").write_text(json.dumps(manifest,indent=2))
done=[]
try:
    for n in new_expected:
        copy(src/n,ui/n)
        done.append(n)
except BaseException:
    for n in reversed(done):
        if manifest[n]:copy(backup/n,ui/n)
        else:(ui/n).unlink()
    raise
cfg=ui/"appearance.cfg"
if cfg.is_file():
    values=cfg.read_text().split()
    if len(values)==10 and all(x.isdigit() for x in values):
        copy(cfg,backup/"appearance.cfg")
        old=digest(cfg)
        values[9]="1"
        temp=cfg.with_name(cfg.name+".pending17")
        temp.write_text(" ".join(values)+"\n")
        os.replace(temp,cfg)
        (backup/"appearance-state.json").write_text(json.dumps({"old":old,"installed":digest(cfg)}))
print("Orbit controls, language and Wi-Fi update installed")
