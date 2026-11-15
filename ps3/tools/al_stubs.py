import re, subprocess, os
KNOWN = '''#pragma once
struct AlAny { template<class T> operator T() const { return T(); } };
inline ALenum alGetError() { return 0; }
inline void alGetSourcei(ALuint, ALenum, ALint *v) { if (v) *v = 0; }
inline void alGetSourcef(ALuint, ALenum, ALfloat *v) { if (v) *v = 0; }
inline void alGenSources(ALsizei n, ALuint *ids) { for (int i = 0; i < n; i++) ids[i] = i + 1; }
inline void alGenBuffers(ALsizei n, ALuint *ids) { for (int i = 0; i < n; i++) ids[i] = i + 1; }
inline ALboolean alIsSource(ALuint) { return 0; }
inline void alSourcei(ALuint, ALenum, ALint) {}
inline void alSourcef(ALuint, ALenum, ALfloat) {}
inline void alSource3f(ALuint, ALenum, ALfloat, ALfloat, ALfloat) {}
inline void alSourceRewind(ALuint) {}
inline void alSourcePlay(ALuint) {}
inline void alSourceStop(ALuint) {}
inline void alSourcePause(ALuint) {}
inline void alSourceQueueBuffers(ALuint, ALsizei, const ALuint *) {}
inline void alSourceUnqueueBuffers(ALuint, ALsizei, ALuint *) {}
inline void alDeleteBuffers(ALsizei, const ALuint *) {}
inline void alBufferData(ALuint, ALenum, const ALvoid *, ALsizei, ALsizei) {}
inline void alListenerfv(ALenum, const ALfloat *) {}
inline void alListener3f(ALenum, ALfloat, ALfloat, ALfloat) {}
inline ALboolean alIsExtensionPresent(const ALchar *) { return 0; }
inline ALint alGetInteger(ALenum) { return 0; }
#include "al_auto.h"
'''
CMD = ("PATH=$PATH:/usr/local/ps3dev/ppu/bin; ppu-g++ -std=gnu++20 -D_GNU_SOURCE -mcpu=cell -fsyntax-only -w "
       "-I../juego-original -I../juego-original/OpenTESArena/src -Icompat -include ps3_compat.h "
       "-I/usr/local/ps3dev/portlibs/ppu/include/SDL2 -I/usr/local/ps3dev/portlibs/ppu/include "
       "-I/usr/local/ps3dev/ppu/include ../juego-original/OpenTESArena/src/Audio/AudioManager.cpp 2>&1")
def errs():
    return subprocess.run(CMD, shell=True, capture_output=True, text=True).stdout
for d in ('compat', 'compat/AL'):
    p = d + '/al.h'
    if 'al_fn.h' not in open(p).read():
        open(p, 'a').write('\n#include "al_fn.h"\n')
open('compat/al_fn.h', 'w').write(KNOWN)
open('compat/al_auto.h', 'w').write('')
seen = set()
for r in range(8):
    out = errs()
    new = []
    for n in re.findall(r"'(alc?[A-Z]\w*)' was not declared in this scope", out):
        if n not in seen:
            seen.add(n); new.append('template<class... A> inline AlAny %s(A&&...) { return AlAny(); }' % n)
    for n in re.findall(r"'((?:LP)?ALC?\w*)' does not name a type", out):
        if n not in seen:
            seen.add(n); new.append('typedef void *%s;' % n)
    for n in re.findall(r"'(ALC?_\w+)' was not declared in this scope", out):
        if n not in seen:
            seen.add(n); new.append('#define %s 0' % n)
    if not new:
        break
    open('compat/al_auto.h', 'a').write('\n'.join(new) + '\n')
    print('ronda', r, ': +', len(new))
rest = [l for l in errs().splitlines() if 'error:' in l]
print('errores restantes en AudioManager.cpp:', len(rest))
for l in rest[:8]:
    print('  ', l.split('src/')[-1][:180])
