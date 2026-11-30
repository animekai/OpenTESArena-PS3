// SDL2's PSL1GHT renderer uses the buffered gcmSetFlip() + gcmSetWaitFlip()
// path. In RPCS3 the flip queue fills after ~63 frames and gcmSetFlip() blocks.
// Replace both calls so every present is an immediate flip that never queues.
#include <rsx/gcm_sys.h>

extern "C" void __wrap_gcmSetWaitFlip(gcmContextData *context)
{
	(void)context;
}

extern "C" s32 __wrap_gcmSetFlip(gcmContextData *context, const u8 bufferId)
{
	(void)context;
	return gcmSetFlipImmediate(bufferId);
}
