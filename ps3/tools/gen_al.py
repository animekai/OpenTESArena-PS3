import re, glob, os
files = glob.glob('../juego-original/OpenTESArena/src/**/*.*', recursive=True)
al, alc = set(), set()
for f in files:
    if not f.endswith(('.h', '.cpp')):
        continue
    t = open(f, errors='ignore').read()
    al |= set(re.findall(r'\bAL_[A-Z0-9_]+\b', t))
    alc |= set(re.findall(r'\bALC_[A-Z0-9_]+\b', t))
types = ('typedef unsigned int ALuint; typedef int ALint; typedef int ALsizei; typedef int ALenum; typedef float ALfloat;\n'
         'typedef double ALdouble; typedef char ALboolean; typedef char ALchar; typedef signed char ALbyte; typedef unsigned char ALubyte;\n'
         'typedef short ALshort; typedef unsigned short ALushort; typedef void ALvoid;\n')
ctypes = ('typedef struct ALCdevice_struct ALCdevice; typedef struct ALCcontext_struct ALCcontext;\n'
          'typedef char ALCboolean; typedef char ALCchar; typedef int ALCint; typedef int ALCsizei; typedef int ALCenum; typedef unsigned int ALCuint;\n')
def defs(s):
    return ''.join('#define %s 0\n' % n for n in sorted(s))
os.makedirs('compat/AL', exist_ok=True)
a = '#pragma once\n' + types + defs(al)
c = '#pragma once\n#include "al.h"\n' + ctypes + defs(alc)
for d in ('compat', 'compat/AL'):
    open(d + '/al.h', 'w').write(a)
    open(d + '/alc.h', 'w').write(c)
print('macros AL:', len(al), 'ALC:', len(alc))
