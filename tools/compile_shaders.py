#!/usr/bin/env python3
"""Compiles the large shaders for real, without a window or the engine: a missing bracket or a line swallowed by a comment shows here in seconds, not as a black picture.
Needs glslangValidator (Debian: glslang-tools); does nothing without it. Silent and 0 if all is well."""
import os, re, shutil, subprocess, sys, tempfile
from concurrent.futures import ThreadPoolExecutor
R = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'); gl = shutil.which('glslangValidator')
if not gl: print('glslangValidator is not installed: shaders not compiled'); sys.exit(0)
h = open(R + '/src/world.h').read(); m = re.search(r'enum\s+Mat\b[^{]*\{(.*?)\};', h, re.S); num = {}; n = 0
for e in re.sub(r'//[^\n]*|/\*.*?\*/', '', m[1], flags=re.S).split(','):
    e = e.strip()
    if not e: continue
    a, _, b = e.partition('=')
    if b.strip(): n = int(b, 0) if re.fullmatch(r'\s*\w+\s*', b) and b.strip()[0].isdigit() else num.get(b.strip(), n)
    num[a.strip()] = n; n += 1
val = lambda x: num[x.strip()] if x.strip() in num else eval(re.sub(r'\b[ML]_\w+', lambda q: str(num.get(q[0], 0)), x), {})
ids = 'const int ' + ','.join('%s=%d' % (a, val(b)) for a, b in re.findall(r'^ID\((\w+),\s*([^)]+)\)', open(R + '/src/shader_ids.inc').read(), re.M)) + ';\n'
where = []
def source(f, d=0):
    o = ['#line 1 "%s"' % f]
    for i, l in enumerate(open(R + '/shaders/' + f).read().split('\n'), 1):
        q = re.match(r'#include "([^"]+)"', l)
        if q and d < 4: o += source(q[1], d + 1) + ['#line %d "%s"' % (i + 1, f)]
        else: o.append(l)
    return o
TIER = sys.argv[1] if len(sys.argv) > 1 else '2'      # the kind of device: src/quality.h
LOOKS = sys.argv[2] if len(sys.argv) > 2 else '1'      # 0: the picture as the program for the desktop draws it by itself (src/looks.h)
JOBS = [('soak.frag', ''), ('washing.frag', ''), ('washed.frag', ''), ('gear.frag', ''), ('gbuffer.frag', '#define SURFACE\n#define KIND 0\n#define DMIN 0\n')] + [('gbuffer.frag', '#define SURFACE\n#define INST\n#define DMIN 0\n#define KIND %d\n' % k) for k in range(4)] + [('sprig.frag', '#define INST\n#define SPRIG\n#define KIND 2\n'), ('glass.frag', '#define KIND 0\n'), ('mirror.frag', ''), ('light.frag', ''), ('post.frag', ''), ('grass.frag', '#define SURFACE\n'), ('cover.frag', '#define SURFACE\n'), ('person.frag', '#define SURFACE\n'), ('water.frag', ''), ('clouds.frag', ''), ('print.frag', '#define SURFACE\n'), ('lying.frag', ''), ('lying.frag', '#define PRINTS\n')]
fin = re.findall(r'X\((\w+),', re.search(r'#define FINISHES\(X\)(.*?)\n(?!.*\\\n)\s*\n', open(R + '/src/inside_mats.h').read() + '\n\n', re.S)[1])      # rooms (InsideArt::defs in src/inside.cpp); an error there leaves the rooms out of the picture without a word
rooms = '#define SURFACE\n' + ''.join('#define F_%s %d\n' % (a, 160 + i) for i, a in enumerate(fin))
JOBS += [(f, rooms + d) for f in ('inside.vert', 'inside.frag') for d in ('', '#define THING\n')] + [('clear.frag', '')]
def one(j):
    f, d = j; t = '#version 410 core\n#define WEB 0\n#extension GL_GOOGLE_cpp_style_line_directive : enable\n#define TIER ' + TIER + '\n#define SMN 2048.\n' + ''.join('#define LOOK_%s %s\n' % (q, LOOKS) for q in ('SHADE', 'EYE', 'PEOPLE')) + '#define FACE_AT vec3(.5, .5, .5)\n' + d + ids + '\n'.join(source('frame.glsl') + source(f)) + '\n'
    with tempfile.NamedTemporaryFile('w', suffix=f[-5:], delete=False) as q: q.write(t)
    r = subprocess.run([gl, q.name], capture_output=True, text=True); os.unlink(q.name); return [l for l in r.stdout.split('\n') if l.startswith('ERROR')][:4], f, ' '.join(q for q in d.replace('#define ', '').split('\n') if not q.startswith('F_'))
bad = 0
with ThreadPoolExecutor(3) as p:
    for e, f, d in p.map(one, JOBS):
        for l in e: print(f, d, l); bad = 1
sys.exit(bad)
