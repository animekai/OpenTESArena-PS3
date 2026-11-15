#pragma once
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
