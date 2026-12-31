"""Install Orbit 0.19 on verified 0.17/0.18 cards, with reversible backups."""
from pathlib import Path
import argparse
import hashlib
import json
import os
import shutil
import sys

parser = argparse.ArgumentParser()
parser.add_argument("sd", type=Path)
parser.add_argument("--restore", action="store_true")
args = parser.parse_args()
src = Path(__file__).resolve().parent
ui = args.sd.resolve() / "bin/OrbitUI"
backup = ui / "backup-video-19"
manifest = backup / "manifest.json"
versions = {
    "ca8db2712bdf08f9f3d73bd55a4fa327a50c06ab169f76107127083907bc189a": {
        "run.sh": "8c604a6ef2500226d955174733d6684bac87ecedbd64ed8d165338fa66f9cf3b",
        "profile.sh": "fa2d4e4f532c678b20377e17b4b022c1ce8e2c21e5348e0990532c1d51ddc8b3",
    },
    "80d5e27bc66e7f32e6ca4136e5a81d99c346596e69b937851c6ec45d64030cda": {
        "run.sh": "8fd7dd34135d6237924b71c158279547bcfed4c3d586619e8093ad58e80bdc6b",
        "profile.sh": "fa2d4e4f532c678b20377e17b4b022c1ce8e2c21e5348e0990532c1d51ddc8b3",
    },
}

def digest(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()

def copy(source, target):
    temp = target.with_name(target.name + ".pending19")
    with source.open("rb") as a, temp.open("xb") as b:
        shutil.copyfileobj(a, b)
        b.flush()
        os.fsync(b.fileno())
    if digest(source) != digest(temp):
        raise IOError("Checksum mismatch")
    os.replace(temp, target)

if args.restore:
    if not manifest.is_file():
        sys.exit("Backup missing")
    entries = json.loads(manifest.read_text())
    for name, entry in entries.items():
        if not (ui / name).is_file() or digest(ui / name) != entry["new"]:
            sys.exit("Updated file changed: " + name)
        if entry["old"] and digest(backup / name) != entry["old"]:
            sys.exit("Backup changed: " + name)
    for name, entry in entries.items():
        if entry["old"]:
            copy(backup / name, ui / name)
        else:
            (ui / name).unlink()
    print("Previous files restored; backup retained")
    sys.exit()

exe = ui / "orbit-armhf"
if not (args.sd / "start_local_sd.sh").is_file() or not exe.is_file():
    sys.exit("Compatible SD not found")
old_hash = digest(exe)
if old_hash not in versions or backup.exists():
    sys.exit("Unsupported version or existing backup")
old = {"orbit-armhf": old_hash, **versions[old_hash]}
names = ["orbit-armhf", "run.sh", "profile.sh"] + sorted(p.name for p in src.glob("bezel-*.png"))
for name in names:
    if not (src / name).is_file():
        sys.exit("Source missing: " + name)
    if name in old:
        if not (ui / name).is_file() or digest(ui / name) != old[name]:
            sys.exit("Unexpected installed file: " + name)
    elif (ui / name).exists():
        sys.exit("Existing bezel file: " + name)
backup.mkdir()
entries = {}
for name in names:
    if name in old:
        copy(ui / name, backup / name)
    entries[name] = {"old": old.get(name), "new": digest(src / name)}
manifest.write_text(json.dumps(entries, indent=2))
done = []
try:
    for name in names:
        copy(src / name, ui / name)
        done.append(name)
except BaseException:
    for name in reversed(done):
        if name in old:
            copy(backup / name, ui / name)
        else:
            (ui / name).unlink()
    raise
print("Orbit 0.19 installed")
