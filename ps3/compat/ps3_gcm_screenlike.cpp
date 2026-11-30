// Apply ps3/source/screen.cpp's working flip pattern to SDL's renderer:
// drain the previous flip via gcmGetFlipStatus(), reset, enqueue the flip,
// flush the RSX buffer and enqueue the real gcmSetWaitFlip() so the RSX
// retires it. SDL's own gcmSetWaitFlip() call is skipped to avoid enqueuing
// the wait twice per present.
#include <rsx/gcm_sys.h>
#include <rsx/rsx.h>
#include <unistd.h>

extern "C" s32 __real_gcmSetFlip(gcmContextData *context, const u8 bufferId);
extern "C" void __real_gcmSetWaitFlip(gcmContextData *context);

extern "C" void __wrap_gcmSetWaitFlip(gcmContextData *context)
{
	(void)context;
}

extern "C" s32 __wrap_gcmSetFlip(gcmContextData *context, const u8 bufferId)
{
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
	{
		rsxFlushBuffer(context);
		__real_gcmSetWaitFlip(context);
	}
	return result;
}
