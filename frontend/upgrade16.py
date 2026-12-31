"""Upgrade supported Orbit visual builds with a reversible executable backup."""
from pathlib import Path
import hashlib, os, shutil, sys
ui = Path(sys.argv[1]) / "bin/OrbitUI"
src = Path(__file__).resolve().parent
backup = ui / "backup-visual-16"
current = "80d5e27bc66e7f32e6ca4136e5a81d99c346596e69b937851c6ec45d64030cda"
supported = {
    "ca8db2712bdf08f9f3d73bd55a4fa327a50c06ab169f76107127083907bc189a",
    "b5daa1cc4d1fea6ec7c39f6c4d2a836e5116c8434f7ba213843f1407b6dc62ca",
    "0e92c4242293fa392a21406851835f968d8e9fa9317ece987cb4e3f73753626e",
    "bc15fb43ac0e02c1e0dab13ae117566fda2f71cedf96e870523203cd615e7d13",
}
def digest(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()
def copy(source, dest):
    temp = dest.with_name(dest.name + ".pending16")
    with source.open("rb") as a, temp.open("xb") as b:
        shutil.copyfileobj(a, b)
        b.flush()
        os.fsync(b.fileno())
    if digest(source) != digest(temp):
        raise IOError("Checksum mismatch")
    os.replace(temp, dest)
if "--restore" in sys.argv:
    if digest(ui / "orbit-armhf") != current or digest(backup / "orbit-armhf") not in supported:
        sys.exit("Versão diferente")
    copy(backup / "orbit-armhf", ui / "orbit-armhf")
    sys.exit()
if backup.exists() or digest(ui / "orbit-armhf") not in supported or digest(src / "orbit-armhf") != current:
    sys.exit("Versão diferente")
backup.mkdir()
copy(ui / "orbit-armhf", backup / "orbit-armhf")
copy(src / "orbit-armhf", ui / "orbit-armhf")
print("Atualização visual instalada")
