from pathlib import Path
import sys,shutil,os,hashlib
ui=Path(sys.argv[1])/'bin/OrbitUI'
src=Path(__file__).resolve().parent
backup=ui/'backup-0.14-account'
def digest(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def copy(a,b):
 t=b.with_name(b.name+'.pending15')
 with a.open('rb') as f,t.open('xb') as g:
  shutil.copyfileobj(f,g)
  g.flush()
  os.fsync(g.fileno())
 if digest(a)!=digest(t):raise IOError(t)
 os.replace(t,b)
if '--restore' in sys.argv:
 if digest(ui/'orbit-armhf')!='0e92c4242293fa392a21406851835f968d8e9fa9317ece987cb4e3f73753626e' or not backup.is_dir():sys.exit('Versão diferente')
 for n in ['orbit-armhf','screenscraper.h']:copy(backup/n,ui/n)
 sys.exit()
if backup.exists() or digest(ui/'orbit-armhf')!='c9585ceaaf4a5bedd9fd593400a330396c8913029867b7b91f2b258c47c38313':sys.exit('Requer 0.14')
if digest(src/'orbit-armhf')!='0e92c4242293fa392a21406851835f968d8e9fa9317ece987cb4e3f73753626e' or digest(src/'screenscraper.h')!='99cbe69ae18bf650c6c0d348fc8aa0705e50abb6176597e5519a51294d04cde7':sys.exit('Build diferente')
backup.mkdir()
for n in ['orbit-armhf','screenscraper.h']:copy(ui/n,backup/n)
try:
 for n in ['screenscraper.h','orbit-armhf']:copy(src/n,ui/n)
except BaseException:
 for n in ['orbit-armhf','screenscraper.h']:copy(backup/n,ui/n)
 raise
print('Conta atualizada')
