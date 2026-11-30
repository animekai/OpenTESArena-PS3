#pragma once
#include "al.h"
#ifndef ALCchar
typedef char ALCchar; typedef int ALCint; typedef void ALCdevice; typedef void ALCcontext; typedef unsigned char ALCboolean;
#endif
#ifndef ALC_FALSE
#define ALC_FALSE 0
#define ALC_TRUE 1
#endif
static inline ALCdevice* alcOpenDevice(const ALCchar*){return (ALCdevice*)1;}
static inline ALCcontext* alcCreateContext(ALCdevice*,const ALCint*){return (ALCcontext*)1;}
static inline ALCboolean alcMakeContextCurrent(ALCcontext*){return 1;}
static inline void alcDestroyContext(ALCcontext*){} static inline ALCboolean alcCloseDevice(ALCdevice*){return 1;}
static inline ALCcontext* alcGetCurrentContext(void){return (ALCcontext*)1;}
static inline ALCdevice* alcGetContextsDevice(ALCcontext*){return (ALCdevice*)1;}
