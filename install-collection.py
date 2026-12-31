"""Install Orbit and the locally supplied RetroArch payload on a compatible SD."""
from pathlib import Path
import argparse
import hashlib
import json
import subprocess
import sys

parser = argparse.ArgumentParser()
parser.add_argument("sd", type=Path)
parser.add_argument("--payload", type=Path, default=Path(__file__).resolve().parent / "payload")
parser.add_argument("--restore", action="store_true")
args = parser.parse_args()
root = Path(__file__).resolve().parent
ui = root / "frontend"
sd = args.sd.resolve()
installed = sd / "bin/OrbitUI"
record = installed / "collection-install.json"

def run(*command):
    subprocess.run([sys.executable, *map(str, command)], check=True)

def digest(path):
    h = hashlib.sha256()
    with path.open("rb") as stream:
        for chunk in iter(lambda: stream.read(1024 * 1024), b""):
            h.update(chunk)
    return h.hexdigest()

def restore_frontend(mode):
    if mode == "fresh":
        run(ui / "setup.py", sd, "--restore")
    elif mode == "upgrade":
        run(ui / "upgrade16.py", sd, "--restore")
    elif mode == "card":
        run(ui / "update-card.py", sd, "--restore")
    elif mode == "card18":
        run(ui / "update-card18.py", sd, "--restore")
    elif mode == "card19":
        run(ui / "update-card19.py", sd, "--restore")

if args.restore:
    if not record.is_file():
        sys.exit("Collection installation record missing")
    mode = json.loads(record.read_text())["frontend"]
    run(ui / "install-retroarch.py", sd, args.payload, "--restore")
    restore_frontend(mode)
    record.unlink()
    sys.exit()

binary = args.payload / "retroarch-net"
checksums = args.payload / "SHA256SUMS.json"
if not binary.is_file() or not checksums.is_file():
    sys.exit("Missing RetroArch payload")
if digest(binary) != json.loads(checksums.read_text())["retroarch-net"]:
    sys.exit("RetroArch checksum mismatch")
if not (sd / "start_local_sd.sh").is_file() or not (sd / "Games").is_dir():
    sys.exit("Expected a compatible GameStation Go SD layout")
if record.exists() or (sd / "bin/OrbitNet-backup-bundle").exists():
    sys.exit("Existing bundle backup requires inspection")

exe = installed / "orbit-armhf"
mode = "current"
if not exe.exists():
    run(ui / "setup.py", sd)
    mode = "fresh"
elif digest(exe) != digest(ui / "orbit-armhf"):
    if digest(exe) in {
        "ca8db2712bdf08f9f3d73bd55a4fa327a50c06ab169f76107127083907bc189a",
        "80d5e27bc66e7f32e6ca4136e5a81d99c346596e69b937851c6ec45d64030cda",
    }:
        run(ui / "update-card19.py", sd)
        mode = "card19"
    else:
        run(ui / "update-card.py", sd)
        mode = "card"

try:
    run(ui / "install-retroarch.py", sd, args.payload)
except subprocess.CalledProcessError:
    restore_frontend(mode)
    raise
record.write_text(json.dumps({"frontend": mode}))
print("Orbit and RetroArch installed.")
