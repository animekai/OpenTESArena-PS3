// SDL2's PSL1GHT renderer queues gcmSetFlip() every frame without waiting for
// the previous flip to retire. The RSX flip queue (~64 entries) fills and the
// next gcmSetFlip() blocks forever. screen.cpp (title screen) solves this by
// waiting on gcmGetFlipStatus() before each flip; apply the same rule here.
// gcmSetWaitFlip() is a no-op because SDL calls it *after* gcmSetFlip(), which
// is too late -- the wait must happen before enqueuing.
#include <rsx/gcm_sys.h>
#include <rsx/rsx.h>
#include <sys/time.h>
#include <unistd.h>

extern "C" s32 __real_gcmSetFlip(gcmContextData *context, const u8 bufferId);

extern "C" void __wrap_gcmSetWaitFlip(gcmContextData *context)
{
	(void)context;
}

extern "C" s32 __wrap_gcmSetFlip(gcmContextData *context, const u8 bufferId)
{
	// Drain the previous flip before enqueuing a new one.
	unsigned spins = 0;
	while (gcmGetFlipStatus() != 0)
	{
		if (++spins > 100000)
			break;
		usleep(50);
	}
	gcmResetFlipStatus();
	const s32 result = __real_gcmSetFlip(context, bufferId);
	if (result == 0)
		rsxFlushBuffer(context);
	return result;
}
