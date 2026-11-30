// RPCS3 deadlocks inside the real gcmSetWaitFlip(), while a pure no-op fills
// the ~64-entry flip queue. Try the middle ground: enqueue gcmSetFlipStatus()
// (the command that marks a flip as completed) without the blocking wait, and
// keep SDL's status polling short-circuited so it never spins.
#include <rsx/gcm_sys.h>
#include <unistd.h>

extern "C" void __wrap_gcmSetWaitFlip(void *context)
{
	(void)context;
	gcmSetFlipStatus();
	usleep(16000);
}

extern "C" unsigned int __wrap_gcmGetFlipStatus()
{
	return 0;
}
