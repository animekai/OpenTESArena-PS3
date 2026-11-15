import re, glob, os, subprocess
from concurrent.futures import ThreadPoolExecutor
E = '../juego-original/OpenTESArena/src'
PS3 = '/usr/local/ps3dev'
syms = [l.rstrip() for l in open('informe_enlace.txt') if l.strip()]
defs = {}
for h in glob.glob(E + '/**/*.h', recursive=True):
    t = open(h, errors='ignore').read()
    for m in re.finditer(r'(?m)^[ \t]*(?:class|struct)[ \t]+(\w+)[ \t]*(?:final[ \t]*)?(?::[^;{]*)?\n?[ \t]*\{', t):
        defs.setdefault(m.group(1), h)
    if re.search(r'(?m)^namespace[ \t]+Physics\b', t):
        defs.setdefault('Physics', h)
KW = re.compile(r'\b(static|virtual|inline|constexpr|explicit|friend|override)\b')
def ret_type(cls, name):
    h = defs.get(cls)
    if not h:
        return None
    for line in open(h, errors='ignore'):
        line = re.sub(r'//.*', '', line)
        m = re.search(r'(?<![\w:~.>])' + re.escape(name) + r'\s*\(', line)
        if not m:
            continue
        pre = KW.sub('', line[:m.start()]).replace('[[nodiscard]]', '').strip()
        if not pre or pre[-1] in '=,(.:{!?+-/|' or pre.split()[-1] in ('return', 'else', 'new', 'delete'):
            continue
        return pre
    return None
sig = re.compile(r'^(\w+)::(\w+)\((.*)\)( const)?$')
os.makedirs('stubs', exist_ok=True)
for f in glob.glob('stubs/*'):
    os.remove(f)
for i, s in enumerate(syms):
    m = sig.match(s)
    if not m:
        print('no entiendo:', s[:100])
        continue
    cls, name, args, const = m.group(1), m.group(2), m.group(3), m.group(4) or ''
    ids = set(re.findall(r'\b[A-Z]\w+\b', s)) | {cls}
    incs = sorted({os.path.relpath(defs[x], E) for x in ids if x in defs})
    head = '#include <type_traits>\n' + ''.join('#include "%s"\n' % x for x in incs)
    if name == cls:
        code = '%s::%s(%s) {}\n' % (cls, name, args)
    else:
        rt = ret_type(cls, name) or 'void'
        code = ('template<class R> static R ps3_default() { if constexpr (std::is_void_v<R>) return; '
                'else if constexpr (std::is_reference_v<R>) { static std::remove_cvref_t<R> d{}; return d; } '
                'else return R{}; }\n'
                'auto %s::%s(%s)%s -> %s { return ps3_default<%s>(); }\n') % (cls, name, args, const, rt, rt)
    open('stubs/s%03d.cpp' % i, 'w').write(head + code)
FL = ['-std=gnu++20', '-D_GNU_SOURCE', '-DNDEBUG', '-mcpu=cell', '-O0', '-w', '-c']
INC = ['-I../juego-original', '-I' + E, '-I' + E + '/Rendering', '-Icompat', '-include', 'ps3_compat.h',
       '-I' + PS3 + '/portlibs/ppu/include/SDL2', '-I' + PS3 + '/portlibs/ppu/include', '-I' + PS3 + '/ppu/include']
def comp(p):
    r = subprocess.run([PS3 + '/ppu/bin/ppu-g++'] + FL + INC + [p, '-o', p[:-4] + '.o'], capture_output=True, text=True)
    return p, r.returncode, r.stderr
open('stubs/main_stub.cpp', 'w').write('#include <SDL.h>\nint main(int, char **) { return 0; }\n')
comp('stubs/main_stub.cpp')
with ThreadPoolExecutor(4) as ex:
    res = list(ex.map(comp, sorted(glob.glob('stubs/s[0-9]*.cpp'))))
bad = [(p, e) for p, rc, e in res if rc]
print('stubs generados:', len(res), '| fallan:', len(bad))
for p, e in bad[:12]:
    err = [l for l in e.splitlines() if 'error' in l][:1]
    print(' ', syms[int(p[-7:-4])][:70], '|', (err[0].split('src/')[-1][:150] if err else '?'))
libs = re.search(r'(?m)^LIBS\s*:=\s*(.*)$', open('Makefile').read()).group(1).split()
objs = sorted(glob.glob('obj/*.o')) + sorted(glob.glob('stubs/*.o'))
cmd = [PS3 + '/ppu/bin/ppu-g++', '-mcpu=cell'] + objs + ['-L' + PS3 + '/portlibs/ppu/lib', '-L' + PS3 + '/ppu/lib', '-L' + PS3 + '/psl1ght/ppu/lib'] + libs + ['-o', 'obj/motor.elf']
r = subprocess.run(cmd, capture_output=True, text=True)
und = sorted(set(re.findall(r"undefined reference to `([^']*)'", r.stderr)))
dup = sorted(set(re.findall(r"multiple definition of `([^']*)'", r.stderr)))
print('ENLACE:', 'OK (motor.elf creado)' if r.returncode == 0 else 'FALLA', '| sin definir:', len(und), '| duplicados:', len(dup))
for x in dup[:15]:
    print('  duplicado:', x[:140])
dem = subprocess.run(['c++filt'], input='\n'.join(und), capture_output=True, text=True).stdout.split('\n')
for x in [d for d in dem if d][:30]:
    print('  sin definir:', x[:140])
for l in [l for l in r.stderr.splitlines() if ('undefined reference' not in l and 'multiple definition' not in l and ('error' in l or 'cannot find' in l))][:8]:
    print('  otro:', l[:160])
