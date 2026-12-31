from pathlib import Path
import sys,os,shutil
from hashlib import sha256
sd=Path(sys.argv[1]).resolve()
ui=sd/'bin/OrbitUI'
src=Path(__file__).resolve().parent
backup=ui/'backup-0.13-gui'
old={'orbit-armhf': 'a063377e7e6409788fefa1fca9b6553ddd788ecfd013b40271da76692e00bae9', 'scrape-armhf': '2e35de29dfb8985f09ff130c9ae5bf04df265d6ac2e8984e1d10feaf5a896394', 'orbit.c': '42fb7327f4220ac1c24cd13bf22c4b629f5af64bcaf0c1be62e269bbeeded3d6', 'appearance.h': '86c0487e11ce02f04d854c5711c6a76bb2fb253e2f6e9c1cf21e807383f6bd62', 'dashboard.h': '14a4890c4977e4f8756c47ae8fea604f4487902999587661a2f857a7f11194b4', 'screenscraper.h': None, 'language.h': None}
new={'orbit-armhf': 'c9585ceaaf4a5bedd9fd593400a330396c8913029867b7b91f2b258c47c38313', 'scrape-armhf': '7bc89bfe8ca29b61cbe48a5a91179181dc32e8408ee9b54fd1df1f414e0aa7d9', 'orbit.c': '2d9c31097de769fbe66d5a22eb0f6685668da26bfa9f81b249ed3e71ba26660f', 'appearance.h': '86cfb0a937932a2887128ea9966a17c58c258b16f346568acd48809c7f380f2f', 'dashboard.h': 'e4af90fcf4857283e243e34e6693f681075d9e5912ba29e2c46bbfde05734386', 'screenscraper.h': '631b034ad053e506452f65fcf55bbd4d7173db76a79bcee4d09343d89be4ea85', 'language.h': '434ad37ded6d65ad15915028abcca43098562d71688453a4a858a4d18dad41ec'}
extras=['librebaskerville.font', 'pixelifysans.font', 'OFL-librebaskerville.txt', 'OFL-pixelifysans.txt']
def digest(p):return sha256(p.read_bytes()).hexdigest()
def copy(a,b):
 tmp=b.with_name(b.name+'.pending14')
 with a.open('rb') as f,tmp.open('xb') as g:
  shutil.copyfileobj(f,g)
  g.flush()
  os.fsync(g.fileno())
 if digest(a)!=digest(tmp):raise IOError(tmp)
 os.replace(tmp,b)
if '--restore' in sys.argv:
 if digest(ui/'orbit-armhf')!=new['orbit-armhf']:sys.exit('Versão diferente')
 for n,h in old.items():
  if h and digest(backup/n)!=h:sys.exit('Backup diferente')
 for n,h in old.items():
  if h:copy(backup/n,ui/n)
 sys.exit()
if backup.exists() or digest(ui/'orbit-armhf')!=old['orbit-armhf']:sys.exit('Requer Orbit 0.13')
for n,h in new.items():
 if digest(src/n)!=h:sys.exit('Build diferente')
for n,h in old.items():
 if h and digest(ui/n)!=h:sys.exit('Arquivo local diferente: '+n)
 if not h and (ui/n).exists():sys.exit('Arquivo local existente: '+n)
backup.mkdir()
for n,h in old.items():
 if h:copy(ui/n,backup/n)
try:
 for n in extras+[n for n in new if n not in ('orbit-armhf','scrape-armhf')]+['scrape-armhf','orbit-armhf']:
  copy(src/n,ui/n)
except BaseException:
 for n,h in old.items():
  if h:copy(backup/n,ui/n)
 raise
print('Orbit 0.14 instalado')
