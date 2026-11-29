import re, glob, os, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
PS3 = '/usr/local/ps3dev'
E = '../juego-original/OpenTESArena/src'
J = 'compat/Jolt'
DEFAULT = ['Collision/CollisionChunk.cpp', 'Collision/CollisionChunkManager.cpp', 'Collision/PhysicsBodyActivationListener.cpp',
           'Collision/PhysicsContactListener.cpp', 'Collision/PhysicsLayer.cpp', 'Collision/Physics.cpp',
           'Entities/EntityChunkManager.cpp', 'Game/Game.cpp', 'Main.cpp', 'Player/Player.cpp']
HAND_INC = ['Shape', 'CompoundShape', 'StaticCompoundShape', 'ShapeSettings', 'BodyCreationSettings', 'Body', 'BodyInterface',
            'BodyLockInterface', 'BodyLockRead', 'BodyLockWrite', 'PhysicsSystem', 'Character', 'CharacterVirtual',
            'CharacterVirtual_ExtendedUpdateSettings']
HAND = set(HAND_INC) | {'Any', 'Vec3', 'Quat', 'Color', 'BodyID', 'SubShapeID', 'BroadPhaseLayer', 'ObjectLayer', 'Ref',
        'ContactListener', 'BodyActivationListener', 'Factory', 'ObjectLayerPairFilter', 'BroadPhaseLayerInterface',
        'ObjectVsBroadPhaseLayerFilter', 'CapsuleShapeSettings', 'BoxShapeSettings', 'StaticCompoundShapeSettings'}
SEED = ['AABox', 'BodyFilter', 'BroadPhaseLayerFilter', 'CharacterSettings', 'CharacterVirtualSettings',
        'CharacterVsCharacterCollisionSimple', 'CollideShapeResult', 'ContactManifold', 'ContactSettings',
        'DebugRendererSimple', 'JobSystemThreadPool', 'ObjectLayerFilter', 'Plane', 'ShapeFilter', 'SubShapeIDPair',
        'TempAllocatorImpl', 'TransformedShape']
def inc(cls):
    return '%s/members/%s.inc' % (J, cls.replace('::', '_'))
def types():
    p = J + '/types.lst'
    return [l.strip() for l in open(p) if l.strip()] if os.path.exists(p) else list(SEED)
def init():
    os.makedirs(J + '/members', exist_ok=True)
    ts = types()
    open(J + '/types.lst', 'w').write('\n'.join(ts) + '\n')
    for c in HAND_INC + ts:
        if not os.path.exists(inc(c)):
            open(inc(c), 'w').write('')
    out = ['// generado por tools/jolt_loop.py']
    for t in ts:
        out += ['class %s' % t, '{', 'public:', '    %s() {}' % t,
                '    template<class A0, class... A> %s(A0 &&, A &&...) {}' % t,
                '#include "Jolt/members/%s.inc"' % t, '};']
    open(J + '/_types.h', 'w').write('\n'.join(out) + '\n')
# PARTE 1 OK
INCS = ['-I../juego-original', '-I' + E, '-I' + E + '/Rendering', '-Icompat', '-include', 'ps3_compat.h',
        '-I' + PS3 + '/portlibs/ppu/include/SDL2', '-I' + PS3 + '/portlibs/ppu/include', '-I' + PS3 + '/ppu/include']
def check(f):
    cmd = [PS3 + '/ppu/bin/ppu-g++', '-std=gnu++20', '-D_GNU_SOURCE', '-DNDEBUG', '-mcpu=cell', '-fsyntax-only', '-w'] + INCS + [E + '/' + f]
    r = subprocess.run(cmd, capture_output=True, text=True)
    return f, r.stderr
def add(cls, line):
    p = inc(cls)
    if os.path.exists(p) and line not in open(p).read():
        open(p, 'a').write(line + '\n')
        return 1
    return 0
def member_line(name, static=False):
    if re.match(r'm[A-Z]', name):
        return 'Any %s;' % name
    if re.match(r's[A-Z]', name):
        return 'template<class... A> static Any %s(A &&...) { return Any(); }' % name
    if static:
        return 'inline static Any %s;' % name
    return 'template<class... A> Any %s(A &&...) const { return Any(); }' % name
def fix(errs):
    n = 0
    for m in re.finditer(r"'(?:const |volatile )*(?:class|struct|union) JPH::([\w:]+)' has no member named '(\w+)'", errs):
        n += add(m.group(1), member_line(m.group(2)))
    for m in re.finditer(r"'(\w+)' is not a member of 'JPH::([\w:]+)'", errs):
        n += add(m.group(2), member_line(m.group(1), static=True))
    new = set()
    for pat in (r"'JPH::(\w+)' has not been declared", r"'(\w+)' is not a member of 'JPH'", r"'(\w+)' in namespace 'JPH' does not name a type"):
        new |= set(re.findall(pat, errs))
    ts = types()
    for t in sorted(new):
        if t not in HAND and t not in ts and not re.match(r'^[a-z]', t):
            ts.append(t)
            n += 1
    open(J + '/types.lst', 'w').write('\n'.join(ts) + '\n')
    return n
def main():
    args = sys.argv[1:]
    init()
    if args == ['--init']:
        return
    files = args or DEFAULT
    errs, bad = '', []
    for rnd in range(30):
        with ThreadPoolExecutor(4) as ex:
            res = list(ex.map(check, files))
        errs = '\n'.join(e for _, e in res)
        bad = [f for f, e in res if 'error' in e]
        n = fix(errs)
        init()
        print('ronda', rnd, '| archivos con error:', len(bad), '| ajustes nuevos:', n, flush=True)
        if not bad or n == 0:
            break
    cnt = {}
    for l in [l for l in errs.splitlines() if 'error:' in l]:
        k = re.sub(r'^.*error: ', '', l)[:150]
        cnt[k] = cnt.get(k, 0) + 1
    print('archivos que aun fallan:', bad)
    for k, v in sorted(cnt.items(), key=lambda x: -x[1])[:25]:
        print('  %3d %s' % (v, k))
main()
