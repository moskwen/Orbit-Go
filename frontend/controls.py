"""Optional MAME -listxml import. Mask bits: dial, paddle, trackball, rotated display, pinball."""
import re, xml.etree.ElementTree as ET
def mame(path):
    db={}
    if path.is_file():
        for _,e in ET.iterparse(path,events=('end',)):
            if e.tag not in ('machine','game'):continue
            flags=0
            for c in e.findall('input/control'):
                flags|={'dial':1,'paddle':2,'trackball':4}.get(c.get('type'),0)
            if any(d.get('rotate') in ('90','270') for d in e.findall('display')):flags|=8
            db[e.get('name')]=flags
            e.clear()
    return db
def tags(system,title,db):
    name=title.lower().strip()
    flags=0
    if system=='mame':
        if name in 'tempest tempest1 tempest2 tempest3 temptube arkanoid arknoidu arknoiuo arknoidj arkatour'.split():flags=9
        if name in 'mhavoc mhavoc2 mhavocrv mhavocp'.split():flags=1
        if name in 'centiped centipd2 centtime centipdb milliped quantum quantum1 quantump'.split():flags=12
        if name in 'missile missile2 liberatr liberat2 ccastles ccastle2 ccastle3 atarifb atarifb1'.split():flags=4
        if name=='warlords':flags=2
        if re.fullmatch('raiden[a-z0-9]*',name):flags|=8
        if name in ('pbaction','pbactio2','pinbo','pinbos','pinboa'):flags|=16
        flags|=db.get(name,0)
    if system=='atari2600paddle' or (system=='nes' and re.match(r'^arkanoid(?:$| \()',name)):flags|=2
    if re.search(r'pin[ -]?ball|pin[ .-]?bot|devil.s crush|alien crush|kirby.s pinball|pokemon pinball|pokémon pinball|revenge of the .gator',name):flags|=16
    return flags
