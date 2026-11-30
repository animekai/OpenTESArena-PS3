// SDL2/PSL1GHT hard-codes GCM_FLIP_VSYNC (2) in SDL_VideoInit. RPCS3's flip
// retirement is tied to that mode and the queue fills after ~64 presents.
// Force HSYNC (1), which retires flips much faster, while keeping the flip
// wait a no-op so SDL never enters its gcmGetFlipStatus() busy-wait.
#include <rsx/gcm_sys.h>

extern "C" void __real_gcmSetFlipMode(unsigned int mode);

extern "C" void __wrap_gcmSetFlipMode(unsigned int mode)
{
	(void)mode;
	__real_gcmSetFlipMode(GCM_FLIP_HSYNC);
}

extern "C" void __wrap_gcmSetWaitFlip(void *context)
{
	(void)context;
}
