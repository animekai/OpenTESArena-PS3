import re, glob
heads = glob.glob('../juego-original/OpenTESArena/src/**/*.h', recursive=True)
heads += glob.glob('../juego-original/components/**/*.h', recursive=True)
names, templ = set(), set()
for h in heads:
    t = open(h, errors='ignore').read()
    for m in re.finditer(r'JPH::(\w+)(\s*<)?', t):
        names.add(m.group(1))
        if m.group(2):
            templ.add(m.group(1))
jp = open('compat/Jolt/Jolt.h').read()
base = jp.split('#include "Jolt/auto_types.h"')[0]
out = ['#pragma once', 'namespace JPH', '{']
for n in sorted(names):
    if re.search(r'\b' + n + r'\b', base):
        continue
    if n == 'ObjectLayer':
        out.append('    using ObjectLayer = uint16_t;')
    elif n in templ:
        out.append('    template<class... T> class %s {};' % n)
    else:
        out.append('    class %s {};' % n)
out.append('}')
open('compat/Jolt/auto_types.h', 'w').write('\n'.join(out) + '\n')
if '#include "Jolt/auto_types.h"' not in jp:
    open('compat/Jolt/Jolt.h', 'a').write('\n#include "Jolt/auto_types.h"\n')
print('tipos de Jolt generados:', len(out) - 3)
