"""Install on Orbit 0.1 cards, rebuild index or restore the previous script."""
from controls import tags,mame
import sys, os, re, subprocess
from pathlib import Path
src=Path(__file__).resolve().parent
sd=Path(sys.argv[1]).resolve()
ui=sd/'bin/OrbitUI'
base=sd/'bin/Orbit'
script=sd/'start_local_sd.sh'
trigger=sd/'Games/Orbit/OrbitGo.zip'
before=ui/'previous.sh'
after=ui/'installed.sh'
def write(path,data):
    tmp=path.with_name(path.name+'.orbit-tmp')
    with tmp.open('xb') as f:
        f.write(data)
        f.flush()
        os.fsync(f.fileno())
    if tmp.read_bytes()!=data: raise IOError(tmp)
    if path.suffix=='.sh':
        subprocess.run(['sh','-n',str(tmp)],check=True)
        tmp.chmod(script.stat().st_mode & 0o777)
    os.replace(tmp,path)
    if path.read_bytes()!=data: raise IOError(path)
if '--restore' in sys.argv:
    if script.read_bytes()!=after.read_bytes() or before.read_bytes()!=(base/'installed.sh').read_bytes():
        sys.exit('Script changed, inspect backups first')
    if trigger.exists() and trigger.stat().st_size: sys.exit('Trigger changed')
    write(script,before.read_bytes())
    trigger.unlink(missing_ok=True)
    sys.exit()
original=script.read_bytes()
update='--index' in sys.argv
if update:
    if original!=after.read_bytes(): sys.exit('Different installation')
elif ui.exists() or trigger.exists() or original!=(base/'installed.sh').read_bytes() or original.count(b'# Orbit Go 0.1')!=1:
    sys.exit('Requires unmodified Orbit 0.1 script and unused OrbitUI directory')
for p in (base/'RetroArch.cfg',sd/'retroarch/assets/font.ttf'):
    if not p.is_file() or not p.stat().st_size: sys.exit(str(p))
systems=set(re.findall(r'/sdcard/games/([^/*]+)/\*\)',original.decode()))
extensions=set('zip 7z a26 a52 a78 atr xex lnx nes fds sfc smc gb gbc gba md gen sms gg 32x pce ngp ngc ws wsc col int vec rom z64 adf d64 t64 prg tap z80 chd cue m3u pbp iso wad'.split())
db=mame(sd/'mame.xml')
lines=[]
for folder in sorted((sd/'Games').iterdir(),key=lambda x:x.name.casefold()):
    key=folder.name.lower().replace(' ','')
    if key not in systems or folder.is_symlink() or not folder.is_dir(): continue
    for game in sorted(folder.iterdir(),key=lambda x:x.name.casefold()):
        if game.name.startswith('.') or game.suffix[1:].lower() not in extensions or game.is_symlink() or not game.is_file(): continue
        path=folder.name+'/'+game.name
        if any(ord(c)<32 for c in path):continue
        lines.append(f'{folder.name}\t{path}\t{game.stem}\t{tags(key,game.stem,db)}\n')
index=''.join(lines).encode()
if len(lines)>50000 or len(index)>12*1024*1024: sys.exit('Index exceeds budget')
print(len(lines),'games')
if update:
    write(ui/'index.tsv',index)
    sys.exit()
binary=(src/'orbit-armhf').read_bytes()
if binary[:5]!=b'\x7fELF\x01' or binary[18:20]!=b'\x28\x00': sys.exit('Expected ARM ELF')
hook=b'''if [ "$4" = "/sdcard/Games/Orbit/OrbitGo.zip" ]; then
    sh /sdcard/bin/OrbitUI/run.sh "$APPEND_CFG" "$RETRO_BINARY"
    exit $?
fi
'''
patched=original.replace(b'# Orbit Go 0.1',hook+b'# Orbit Go 0.1')
marker=b'#Change the button LEDs'
if patched.count(marker)!=1:sys.exit('Unsupported control hook')
patched=patched.replace(marker,b'if [ "$ORBIT_PROFILE" = "yes" ]; then . /sdcard/bin/OrbitUI/profile.sh; fi\n'+marker)
extras=[p.name for p in src.glob("bezel-*.png")]+["language.h","screenscraper.h","librebaskerville.font","OFL-librebaskerville.txt","pixelifysans.font","OFL-pixelifysans.txt"]+['bangers.font', 'OFL-bangers.txt', 'pressstart2p.font', 'OFL-pressstart2p.txt', 'silkscreen.font', 'OFL-silkscreen.txt', 'electrolize.font', 'OFL-electrolize.txt', 'cousine.font', 'OFL-cousine.txt']+["cores.idx",'anton.font', 'OFL-anton.txt', 'jersey10.font', 'OFL-jersey10.txt', 'quantico.font', 'OFL-quantico.txt', 'russoone.font', 'OFL-russoone.txt', 'tomorrow.font', 'OFL-tomorrow.txt', 'vt323.font', 'OFL-vt323.txt']+['audiowide.font', 'changa.font', 'exo2.font', 'ibmplexmono.font', 'orbitron.font', 'rajdhani.font', 'rubik.font', 'saira.font', 'tektur.font', 'OFL-audiowide.txt', 'OFL-changa.txt', 'OFL-exo2.txt', 'OFL-ibmplexmono.txt', 'OFL-orbitron.txt', 'OFL-rajdhani.txt', 'OFL-rubik.txt', 'OFL-saira.txt', 'OFL-tektur.txt']+['OFL-Barlow.txt','OFL-Oxanium.txt','space.font','oxanium.font','barlow.font','preview-armhf','orbit.atlas','scrape.sh','SpaceGrotesk.ttf','OFL.txt','profile.sh','scrape-armhf','cacert.pem']
for name in extras:
    if not (src/name).is_file():sys.exit('Missing '+name)
ui.mkdir()
for name in extras:write(ui/name,(src/name).read_bytes())
write(before,original)
write(after,patched)
write(ui/'orbit-armhf',binary)
write(ui/'run.sh',(src/'run.sh').read_bytes())
write(ui/'index.tsv',index)
if script.read_bytes()!=original:sys.exit('Script changed')
write(script,patched)
trigger.touch(exist_ok=False)
