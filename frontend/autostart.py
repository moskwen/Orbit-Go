"""Optional boot experiment for Orbit 0.6 installations."""
from pathlib import Path
import sys, subprocess, os
root=Path(sys.argv[1]).resolve()
d=root/'bin/OrbitUI'
target=root/'bin/AGSG_CCF_FE/launcher.sh'
backup=d/'launcher.original'
flag=root/'.useLauncher'
wrapper=Path(__file__).with_name('autostart.sh').read_bytes()
def write(data):
    tmp=d/'boot-stage.sh'
    with tmp.open('xb') as f:
        f.write(data)
        f.flush()
        os.fsync(f.fileno())
    subprocess.run(['sh','-n',str(tmp)],check=True)
    os.replace(tmp,target)
    if target.read_bytes()!=data: raise IOError('Readback failed')
if '--restore' in sys.argv:
    if target.read_bytes()!=wrapper or not backup.is_file(): sys.exit('Check launcher backup')
    if flag.exists():
        if flag.stat().st_size: sys.exit('Marker changed')
        flag.unlink()
    write(backup.read_bytes())
    backup.unlink()
    sys.exit()
if flag.exists() or backup.exists() or target.read_bytes()==wrapper: sys.exit('Existing boot setup, stopping')
if (root/'start_local_sd.sh').read_bytes()!=(d/'installed.sh').read_bytes(): sys.exit('Orbit installation changed')
for p in (d/'run.sh',d/'orbit-armhf',d/'orbit.atlas',root/'bin/retroarch-1.22.2',root/'retroarch/config/handheld_mode.cfg'):
    if not p.stat().st_size: sys.exit(str(p))
original=target.read_bytes()
if b'/tmp/launcher_bin' not in original: sys.exit('Unknown launcher')
backup.write_bytes(original)
if backup.read_bytes()!=original: sys.exit('Backup failed')
try:
    write(wrapper)
    flag.touch(exist_ok=False)
except BaseException:
    write(original)
    backup.unlink()
    raise
