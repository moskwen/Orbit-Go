"""Install an Orbit RetroArch payload supplied alongside the frontend."""
from pathlib import Path
import argparse, hashlib, os, shutil, sys, json
from net.settings import profile

p=argparse.ArgumentParser()
p.add_argument('sd',type=Path)
p.add_argument('payload',type=Path)
p.add_argument('--restore',action='store_true')
args=p.parse_args()
sd=args.sd.resolve(); payload=args.payload.resolve()
root=sd/'bin/OrbitNet'
backup=sd/'bin/OrbitNet-backup-bundle'
src=Path(__file__).resolve().parent

def digest(p):
 h=hashlib.sha256()
 with p.open('rb') as f:
  for b in iter(lambda:f.read(1024*1024),b''):h.update(b)
 return h.hexdigest()

def put(source,dest):
 dest.parent.mkdir(parents=True,exist_ok=True)
 tmp=dest.with_name(dest.name+'.orbit-pending')
 with source.open('rb') as f,tmp.open('xb') as g:
  shutil.copyfileobj(f,g)
  g.flush()
  os.fsync(g.fileno())
 if digest(source)!=digest(tmp):raise IOError('Checksum mismatch')
 os.replace(tmp,dest)

if not (sd/'start_local_sd.sh').is_file() or not (sd/'Games').is_dir():
 sys.exit('Expected a compatible GameStation Go SD layout')
names=['retroarch-net','net.sh','config/net.cfg']
if args.restore:
 if not (backup/'manifest.json').is_file():sys.exit('Backup missing')
 manifest=json.loads((backup/'manifest.json').read_text())
 for name,prior in manifest.items():
  if prior:put(backup/name,root/name)
  elif (root/name).is_file():(root/name).unlink()
 print('Previous RetroArch configuration restored')
 sys.exit()
binary=payload/'retroarch-net'
if not binary.is_file() or not (payload/'SHA256SUMS.json').is_file():sys.exit('RetroArch payload missing')
expected=json.loads((payload/'SHA256SUMS.json').read_text())['retroarch-net']
if digest(binary)!=expected:sys.exit('RetroArch checksum mismatch')
with binary.open('rb') as f:header=f.read(52)
if header[:6]!=b'\x7fELF\x01\x01' or header[18:20]!=b'\x28\x00' or not header[37]&4:
 sys.exit('Expected ARM hard-float ELF')
if backup.exists():sys.exit('Backup already exists')
backup.mkdir(parents=True)
manifest={}
for name in names:
 f=root/name
 manifest[name]=f.is_file()
 if f.is_file():put(f,backup/name)
(backup/'manifest.json').write_text(json.dumps(manifest))
try:
 (root/'config').mkdir(parents=True,exist_ok=True)
 cfg=root/'config/net.cfg'
 if not cfg.exists():
  seeds=[sd/'retroarch/retroarch.cfg',sd/'bin/Orbit/RetroArch.cfg']
  seed=next((f.read_text(errors='replace') for f in seeds if f.is_file()),'')
  cfg.write_text(profile(seed))
 else:
  # Preserve user settings while correcting the updater paths.
  import re
  text=cfg.read_text(errors='replace')
  opts={'libretro_info_path':'/mnt/sdcard/bin/OrbitNet/info','libretro_directory':'/mnt/sdcard/bin/OrbitNet/cores','core_updater_show_experimental_cores':'true','core_info_cache_enable':'false'}
  for key,value in opts.items():
   text=re.sub(r'(?m)^'+re.escape(key)+r'\s*=.*\n?','',text)
   text+='\n'+key+' = "'+value+'"\n'
  cfg.write_text(text)
 for folder in ('cores','info','assets'):
  target=root/folder
  stock=sd/'retroarch'/folder
  if not target.exists():
   if stock.is_dir():shutil.copytree(stock,target)
   else:target.mkdir()
 put(binary,root/'retroarch-net')
 put(src/'net/net.sh',root/'net.sh')
except BaseException:
 for name,prior in manifest.items():
  if prior:put(backup/name,root/name)
  elif (root/name).is_file():(root/name).unlink()
 raise
print('RetroArch Net 1.22.2 installed. Existing cores and saves preserved.')
