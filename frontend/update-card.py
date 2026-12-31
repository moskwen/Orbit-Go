"""Update a supported Orbit SD installation with a reversible runtime backup."""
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
backup = ui / "backup-card-update"
record = backup / "manifest.json"
known = {
    "61f62f78721e1367eb5163c4e9b2a4767f0e48492cf763d78aaf7b0f19543196",
    "b5daa1cc4d1fea6ec7c39f6c4d2a836e5116c8434f7ba213843f1407b6dc62ca",
    "0e92c4242293fa392a21406851835f968d8e9fa9317ece987cb4e3f73753626e",
    "bc15fb43ac0e02c1e0dab13ae117566fda2f71cedf96e870523203cd615e7d13",
}
def digest(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()
def copy(source, target):
    temp = target.with_name(target.name + ".orbit-update-tmp")
    with source.open("rb") as a, temp.open("xb") as b:
        shutil.copyfileobj(a, b)
        b.flush()
        os.fsync(b.fileno())
    if digest(source) != digest(temp):
        raise IOError("Checksum mismatch")
    os.replace(temp, target)

if args.restore:
    if not record.is_file():
        sys.exit("Backup not found")
    manifest = json.loads(record.read_text())
    for name, entry in manifest.items():
        target = ui / name
        if not target.is_file() or digest(target) != entry["new"]:
            sys.exit("Updated file changed: " + name)
        if entry["old"] and digest(backup / name) != entry["old"]:
            sys.exit("Backup changed: " + name)
    for name, entry in manifest.items():
        if entry["old"]:
            copy(backup / name, ui / name)
        else:
            (ui / name).unlink()
    print("Previous Orbit files restored; backup retained.")
    sys.exit()

if not (args.sd / "start_local_sd.sh").is_file() or not (ui / "orbit-armhf").is_file():
    sys.exit("Compatible Orbit SD not found")
if digest(ui / "orbit-armhf") not in known:
    sys.exit("Unsupported Orbit executable; no changes made")
if backup.exists():
    sys.exit("Backup already exists; inspect it before updating")

names = [p.name for p in src.glob("bezel-*.png")] + ["run.sh", "scrape-armhf", "orbit-armhf", "profile.sh", "Orbit-idiomas.txt"]
names += [p.name for p in src.glob("*.font")]
names += [p.name for p in src.glob("OFL-*.txt")]
names = list(dict.fromkeys(names))
# Existing fonts may be user-customized. Keep them unless absent.
names = [n for n in names if n in ("run.sh", "scrape-armhf", "orbit-armhf", "profile.sh") or not (ui / n).exists()]
for name in names:
    if not (src / name).is_file():
        sys.exit("Missing source: " + name)
backup.mkdir()
manifest = {}
for name in names:
    target = ui / name
    old = digest(target) if target.is_file() else None
    if old:
        copy(target, backup / name)
    manifest[name] = {"old": old, "new": digest(src / name)}
record.write_text(json.dumps(manifest, indent=2))
done = []
try:
    for name in names:
        copy(src / name, ui / name)
        done.append(name)
except BaseException:
    for name in reversed(done):
        if manifest[name]["old"]:
            copy(backup / name, ui / name)
        else:
            (ui / name).unlink()
    raise
print("Orbit updated. Previous files backed up in", backup)
