"""Run with python3 check.py /path/to/native/orbit. No real SD card required."""
import subprocess as sp
import sys
from pathlib import Path
from tempfile import TemporaryDirectory
from controls import tags
exe=Path(sys.argv[1]).resolve()
src=Path(__file__).resolve().parent
with TemporaryDirectory() as tmp:
    root=Path(tmp)
    samples=[('MAME','tempest'),('MAME','centiped'),('MAME','raiden'),('NES','Arkanoid (USA)'),('NES','Pinball (Japan, USA)')]
    lines=[f'{s}\t{s}/{t}.zip\t{t}\t{tags(s.lower(),t,{})}\n' for s,t in samples]
    (root/'index.tsv').write_text(''.join(lines))
    def run(keys,expected,exitcode=0):
        p=sp.run([exe,'--test',keys],cwd=root,text=True,capture_output=True)
        assert (p.returncode,p.stdout.strip())==(exitcode,expected),(keys,p)
    for i,n in enumerate([1,1,1,3,1,3],1):run('y'*i,f'0 0 {n} 0')
    run('ay','0 0 1 0')
    run('yyyyysaaaaba','NES/Pinball (Japan, USA).zip',42)
    assert (root/'launch').read_text().strip()=='1 7 4 16'
    run('sdaba','NES/Pinball (Japan, USA).zip',42)
    assert (root/'launch').read_text().strip()=='2 7 4 16'
    sh=(src/'profile.sh').read_text().replace('/sdcard/bin/OrbitUI/launch','launch').replace('/tmp/orbit-extra.cfg','extra.cfg').replace('/mnt/sdcard/bin/gsgparm','echo')
    for rotate,expected in [(1,1),(2,3)]:
        for flip,pair in enumerate(['l r','left right','b a','r l','right left','a b','left a','a left'],1):
            (root/'launch').write_text(f'{rotate} {flip} 4 16\n')
            output=sp.check_output(['sh','-c','GAME_LIB=fceumm_libretro.so\nAPPEND_CFG=base.cfg\n'+sh+'\necho "$APPEND_CFG"'],cwd=root,text=True)
            assert 'Y,0,A,B,dpad' in output and 'base.cfg|extra.cfg' in output
            cfg=dict(s.split(' = ') for s in (root/'extra.cfg').read_text().splitlines())
            assert cfg['video_rotation']==f'"{expected}"'
            for btn,value in zip(pair.split(),[4,23]):assert cfg['input_player1_'+btn+'_btn']==f'"{value}"'
    (root/'state').unlink()
    (root/'index.tsv').write_text(''.join(f'NES\tNES/Game{i}.zip\tGame{i}\t0\n' for i in range(50000)))
    run('au','0 49999 50000 0')
    run('auxa','NES/Game49999.zip',42)
    run('r','1 0 1 1')
    run('rr','2 0 1 1')
    print('OK: filters, saved Pinball profile, 16 rotation/button pairs, 50k entries, favorites and recent games')
    for f in ['state','recent.txt','favorites.txt','profiles.tsv','studio.tsv']:
        (root/f).unlink(missing_ok=True)
    (root/'index.tsv').write_text('NES\tNES/Super Mario.zip\tSuper Mario\t0\nMAME\tMAME/Centipede.zip\tCentipede\t4\n')
    run('62746','0 0 1 0')
    run('627469b','0 0 1 0')
    run('62746sdddddaba','NES/Super Mario.zip',42)
    enabled,token,mouse=(root/'session').read_text().split()
    assert enabled=='1' and len(token)==8
    run('w','2 0 1 0')
    run('wa','NES/Super Mario.zip',42)
    sh=sh.replace('/sdcard/bin/OrbitUI/session','session').replace('/sdcard/bin/OrbitUI/sessions','sessions')
    sp.run(['sh','-c','GAME_LIB=fceumm_libretro.so\nAPPEND_CFG=base.cfg\n'+sh],cwd=root,check=True)
    assert 'savestate_auto_load = "true"' in (root/'extra.cfg').read_text()
    sp.run(['sh','-c','GAME_LIB=mame2003_libretro.so\nAPPEND_CFG=base.cfg\n'+sh],cwd=root,check=True)
    assert 'savestate_auto_load' not in (root/'extra.cfg').read_text()
    print('OK: T9, Game Switcher, separate session directory and MAME exclusion')
    for f in ['state','recent.txt','favorites.txt','profiles.tsv','studio.tsv']:
        (root/f).unlink(missing_ok=True)
    run('ldddddadda','0 0 1 0')
    run('lddddddada','',44)
    assert (root/'lights').read_text().strip()=='1'
    (root/'state').unlink()
    run('ldaaaa','3 1 11 0')
    assert (root/'state').read_text().split()[0]=='4'
    print('OK: Arcade Explorer, LED Studio, themes')

    (root/'state').unlink(missing_ok=True)
    (root/'index.tsv').write_text(''.join(f'NES\tNES/Game{i}.zip\tGame{i}\t0\n' for i in range(22)))
    run('>','1 0 0 0')
    run('><','0 0 1 0')
    run('<','3 0 11 0')
    run('<d','3 1 11 0')
    run('<d>','0 0 1 0')
    run('>>>d<','2 0 0 0')
    run('a>','1 0 0 0')
    run('ah','0 12 22 0')
    run('aj','0 10 22 0')
    run('ad','0 1 22 0')
    run('>d','1 0 0 0')
    print('OK: shoulders switch sections; joystick moves within the section')
    (root/'index.tsv').write_text('NES\tNES/Zebra.nes\tZebra\t0\nNES\tNES/Atlas.nes\tAtlas\t0\n')
    run('m','0 0 1 0')
    assert (root/'browse.cfg').read_text().strip()=='1 0'
    run('amddaba','NES/Atlas.nes',42)
    assert (root/'browse.cfg').read_text().strip()=='1 1'
    run('mddaba','NES/Zebra.nes',42)
    run('mda','0 1 2 0')
    run('mab','0 0 2 0')
    run('syddb','0 0 2 0')
    print('OK: system view, sort persistence, random selection, info and options')

with TemporaryDirectory() as tmp:
    root=Path(tmp)
    cores=root/'bin/OrbitNet/cores'
    cores.mkdir(parents=True)
    (cores/'mame2000_libretro.so').write_bytes(b'mock')
    routing=(src/'profile.sh').read_text().split('orbit_profile()')[0].replace('/mnt/sdcard/bin/gsgparm','true').replace('/sdcard/bin/',tmp+'/bin/')
    for path,core in [('Pinball/PBACTION.ZIP','mame2000'),('Pinball/test.zip','dosbox_pure'),('Pinball/table.nes','fceumm'),('Ports/game.wad','prboom'),('Ports/VSWAP.WL1','ecwolf')]:
        result=sp.check_output(['sh','-c',routing+'\necho "$GAME_LIB"','sh','','','','/sdcard/Games/'+path],text=True)
        assert result.strip()==core+'_libretro.so',result
    print('OK: Pinball and Ports routing')

with TemporaryDirectory() as tmp:
    root=Path(tmp)
    (root/'index.tsv').write_text('NES\tNES/Test.nes\tTest\t0\n')
    def keys(seq):
        result=sp.run([exe,'--test',seq],cwd=root,text=True,capture_output=True)
        assert result.returncode==0,(seq,result.stderr)
    keys('<'+'d'*10+'ajj d'.replace(' ','')+'jb')
    assert (root/'video.cfg').read_text().strip()=='2 1'
    keys('<'+'d'*10+'ahb')
    assert (root/'video.cfg').read_text().strip()=='1 0'
    keys('<dd a'.replace(' ','')+'d'*10+'js')
    assert (root/'appearance.cfg').read_text().split()[-1]=='1'
    print('OK: Video Studio aspect and bezel persistence; list density')

with TemporaryDirectory() as tmp:
    root=Path(tmp)
    ui=root/'bin/OrbitUI'
    ui.mkdir(parents=True)
    (ui/'video.cfg').write_text('3 2\n')
    (ui/'bezel-neon-8x7.png').write_bytes(b'test')
    (ui/'launch').write_text('0 0 0 0\n')
    script=(src/'profile.sh').read_text().replace('/sdcard',tmp).replace('/tmp/orbit-extra.cfg',tmp+'/extra.cfg').replace('/tmp/orbit-bezel.cfg',tmp+'/bezel.cfg').replace('/mnt'+tmp,'/mnt'+tmp)
    script=script.replace('/mnt'+tmp+'/bin/gsgparm','true')
    sp.run(['sh','-c',script,'sh'],env={**__import__('os').environ,'GAME_LIB':'fceumm_libretro.so'},check=True)
    extra=(root/'extra.cfg').read_text()
    assert 'aspect_ratio_index = "15"' in extra and 'input_overlay_enable = "true"' in extra
    assert str(ui/'bezel-neon-8x7.png') in (root/'bezel.cfg').read_text()
    print('OK: bezel configuration passed to RetroArch')
