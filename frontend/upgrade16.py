"""Install the visual update on an Orbit account-update card."""
from pathlib import Path
import hashlib,os,sys,shutil
ui=Path(sys.argv[1])/'bin/OrbitUI'
src=Path(__file__).resolve().parent
backup=ui/'backup-visual-16'
def digest(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def copy(a,b):
 t=b.with_name(b.name+'.pending16')
 with a.open('rb') as f,t.open('xb') as g:
  shutil.copyfileobj(f,g)
  g.flush()
  os.fsync(g.fileno())
 if digest(a)!=digest(t):raise IOError(t)
 os.replace(t,b)
if '--restore' in sys.argv:
 if digest(ui/'orbit-armhf')!='bc15fb43ac0e02c1e0dab13ae117566fda2f71cedf96e870523203cd615e7d13' or digest(backup/'orbit-armhf')!='0e92c4242293fa392a21406851835f968d8e9fa9317ece987cb4e3f73753626e':sys.exit('Versão diferente')
 copy(backup/'orbit-armhf',ui/'orbit-armhf')
 sys.exit()
if backup.exists() or digest(ui/'orbit-armhf')!='0e92c4242293fa392a21406851835f968d8e9fa9317ece987cb4e3f73753626e' or digest(src/'orbit-armhf')!='bc15fb43ac0e02c1e0dab13ae117566fda2f71cedf96e870523203cd615e7d13':sys.exit('Versão diferente')
backup.mkdir()
copy(ui/'orbit-armhf',backup/'orbit-armhf')
copy(src/'orbit-armhf',ui/'orbit-armhf')
print('Atualização visual instalada')
