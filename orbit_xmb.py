"""Orbit Go 0.1 — python3 orbit_xmb.py /Volumes/atari [--restore]"""
from pathlib import Path
import os, re, sys
d=Path(sys.argv[1])/'bin/Orbit'
p=d/'RetroArch.cfg'
backup=d/'before-xmb.bak'
data=p.read_bytes()
if '--restore' in sys.argv:
    new=backup.read_bytes()
    if b'menu_driver =' not in new: sys.exit('Backup inválido')
else:
    if backup.exists(): sys.exit('Backup existente. Verifique antes de substituir.')
    s=data.decode()
    fields='quick_menu_show_add_to_favorites quick_menu_show_add_to_playlist quick_menu_show_close_content quick_menu_show_core_options_flush quick_menu_show_replay quick_menu_show_reset_core_association quick_menu_show_set_core_association quick_menu_show_start_recording quick_menu_show_start_streaming menu_show_online_updater menu_show_core_updater menu_show_help menu_show_latency menu_show_rewind settings_show_achievements settings_show_ai_service settings_show_power_management settings_show_recording settings_show_user settings_show_playlists menu_show_advanced_settings content_show_explore content_show_images content_show_music core_updater_auto_backup'
    opts=dict.fromkeys(fields.split(),'true')
    opts['menu_driver']='xmb'
    for key,val in opts.items():
        s,n=re.subn('^'+key+r' *= *"[^"\n]*"',f'{key} = "{val}"',s,flags=re.M)
        if n!=1: sys.exit('Verifique a configuração de '+key)
    new=s.encode()
    with backup.open('xb') as f: f.write(data)
    if backup.read_bytes()!=data: sys.exit('Falha no backup')
tmp=d/'orbit-xmb.tmp'
with tmp.open('xb') as f:
    f.write(new)
    f.flush()
    os.fsync(f.fileno())
if tmp.read_bytes()!=new or p.read_bytes()!=data: sys.exit('Falha na verificação')
os.replace(tmp,p)
if p.read_bytes()!=new: sys.exit('Falha na gravação')
print('OK')
