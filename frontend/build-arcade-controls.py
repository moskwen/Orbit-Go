"""Generate the compact control lookup from a MAME -listxml file.

Usage: python3 build-arcade-controls.py /path/to/mame.xml
The generated table contains machine identifiers and control/orientation facts.
"""
from pathlib import Path
import re
import sys
import xml.etree.ElementTree as ET

# MAME models some physical paddles as dials. These are used as paddle
# profiles in Orbit, which maps them to the Go's relative spinner.
paddle = re.compile(r"^(arkanoid|arknoid|arkatour|warlord|breakout|sbrkout|pong|paddle2|canyon|avalnche|circus|clowns|blockade|blasto)")
rows = {}
for _, machine in ET.iterparse(sys.argv[1], events=("end",)):
    if machine.tag not in ("machine", "game"):
        continue
    name = machine.get("name", "").lower()
    mask = 0
    controls = list(machine.findall("input/control")) + list(machine.findall("input"))
    for control in controls:
        kind = control.get("type", control.get("control", "")).lower()
        mask |= {"dial": 1, "paddle": 2, "trackball": 4}.get(kind, 0)
    if mask & 1 and paddle.match(name):
        mask = (mask & ~1) | 2
    if any(x.get("rotate") in ("90", "270") for x in machine.findall("display")) or any(
        x.get("orientation") == "vertical" for x in machine.findall("video")
    ):
        mask |= 8
    if mask & 7 and re.fullmatch(r"[a-z0-9_]+", name):
        rows[name] = mask
    machine.clear()
out = ["/* Generated from MAME listxml control facts. See build-arcade-controls.py. */",
       "static const struct { const char *name; unsigned char mask; } arcadeControls[] = {"]
out += [f' {{"{name}",{mask}}},' for name, mask in sorted(rows.items())]
out.append("};\n")
Path(__file__).with_name("arcade-controls.h").write_text("\n".join(out))
print(f"{len(rows)} machines")
