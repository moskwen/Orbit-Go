"""Orbit Go. Python 3.9+, no dependencies."""
from pathlib import Path
import sys, subprocess, os, zlib, struct, random, math, re
root = Path(sys.argv[1]).resolve()
base = root/'bin/Orbit'
games = root/'Games/Orbit'
script = root/'start_local_sd.sh'
original = base/'original.sh'
patched = base/'installed.sh'
def replace(data):
    temp = root/'orbit-stage.sh'
    with temp.open('xb') as f:
        f.write(data)
        f.flush()
        os.fsync(f.fileno())
    temp.chmod(script.stat().st_mode & 0o777)
    subprocess.run(['sh','-n',str(temp)],check=True)
    os.replace(temp,script)
    if script.read_bytes()!=data: raise IOError('Readback failed')
if '--restore' in sys.argv:
    if script.read_bytes()!=patched.read_bytes(): sys.exit('Script changed. Restore manually.')
    replace(original.read_bytes())
    print('Original restored. Remove Games/Orbit and bin/Orbit after saving your profiles.')
    sys.exit()
source = script.read_bytes()
marker = b'#Assign a library core based off of folder name'
if source.count(marker)!=1 or b'Orbit Go' in source or any(x not in source for x in
    [b'RETRO_BINARY=/tmp/retroarch-1.22.2', b'APPEND_CFG=', b'/sdcard/Games/Launcher/Launcher.zip']):
    sys.exit('Incompatible script')
cfg=(root/'retroarch/config/retroarch.cfg').read_text()
if games.exists() or base.exists() or not (root/'bin/retroarch-1.22.2').is_file():
    sys.exit('Check installation or existing Orbit directories')
hook=Path(__file__).with_name('hook.sh').read_bytes()
data=source.replace(marker,hook+b'\n'+marker)
base.mkdir()
games.mkdir()
original.write_bytes(source)
patched.write_bytes(data)
if original.read_bytes()!=source: raise IOError('Backup failed')
def chunk(tag,b):
    return struct.pack('>I',len(b))+tag+b+struct.pack('>I',zlib.crc32(tag+b))
def rgb(s): return bytes.fromhex(s)
def art(i,colors):
    sky,low,light,accent,ink=map(rgb,colors)
    rng=random.Random(518)
    stars={(rng.randrange(320),rng.randrange(154)) for _ in range(92)}
    def mix(a,b,t): return bytes(round(x+(y-x)*t) for x,y in zip(a,b))
    def pixel(x,y):
        c=mix(sky,low,(y//8)/30)
        if (x,y) in stars: c=mix(c,light,.32)
        if i==0:
            u,v=x-260,y-162
            d=math.hypot(u,v)
            ring=math.hypot(u+v*.25,(v+u*.28)*5)
            if d<33: c=mix(low,accent,.13+.25*(1-d/33))
            if 49<ring<54 and (d>=33 or v+u*.28>0): c=mix(low,light,.48)
        elif i==1:
            h=135+20*math.sin(x/41)+7*math.cos(x/16)
            if 0<h-y<60: c=mix(c,accent,.32*(1-(h-y)/60)**2*(.8+.2*math.sin(x/3)))
        elif (x-254)**2+(y-164)**2<35**2 and (y<157 or y%6<3):
            c=mix(low,accent,.52-(y-128)/220)
        for j in range(3):
            h=185+j*15+9*math.sin(x/29+j*3)+5*math.cos(x/13)+abs(x%33-16)*.55
            if y>int(h): c=mix(low,ink,.35+j*.28)
        if x in (4,315) and 8<=y<=231: c=mix(low,accent,.55)
        if y in (4,235) and 8<=x<=311: c=mix(low,accent,.55)
        if y in (4,235) and 15<x<49 and x%9<6: c=accent
        return c
    raw=b''.join(b'\0'+b''.join(pixel(x,y) for x in range(320)) for y in range(240))
    return b'\x89PNG\r\n\x1a\n'+chunk(b'IHDR',struct.pack('>IIBBBBB',320,240,8,2,0,0,0))+chunk(b'IDAT',zlib.compress(raw,9))+chunk(b'IEND',b'')
for i,(name,palette) in enumerate([
    ('RetroArch','090F23 20264C E2ECFF FFC565 070C1C'),
    ('Aurora','041721 08343C DBFBF7 65FFBF 031219'),
    ('Sunset','1D102D 462043 FFE8DC FF996B 130D25')]):
    colors=palette.split()
    a,b,c,d,e=colors
    (base/(name+'.png')).write_bytes(art(i,colors))
    theme=dict(entry_normal=c,entry_hover=d,title=d,bg_dark=a,bg_light=a,border_dark=b,border_light=b,shadow=e,particle=c)
    (base/(name+'.theme.cfg')).write_text(''.join(f'rgui_{k}_color = "0xFF{v}"\n' for k,v in theme.items())+f'rgui_wallpaper = "{name}.png"\n')
    opts=dict(menu_driver='rgui',rgui_menu_color_theme='0',rgui_menu_theme_preset=f'/sdcard/bin/Orbit/{name}.theme.cfg',rgui_aspect_ratio='0',rgui_internal_upscale_level='0',rgui_particle_effect='0',content_show_add_entry='1',quit_on_close_content='0')
    for flag,keys in [('true','content_show_add content_show_history content_show_favorites content_show_playlists content_show_playlist_tabs settings_show_playlists menu_show_advanced_settings menu_show_load_core menu_show_load_content'),('false','video_shader_enable menu_enable_widgets rewind_enable run_ahead_enabled preemptive_frames_enable rgui_inline_thumbnails rgui_border_filler_enable menu_show_load_content_animation')]:
        opts.update(dict.fromkeys(keys.split(),flag))
    lines=[l for l in cfg.splitlines() if l.partition('=')[0].strip() not in opts]
    (base/(name+'.cfg')).write_text('\n'.join(lines+[f'{k} = "{v}"' for k,v in opts.items()])+'\n')
    (games/(name+'.zip')).touch()
if script.read_bytes()!=source: sys.exit('Script changed')
replace(data)
print('Orbit Go installed')
